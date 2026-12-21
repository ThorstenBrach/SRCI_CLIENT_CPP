// First steps with a JAKA MiniCobo behind a TwinCAT PLC gateway (TCP/IP <-> PROFINET).
//
//     minicobo info
//         connect, initialize, show robot data, configuration, SW limits, position and messages.
//         The robot is not enabled and does not move.
//     minicobo move --joint 6 --delta 5
//         enable the robot, move ONE joint by a few degrees relative to its current position (slow: override
//         and velocity in %), move back, disable. THE ROBOT MOVES.
//     minicobo tour
//         linear and joint moves around the current position: 50 mm up, J1 and the wrist, a square of 40 mm,
//         back to the start. THE ROBOT MOVES.
//     minicobo blending
//         which TurnMode / ConfigMode and blending modes the RC accepts (tiny moves: 1 mm up / J6 +0.5 deg
//         and back). THE ROBOT MOVES.
//
// move, tour and blending ask for confirmation unless --yes is given. Gateway: 192.168.2.10:5000, 256 bytes per
// direction (--host, --port, --length). Options: minicobo --help, explained in README.md next to this file.
//
// SPDX-License-Identifier: MIT
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "srci/api.hpp"
#include "srci/fb.hpp"

using namespace srci;

namespace {

// ---------------------------------------------------------------------------- configuration

constexpr REAL MAX_DELTA = 30.0F;  // [deg] largest relative move this example accepts
constexpr double ENABLE_TIME = 25.0;  // [s] the JAKA needs about 5 s, after an emergency stop about 20 s

struct Arguments {
    std::string command;
    std::string host = "192.168.2.10";  // TwinCAT PLC (FB_SrciTcpIpBridge)
    int port = 5000;
    int length = 256;  // bytes per direction = PROFINET module size of the robot
    int joint = 6;
    double delta = 5.0;      // [deg]
    double override_ = 10;   // [%]
    double velocity = 10.0;  // [%], -1 = default dynamics of the RC
    int lifesign_ms = 500;   // the JAKA sends no LifeSign for ~200 ms while it switches the drives off
    double timeout = 15.0;   // [s] for the initialization
    bool yes = false;
    bool force_core = false;
    bool hold_to_run = false;
    bool debug = false;
    bool trace_all = false;
    bool no_log = false;
    std::string log;
};

// ---------------------------------------------------------------------------- output

void section(const std::string& title) {
    const std::size_t rest = title.size() < 70 ? 70 - title.size() : 0;
    std::printf("\n=== %s %s\n", title.c_str(), std::string(rest, '=').c_str());
}

template <typename... Args>
std::string format(const char* text, Args... args) {
    char line[512];
    std::snprintf(line, sizeof(line), text, args...);
    return line;
}

void show(const std::string& name, const std::string& value) { std::printf("  %-34s %s\n", name.c_str(), value.c_str()); }
void show(const std::string& name, int value) { show(name, std::to_string(value)); }

REAL& joint(RobotJointPosition& p, int j) {
    REAL* const joints[] = {&p.J1, &p.J2, &p.J3, &p.J4, &p.J5, &p.J6};
    return *joints[j - 1];
}

std::string text(const RobotJointPosition& p) {
    return format("J1=%8.2f  J2=%8.2f  J3=%8.2f  J4=%8.2f  J5=%8.2f  J6=%8.2f", p.J1, p.J2, p.J3, p.J4, p.J5, p.J6);
}

/// Log file: system log of all function blocks, messages and telegrams (hex).
class LogFile : public IMessageLogger {
public:
    LogFile(const std::string& path, bool console) : _file(path.empty() ? nullptr : std::fopen(path.c_str(), "w")), _console(console) {
        if (!path.empty() && _file == nullptr) throw std::runtime_error("cannot write " + path);
    }
    ~LogFile() override {
        if (_file != nullptr) std::fclose(_file);
    }
    LogFile(const LogFile&) = delete;
    LogFile& operator=(const LogFile&) = delete;

    void AddMessageLog(const AlarmMessage& message) override { write("message", message.MessageText.c_str()); }
    void AddSystemLog(const STRING<255>& line) override { write("plc", line.c_str()); }
    void write(const char* source, const std::string& line) {
        const std::chrono::duration<double> time = std::chrono::steady_clock::now() - _start;
        if (_file != nullptr) std::fprintf(_file, "%9.3f %-9s %s\n", time.count(), source, line.c_str());
        if (_console) std::printf("%-9s %s\n", source, line.c_str());
    }

private:
    std::FILE* _file;
    const bool _console;
    const std::chrono::steady_clock::time_point _start = std::chrono::steady_clock::now();
};

/// TCP transport that logs the telegrams: the first 50 exchanges, then every change of the header
/// (TelegramState, Control) and every 100th exchange; all of them with --trace-all.
class TracedTransport : public TcpTransport {
public:
    TracedTransport(const Arguments& args, LogFile& log)
        : TcpTransport(args.host, args.port, static_cast<std::size_t>(args.length), static_cast<std::size_t>(args.length)),
          _log(log),
          _all(args.trace_all) {}

protected:
    void do_exchange(const std::uint8_t* out, std::uint8_t* in) override {
        try {
            TcpTransport::do_exchange(out, in);
        } catch (const TransportError& e) {
            if (_last_error != e.what()) _log.write("transport", e.what());
            _last_error = e.what();
            throw;
        }
        _last_error.clear();
        ++_count;
        const int header = out[6] * 256 + in[3];  // AxesGroupID/Control PLC -> RC, TelegramState RC -> PLC
        if (_all || _count <= 50 || header != _header || _count % 100 == 0) {
            _log.write("telegram", "#" + std::to_string(_count) + " PLC->RC" + hex(out, send_size));
            _log.write("telegram", "#" + std::to_string(_count) + " RC->PLC" + hex(in, recv_size));
        }
        _header = header;
    }

private:
    static std::string hex(const std::uint8_t* data, std::size_t size) {
        std::string line;
        for (std::size_t i = 0; i < size; ++i) line += format(" %02x", static_cast<unsigned>(data[i]));
        return line;
    }

    LogFile& _log;
    const bool _all;
    std::string _last_error;
    int _count = 0;
    int _header = -1;
};

// ---------------------------------------------------------------------------- peculiarities of the robot

/// --force-core: the functions of the profile "Core" count as supported, whatever the RC reports. For an RC that
/// reports no RCSupportedFunctions although it executes the commands (JAKA firmware 3.3.15: all bits 0).
/// The RobotTask copies the reported bits in every cycle, so this has to be the first block of the program.
class ForceCoreFunctions : public FunctionBlock {
public:
    srci::AxesGroup* AxesGroup = nullptr;
    IMessageLogger* ExternalLogger = nullptr;
    Severity LogLevel = Severity::INFO;

    void operator()() override {
        if (!AxesGroup->State.Initialized) return;
        auto& f = AxesGroup->State.RobotData.RCSupportedFunctions;
        f.ReadRobotData = f.EnableRobot = f.GroupReset = f.ReadActualPosition = f.ReadActualPositionCyclic =
            f.ExchangeConfiguration = f.SetSequence = f.ChangeSpeedOverride = f.ReadMessages =
            f.ReadRobotReferenceDynamics = f.WriteFrameData = f.WriteToolData = f.WriteLoadData =
            f.WriteRobotReferenceDynamics = f.WriteRobotDefaultDynamics = f.ReadRobotDefaultDynamics =
            f.ReadFrameData = f.ReadToolData = f.ReadLoadData = f.ReadRobotSWLimits = f.GroupJog =
            f.MoveLinearAbsolute = f.MoveDirectAbsolute = f.MoveAxesAbsolute = f.GroupStop = f.GroupContinue =
            f.GroupInterrupt = f.ReturnToPrimary = true;
    }
};

/// --hold-to-run: in the operation modes T1 / T2 external the robot moves only while HoldToRun of EnableRobot is
/// TRUE, and a waiting motion starts with its rising edge. Called in every cycle while the motion runs. The JAKA
/// reports a waiting motion only as CommandInterrupted.
template <typename Move>
void hold_to_run(MC_EnableRobotFB& enable, const Move& move) {
    const bool waiting = move.CommandBuffered || move.CommandInterrupted;
    enable.ParCmd.HoldToRun = waiting || (move.Active && enable.ParCmd.HoldToRun);
}

OperationMode operation_mode(SrciClient& client) {
    OperationMode mode{};
    client.call([&] { mode = client.program().axes_group.State.StatusRobotArm.OperationMode; });
    return mode;
}

const char* text(OperationMode mode) {
    switch (mode) {
        case OperationMode::T1_LOCAL: return "T1 (local)";
        case OperationMode::T2_LOCAL: return "T2 (local)";
        case OperationMode::AUTO: return "automatic (local)";
        case OperationMode::AUTO_EXT: return "automatic external";
        case OperationMode::T1_EXT: return "T1 external";
        case OperationMode::T2_EXT: return "T2 external";
        default: return "unknown";
    }
}

// ---------------------------------------------------------------------------- connection

/// Why the RobotTask is not initialized: the TelegramState and the hints for the usual causes.
void diagnose_initialization(SrciClient& client) {
    const std::string error = client.communication_error();
    std::printf("  not initialized - diagnosis:\n");
    client.call([&] {
        const auto& program = client.program();
        show("RobotTask ErrorID", format("16#%04X %s", static_cast<unsigned>(program.robot_task.ErrorID),
                                         program.robot_task.ErrorAddTxt.c_str()));
        show("TelegramState (RC)", static_cast<int>(program.axes_group.Cyclic.RobToPlc.TelegramState));
    });
    show("transport", error.empty() ? "ok" : error);
    std::printf(
        "  hints: TelegramState 0 -> the PLC answers, but the robot sends nothing over PROFINET\n"
        "         (device in data exchange? RobotInData linked to the SRCI input module? SRCI active?)\n"
        "         TelegramState 163 -> --length must match the PROFINET module of the robot\n");
}

void initialize(SrciClient& client, double timeout) {
    section("Connect and initialize");
    const auto started = std::chrono::steady_clock::now();
    try {
        client.wait_initialized(timeout);
    } catch (const SrciError&) {
        diagnose_initialization(client);
        throw;
    }
    const std::chrono::duration<double> time = std::chrono::steady_clock::now() - started;
    client.call([&] {
        const auto& cyclic = client.program().axes_group.Cyclic.RobToPlc;
        show("TelegramState", static_cast<int>(cyclic.TelegramState));
        show("SRCI version RC", format("%d.%d", cyclic.SRCIVersion.MajorVersion, cyclic.SRCIVersion.MinorVersion));
    });
    show("time until initialized [s]", format("%.2f", time.count()));
}

// ---------------------------------------------------------------------------- info

/// Functions of the profile "Core" in RCSupportedFunctions (spec table 5-2; CreateServerLog, ReadServerLog,
/// CreateClientLog and ReadClientLog have no bit).
void show_supported_functions(const RCSupportedFunctions& f) {
#define FUNCTION(name) {#name, f.name}
    const std::vector<std::pair<const char*, bool>> core = {
        FUNCTION(ReadRobotData), FUNCTION(EnableRobot), FUNCTION(GroupReset), FUNCTION(ReadActualPosition),
        FUNCTION(ReadActualPositionCyclic), FUNCTION(ExchangeConfiguration), FUNCTION(SetSequence),
        FUNCTION(ChangeSpeedOverride), FUNCTION(ReadMessages), FUNCTION(ReadRobotReferenceDynamics),
        FUNCTION(WriteFrameData), FUNCTION(WriteToolData), FUNCTION(WriteLoadData),
        FUNCTION(WriteRobotReferenceDynamics), FUNCTION(WriteRobotDefaultDynamics),
        FUNCTION(ReadRobotDefaultDynamics), FUNCTION(ReadFrameData), FUNCTION(ReadToolData), FUNCTION(ReadLoadData),
        FUNCTION(ReadRobotSWLimits), FUNCTION(GroupJog), FUNCTION(MoveLinearAbsolute), FUNCTION(MoveDirectAbsolute),
        FUNCTION(MoveAxesAbsolute), FUNCTION(GroupStop), FUNCTION(GroupContinue), FUNCTION(GroupInterrupt),
        FUNCTION(ReturnToPrimary)};
#undef FUNCTION
    int supported = 0;
    std::string missing;
    for (const auto& [name, value] : core) {
        supported += value ? 1 : 0;
        if (!value) missing += std::string(missing.empty() ? "" : ", ") + name;
    }
    show("Core functions supported", format("%d of %d", supported, static_cast<int>(core.size())));
    if (!missing.empty()) show("Core functions missing", missing);
}

void show_robot(SrciClient& client) {
    client.call([&] {
        section("Robot data (ReadRobotData, read by the RobotTask)");
        const auto& state = client.program().axes_group.State;
        const auto& robot = state.RobotData;
        show("RCManufacturer", robot.RCManufacturer.c_str());
        show("RCOrderID", robot.RCOrderID.c_str());
        show("RCSerialNumber", robot.RCSerialNumber.c_str());
        show("RASerialNumber", robot.RASerialNumber.c_str());
        show("RCFirmwareVersion", robot.RCFirmwareVersion.c_str());
        show("InterpreterCycleTime [ms]", static_cast<int>(robot.InterpreterCycleTime));
        show_supported_functions(robot.RCSupportedFunctions);

        show("operation mode", text(state.StatusRobotArm.OperationMode));

        section("Configuration (ExchangeConfiguration)");
        show("HighestToolIndex", static_cast<int>(state.ConfigurationData.HighestToolIndex));
        show("HighestFrameIndex", static_cast<int>(state.ConfigurationData.HighestFrameIndex));
        show("HighestLoadIndex", static_cast<int>(state.ConfigurationData.HighestLoadIndex));
    });
}

/// Lower and upper limit of J1..J6.
std::vector<std::pair<REAL, REAL>> read_limits(SrciClient& client) {
    section("Software limits (ReadRobotSWLimits)");
    MC_ReadRobotSWLimitsFB read;
    client.execute(read);
    const auto& l = read.OutCmd.LimitValues;
    std::vector<std::pair<REAL, REAL>> limits = {{l.J1LowerLimit, l.J1UpperLimit}, {l.J2LowerLimit, l.J2UpperLimit},
                                                 {l.J3LowerLimit, l.J3UpperLimit}, {l.J4LowerLimit, l.J4UpperLimit},
                                                 {l.J5LowerLimit, l.J5UpperLimit}, {l.J6LowerLimit, l.J6UpperLimit}};
    for (std::size_t j = 0; j < limits.size(); ++j) {
        show(format("J%d [deg]", static_cast<int>(j + 1)), format("%8.2f .. %8.2f", limits[j].first, limits[j].second));
    }
    return limits;
}

ReadActualPositionOutCmd read_position(SrciClient& client) {
    MC_ReadActualPositionFB read;
    client.execute(read);
    return read.OutCmd;
}

RobotJointPosition show_position(SrciClient& client) {
    section("Actual position (ReadActualPosition, tool 0 / frame 0)");
    const auto position = read_position(client);
    const auto& c = position.ActualCartesianPosition;
    show("joints [deg]", text(position.ActualJointPosition));
    show("cartesian [mm/deg]", format("X=%8.2f  Y=%8.2f  Z=%8.2f  Rx=%8.2f  Ry=%8.2f  Rz=%8.2f", c.X, c.Y, c.Z, c.Rx, c.Ry, c.Rz));
    return position.ActualJointPosition;
}

void show_messages(SrciClient& client) {
    section("Messages of the robot controller and the client");
    client.call([&] {
        int count = 0;
        for (const auto& m : client.program().message_log.data) {  // newest first
            if (m.MessageCode == 0 || ++count > 10) continue;
            show(format("severity %d, 16#%04X", static_cast<int>(m.Severity), static_cast<unsigned>(m.MessageCode)),
                 m.MessageText.c_str());
        }
        if (count == 0) show("messages", "none");
    });
}

void show_statistics(const TransportStatistics& s) {
    section("Transport");
    show("exchanges", std::to_string(s.exchanges));
    show("connections / timeouts", std::to_string(s.connects) + " / " + std::to_string(s.timeouts));
    show("round trip last / max [ms]", format("%.1f / %.1f", s.last_rtt * 1000, s.max_rtt * 1000));
}

// ---------------------------------------------------------------------------- move

bool confirm(const char* question) {
    std::printf("\n%s [yes/no] ", question);
    std::string answer;
    std::getline(std::cin, answer);
    return answer == "y" || answer == "yes";
}

void set_override(SrciClient& client, double percent) {
    MC_ChangeSpeedOverrideFB block;
    block.ParCmd.Override = static_cast<UINT>(percent);
    client.execute(block);
}

volatile std::sig_atomic_t interrupted = 0;

/// Ctrl+C while the robot is switched on: the program stops the robot (GroupStop) and switches it off.
/// A second Ctrl+C ends the program at once; the robot controller then detects the missing LifeSign.
class CtrlC {
public:
    CtrlC() {
        interrupted = 0;
        std::signal(SIGINT, [](int) {
            interrupted = 1;
            std::signal(SIGINT, SIG_DFL);
        });
    }
    ~CtrlC() { std::signal(SIGINT, SIG_DFL); }
    CtrlC(const CtrlC&) = delete;
    CtrlC& operator=(const CtrlC&) = delete;

    static void check() {
        if (interrupted != 0) throw std::runtime_error("cancelled with Ctrl+C");
    }
};

/// Starts a motion and waits for its end; hold: with HoldToRun (T1 / T2 external).
template <typename Move>
void run_move(SrciClient& client, MC_EnableRobotFB& enable, Move& move, bool hold) {
    client.start(move);
    client.run_until(
        [&] {
            CtrlC::check();
            if (hold) hold_to_run(enable, move);
            return move.Done || move.Error || move.CommandAborted;
        },
        30.0, "move");
    client.call([&] { enable.ParCmd.HoldToRun = false; });
    client.wait_done(move);
}

void move_joints(SrciClient& client, MC_EnableRobotFB& enable, const RobotJointPosition& target, double velocity, bool hold) {
    auto& move = client.create<MC_MoveAxesAbsoluteFB>();
    move.ParCmd.JointPosition = target;
    // optional parameter: % of the reference velocity, -1 = default dynamics of the RC. Acceleration and
    // deceleration stay at the default: not every RC supports them (16#8E03).
    move.ParCmd.VelocityRate = static_cast<REAL>(velocity);
    run_move(client, enable, move, hold);
}

/// Linear move with exact stop; TurnMode FREE and ConfigMode SAME (the defaults) are what the JAKA supports.
void move_linear(SrciClient& client, MC_EnableRobotFB& enable, const RobotCartesianPosition& target, double velocity, bool hold) {
    auto& move = client.create<MC_MoveLinearAbsoluteFB>();
    move.ParCmd.Position = target;
    move.ParCmd.VelocityRate = static_cast<REAL>(velocity);
    run_move(client, enable, move, hold);
}

/// Stops the robot after an error; the error itself is reported by the caller.
void stop_robot(SrciClient& client, MC_EnableRobotFB& enable) {
    std::printf("\n  stopping the robot (GroupStop)\n");
    client.call([&] { enable.ParCmd.HoldToRun = false; });
    try {
        client.execute<MC_GroupStopFB>(5.0, false);
    } catch (const SrciError&) {
    }
}

/// The target of the move is calculated from the position read before the robot was switched on. Some controllers
/// report only zeros without power: then the target would be far away, so the position is read again.
void check_position(SrciClient& client, const RobotJointPosition& before) {
    RobotJointPosition a = before;
    RobotJointPosition b = read_position(client).ActualJointPosition;
    show("position with power on", text(b));
    for (int j = 1; j <= 6; ++j) {
        if (!(std::abs(joint(a, j) - joint(b, j)) <= 0.5F)) {
            throw std::runtime_error(format("J%d: position %.2f before and %.2f after switching on - no motion", j, joint(a, j), joint(b, j)));
        }
    }
}

/// The robot must be in an external operation mode; true: T1 / T2, the motions need HoldToRun.
bool check_operation_mode(SrciClient& client, const Arguments& args) {
    const OperationMode mode = operation_mode(client);
    const bool manual = mode == OperationMode::T1_EXT || mode == OperationMode::T2_EXT;
    show("operation mode", text(mode));
    if (!manual && mode != OperationMode::AUTO_EXT) {
        throw std::runtime_error("the robot must be in an external operation mode");
    }
    if (manual && !args.hold_to_run) {
        throw std::runtime_error("T1 / T2 external: the robot moves only with --hold-to-run (see README.md)");
    }
    return manual;
}

void move_relative(SrciClient& client, const Arguments& args) {
    const auto limits = read_limits(client);
    const RobotJointPosition start = show_position(client);
    RobotJointPosition target = start;
    joint(target, args.joint) += static_cast<REAL>(args.delta);
    const REAL angle = joint(target, args.joint);
    const auto [lower, upper] = limits[static_cast<std::size_t>(args.joint - 1)];
    if (!(lower < angle && angle < upper)) {
        throw std::runtime_error(format("J%d target %.2f outside the SW limits %.2f .. %.2f", args.joint, angle, lower, upper));
    }

    section("Move");
    show("joint", format("J%d", args.joint));
    show("start -> target [deg]", format("%.2f -> %.2f -> back", angle - args.delta, angle));
    show("override / velocity [%]", format("%.0f / %.1f", args.override_, args.velocity));
    const bool manual = check_operation_mode(client, args);
    if (!args.yes && !confirm("THE ROBOT WILL MOVE. Is the working area clear?")) {
        std::printf("  cancelled\n");
        return;
    }
    client.execute<MC_GroupResetFB>();
    auto& enable = client.create<MC_EnableRobotFB>();
    client.enable(enable, ENABLE_TIME);
    show("EnableRobot", "enabled");
    const CtrlC ctrl_c;
    try {
        check_position(client, start);
        set_override(client, args.override_);
        move_joints(client, enable, target, args.velocity, manual);
        show("reached", text(read_position(client).ActualJointPosition));
        move_joints(client, enable, start, args.velocity, manual);
        show("back at start", text(read_position(client).ActualJointPosition));
    } catch (...) {
        stop_robot(client, enable);
        client.disable(enable);
        throw;
    }
    client.disable(enable);
    show("EnableRobot", "disabled");
}

// ---------------------------------------------------------------------------- tour

/// Linear and joint moves around the current position, each with an exact stop. The first move goes up, so
/// that everything else happens above the start position; the last one goes back down to it.
void tour(SrciClient& client, const Arguments& args) {
    constexpr REAL UP = 50.0F;      // [mm]
    constexpr REAL SQUARE = 40.0F;  // [mm]
    const auto limits = read_limits(client);
    const RobotJointPosition before = show_position(client);
    section("Tour");
    show("override / velocity [%]", format("%.0f / %.1f", args.override_, args.velocity));
    const bool manual = check_operation_mode(client, args);
    if (!args.yes && !confirm("THE ROBOT WILL MOVE (linear up to 50 mm, joints up to 30 deg). Is the working area clear?")) {
        std::printf("  cancelled\n");
        return;
    }
    client.execute<MC_GroupResetFB>();
    auto& enable = client.create<MC_EnableRobotFB>();
    client.enable(enable, ENABLE_TIME);
    show("EnableRobot", "enabled");
    const CtrlC ctrl_c;
    const auto line = [&](const char* name, const RobotCartesianPosition& target) {
        move_linear(client, enable, target, args.velocity, manual);
        const auto c = read_position(client).ActualCartesianPosition;
        show(name, format("X=%8.2f  Y=%8.2f  Z=%8.2f", c.X, c.Y, c.Z));
        if (!(std::abs(c.X - target.X) <= 1.0F && std::abs(c.Y - target.Y) <= 1.0F && std::abs(c.Z - target.Z) <= 1.0F)) {
            throw std::runtime_error("target position not reached");
        }
    };
    const auto axes = [&](const char* name, const RobotJointPosition& target) {
        RobotJointPosition wanted = target;
        for (int j = 1; j <= 6; ++j) {
            const auto [lower, upper] = limits[static_cast<std::size_t>(j - 1)];
            if (!(lower < joint(wanted, j) && joint(wanted, j) < upper)) {
                throw std::runtime_error(format("J%d target %.2f outside the SW limits", j, joint(wanted, j)));
            }
        }
        move_joints(client, enable, target, args.velocity, manual);
        RobotJointPosition actual = read_position(client).ActualJointPosition;
        show(name, text(actual));
        for (int j = 1; j <= 6; ++j) {
            if (!(std::abs(joint(actual, j) - joint(wanted, j)) <= 0.5F)) throw std::runtime_error("target position not reached");
        }
    };
    try {
        check_position(client, before);
        set_override(client, args.override_);
        const auto start = read_position(client).ActualCartesianPosition;
        auto above = start;
        above.Z += UP;
        line("linear: up", above);

        const RobotJointPosition home = read_position(client).ActualJointPosition;
        RobotJointPosition target = home;
        target.J1 += 10.0F;
        axes("axes: J1 +10", target);
        target.J1 -= 20.0F;
        axes("axes: J1 -10", target);
        axes("axes: J1 back", home);
        target = home;
        target.J4 += 10.0F;
        target.J5 -= 10.0F;
        target.J6 += 30.0F;
        axes("axes: J4 J5 J6 together", target);
        axes("axes: wrist back", home);

        auto corner = above;  // a square, first away from the base
        const REAL out = above.X < 0 ? -SQUARE : SQUARE;
        corner.X += out;
        line("linear: square 1", corner);
        corner.Y += SQUARE;
        line("linear: square 2", corner);
        corner.X -= out;
        line("linear: square 3", corner);
        line("linear: square 4", above);
        line("linear: down, start", start);
    } catch (...) {
        stop_robot(client, enable);
        client.disable(enable);
        throw;
    }
    client.disable(enable);
    show("EnableRobot", "disabled");
}

// ---------------------------------------------------------------------------- blending

struct Probe {
    const char* name;
    BlendingMode mode;
    REAL parameter[2];
};
// blending modes of spec table 6-9 with a typical parameter
const Probe EXACT_STOP = {"EXACT_STOP", BlendingMode::EXACT_STOP, {0.0F, 0.0F}};
const Probe BLENDING_PROBES[] = {
    {"DEFINED_VELOCITY", BlendingMode::DEFINED_VELOCITY, {50.0F, 0.0F}},          // velocity at the corner [%]
    {"CORNER_DISTANCE", BlendingMode::CORNER_DISTANCE, {5.0F, 0.0F}},             // radius [mm]
    {"MAX_CORNER_DEVIATION", BlendingMode::MAX_CORNER_DEVIATION, {2.0F, 0.0F}},   // deviation [mm]
    {"CORNER_DISTANCE_2R", BlendingMode::CORNER_DISTANCE_2R, {5.0F, 5.0F}},       // radius before / after [mm]
    {"RAMP_OVERLAP", BlendingMode::RAMP_OVERLAP, {50.0F, 0.0F}},                  // overlap of the ramps [%]
    {"CORNER_DISTANCE_1R", BlendingMode::CORNER_DISTANCE_1R, {5.0F, 0.0F}},       // radius [mm]
};

struct Combination {
    std::string name;
    TurnMode turn;
    INT config;  // 0 USE_CONFIG, 1 SAME, 2 FREE for shoulder, elbow and wrist
};

const char* reason(WORD error_id) {
    switch (error_id) {
        case 0x8E05: return " (BlendingMode not supported)";
        case 0x8E09: return " (ConfigMode not supported)";
        case 0x8E10: return " (TurnMode not supported)";
        case 0x8E19: return " (ConfigModes must be identical)";
        default: return "";
    }
}

/// Runs first (the probe) and back (EXACT_STOP); "accepted" or the reason why the RC refused the probe.
template <typename Move>
std::string run_pair(SrciClient& client, Move& first, Move& back) {
    // 1. the probe move alone: a rejected command answers with ERROR at once; an accepted one with blending
    //    may wait (BUFFERED) for its successor
    WORD error_id = 0;
    client.start(first);
    try {
        client.run_until(
            [&] {
                if (first.Error) error_id = first.ErrorID;
                return first.Error || first.Done || first.Active || first.CommandAborted;
            },
            2.0, "probe move");
    } catch (const WaitTimeoutError&) {
    }
    if (error_id != 0) {
        client.wait_done(first, 5.0, false);
        return format("rejected 16#%04X", static_cast<unsigned>(error_id)) + reason(error_id);
    }
    // 2. accepted (or still waiting): the move back
    client.start(back);
    std::string result = "accepted";
    try {
        client.wait_done(first, 15.0);
    } catch (const CommandError& e) {
        result = format("rejected 16#%04X", static_cast<unsigned>(e.error_id)) + reason(e.error_id);
    } catch (const WaitTimeoutError&) {
        result = "no answer within 15 s";
    }
    try {
        client.wait_done(back, result == "accepted" ? 15.0 : 3.0);
    } catch (const SrciError& e) {
        if (result == "accepted") result = std::string("accepted, but the move back failed: ") + e.what();
    }
    return result;
}

/// A tiny move (1 mm up / J6 +0.5 deg) with the blending mode and an EXACT_STOP move back.
std::string probe(SrciClient& client, bool linear, const Probe& p, const Combination& c) {
    CtrlC::check();
    const auto position = read_position(client);
    if (linear) {
        auto& first = client.create<MC_MoveLinearAbsoluteFB>();
        auto& back = client.create<MC_MoveLinearAbsoluteFB>();
        for (auto* move : {&first, &back}) {
            move->ParCmd.Position = position.ActualCartesianPosition;
            move->ParCmd.TurnMode = c.turn;
            move->ParCmd.ConfigMode.Shoulder = static_cast<ArmConfigShoulder>(c.config);
            move->ParCmd.ConfigMode.Elbow = static_cast<ArmConfigElbow>(c.config);
            move->ParCmd.ConfigMode.Wrist = static_cast<ArmConfigWrist>(c.config);
        }
        first.ParCmd.Position.Z += 1.0F;
        first.ParCmd.BlendingMode = p.mode;
        first.ParCmd.BlendingParameter[0] = p.parameter[0];
        first.ParCmd.BlendingParameter[1] = p.parameter[1];
        return run_pair(client, first, back);
    }
    auto& first = client.create<MC_MoveAxesAbsoluteFB>();
    auto& back = client.create<MC_MoveAxesAbsoluteFB>();
    first.ParCmd.JointPosition = back.ParCmd.JointPosition = position.ActualJointPosition;
    first.ParCmd.JointPosition.J6 += 0.5F;
    first.ParCmd.BlendingMode = p.mode;
    first.ParCmd.BlendingParameter[0] = p.parameter[0];
    first.ParCmd.BlendingParameter[1] = p.parameter[1];
    return run_pair(client, first, back);
}

/// After a failed probe: stop, robot off, GroupReset, robot on. The JAKA switches its drives off after a
/// rejected command (EnableRobot goes to ERROR), so every probe starts from a freshly enabled robot.
void restart(SrciClient& client, MC_EnableRobotFB& enable) {
    const auto attempt = [](auto&& action) {
        try {
            action();
        } catch (const SrciError&) {
        }
    };
    attempt([&] { client.execute<MC_GroupResetFB>(5.0, false); });
    attempt([&] { client.execute<MC_GroupStopFB>(5.0, false); });
    bool paused = false;
    client.call([&] { paused = client.program().axes_group.State.StatusRobotArm.PrimarySequencePaused; });
    if (paused) attempt([&] { client.execute<MC_GroupContinueFB>(5.0, false); });
    attempt([&] { client.disable(enable); });
    attempt([&] { client.execute<MC_GroupResetFB>(5.0, false); });
    client.enable(enable, ENABLE_TIME);
}

void probe_blending(SrciClient& client, const Arguments& args) {
    section("TurnMode and blending modes");
    if (!args.yes && !confirm("THE ROBOT WILL MOVE A LITTLE (1 mm / 0.5 deg). Is the working area clear?")) {
        std::printf("  cancelled\n");
        return;
    }
    client.execute<MC_GroupResetFB>();
    auto& enable = client.create<MC_EnableRobotFB>();
    client.enable(enable, ENABLE_TIME);
    const CtrlC ctrl_c;
    try {
        set_override(client, args.override_);
        // 1. TurnMode x ConfigMode of linear moves (without blending)
        std::vector<Combination> accepted;
        const std::pair<const char*, TurnMode> turns[] = {
            {"USE_TURN_NUMBER", TurnMode::USE_TURN_NUMBER}, {"SAME", TurnMode::SAME}, {"FREE", TurnMode::FREE}};
        const char* const configs[] = {"USE_CONFIG", "SAME", "FREE"};
        for (const auto& [turn_name, turn] : turns) {
            for (INT config = 0; config < 3; ++config) {
                const Combination c{std::string("TurnMode ") + turn_name + ", ConfigMode " + configs[config], turn, config};
                const std::string result = probe(client, true, EXACT_STOP, c);
                show(c.name, result);
                if (result == "accepted") {
                    accepted.push_back(c);
                } else {
                    restart(client, enable);
                }
            }
        }
        // 2. blending modes: linear with the first working combination, joint moves
        if (accepted.empty()) {
            show("blending", "not tested - no TurnMode / ConfigMode works for MoveLinearAbsolute");
        } else {
            for (const Probe& p : BLENDING_PROBES) {
                for (const bool linear : {true, false}) {
                    const std::string result = probe(client, linear, p, accepted.front());
                    show(std::string(p.name) + (linear ? " (linear)" : " (axes)"), result);
                    if (result != "accepted") restart(client, enable);
                }
            }
        }
    } catch (...) {
        stop_robot(client, enable);
        client.disable(enable);
        throw;
    }
    client.disable(enable);
}

// ---------------------------------------------------------------------------- main

int usage(const std::string& error = "") {
    if (!error.empty()) std::printf("error: %s\n\n", error.c_str());
    std::printf(
        "usage: minicobo info | move | tour | blending [options]\n"
        "  --host 192.168.2.10  --port 5000   PLC gateway\n"
        "  --length 256         telegram length [bytes] per direction\n"
        "  --joint 6  --delta 5 move: joint and relative move [deg]\n"
        "  --override 10        speed override [%%]\n"
        "  --velocity 10        velocity rate [%%], -1 = default dynamics of the RC\n"
        "  --lifesign-ms 500    LifeSign timeout\n"
        "  --timeout 15         time for the initialization [s]\n"
        "  --force-core         ignore RCSupportedFunctions for the profile Core (JAKA firmware 3.3.15)\n"
        "  --hold-to-run        move, tour: allow T1 / T2 external, the program sets HoldToRun\n"
        "  --yes                move without asking\n"
        "  --log FILE           log file (default minicobo_<date>_<time>.log), --no-log: none\n"
        "  --trace-all          log file: every telegram (else only changes)\n"
        "  --debug              show the log on the console as well\n");
    return 2;
}

int run(const Arguments& args) {
    LogFile log(args.log, args.debug);
    TracedTransport transport(args, log);
    try {
        transport.connect();
    } catch (const TransportConnectError& e) {
        std::printf("\nERROR: %s\n  is the PLC running, FB_SrciTcpIpBridge enabled (Listening) and the port open in the firewall?\n",
                    e.what());
        return 1;
    }
    SrciClient client(transport);
    auto& cfg = client.program().ParCfg;
    // a PC is no real-time system: more margin than the 50 ms default before the RC considers the connection lost
    cfg.Com.LifeSignTimeOut = static_cast<TIME>(args.lifesign_ms);
    cfg.Rob.Parameter.MessageLevel = MessageLevel::WARNING;  // messages of the robot controller from WARNING on
    client.program().external_logger = &log;
    client.program().log_level = Severity::DEBUG;
    if (args.force_core) client.program().add(client.create<ForceCoreFunctions>());
    int result = 0;
    try {
        initialize(client, args.timeout);
        show_robot(client);
        if (args.command == "info") {
            read_limits(client);
            show_position(client);
        } else if (args.command == "move") {
            move_relative(client, args);
        } else if (args.command == "tour") {
            tour(client, args);
        } else {
            probe_blending(client, args);
        }
    } catch (const std::exception& e) {
        std::printf("\nERROR: %s\n", e.what());
        result = 1;
    }
    show_messages(client);
    client.close();  // stops the cycle thread; the RC detects the missing LifeSign
    show_statistics(transport.statistics);
    return result;
}

}  // namespace

int main(int argc, char** argv) {
    Arguments args;
    if (argc > 1) args.command = argv[1];
    if (args.command != "info" && args.command != "move" && args.command != "tour" && args.command != "blending") return usage();
    try {
        for (int i = 2; i < argc; ++i) {
            const std::string name = argv[i];
            if (name == "--yes") {
                args.yes = true;
            } else if (name == "--force-core") {
                args.force_core = true;
            } else if (name == "--hold-to-run") {
                args.hold_to_run = true;
            } else if (name == "--debug") {
                args.debug = true;
            } else if (name == "--trace-all") {
                args.trace_all = true;
            } else if (name == "--no-log") {
                args.no_log = true;
            } else if (i + 1 >= argc) {
                return usage("unknown option or missing value: " + name);
            } else {
                const std::string value = argv[++i];
                if (name == "--host") args.host = value;
                else if (name == "--port") args.port = std::stoi(value);
                else if (name == "--length") args.length = std::stoi(value);
                else if (name == "--joint") args.joint = std::stoi(value);
                else if (name == "--delta") args.delta = std::stod(value);
                else if (name == "--override") args.override_ = std::stod(value);
                else if (name == "--velocity") args.velocity = std::stod(value);
                else if (name == "--lifesign-ms") args.lifesign_ms = std::stoi(value);
                else if (name == "--timeout") args.timeout = std::stod(value);
                else if (name == "--log") args.log = value;
                else return usage("unknown option " + name);
            }
        }
    } catch (const std::exception&) {
        return usage("invalid number");
    }
    if (args.joint < 1 || args.joint > 6) return usage("--joint must be 1..6");
    if (args.delta == 0 || !(std::abs(args.delta) <= MAX_DELTA)) return usage("--delta must be within -30..30 and not 0");
    if (!(args.override_ >= 1 && args.override_ <= 100)) return usage("--override must be 1..100");
    if (!((args.velocity > 0 && args.velocity <= 100) || args.velocity == -1)) return usage("--velocity must be 0 < x <= 100 or -1");
    if (args.length < 64 || args.length > 1024) return usage("--length must be 64..1024");
    if (args.no_log) {
        args.log.clear();
    } else if (args.log.empty()) {
        const std::time_t now = std::time(nullptr);
        char name[64];
        std::strftime(name, sizeof(name), "minicobo_%Y%m%d_%H%M%S.log", std::localtime(&now));
        args.log = name;
    }
    try {
        std::printf("SRCI gateway %s:%d, telegrams %d byte%s%s\n", args.host.c_str(), args.port, args.length,
                    args.log.empty() ? "" : ", log file ", args.log.c_str());
        const int result = run(args);
        std::printf("\n%s\n", result == 0 ? "done" : "FAILED");
        return result;
    } catch (const std::exception& e) {
        std::printf("\nERROR: %s\n", e.what());
        return 1;
    }
}
