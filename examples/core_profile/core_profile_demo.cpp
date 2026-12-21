// SRCI example: every function of the profile "Core" (spec V1.5.9, table 5-2).
//
//     core_profile_demo --gateway 192.168.0.10:5000 [--length 256] [--debug]
//
// The demo moves the robot - check the positions below first.
// Explained step by step in README.md next to this file.
//
// SPDX-License-Identifier: MIT
#include <cstdio>
#include <cstdlib>
#include <string>

#include "srci/api.hpp"
#include "srci/fb.hpp"

using namespace srci;

namespace {

constexpr USINT TOOL = 1;  // tool of all motions (index 0 = flange is fixed on the RC)

// ---------------------------------------------------------------------------- output

void section(const std::string& title) {
    const std::size_t rest = title.size() < 70 ? 70 - title.size() : 0;
    std::printf("\n=== %s %s\n", title.c_str(), std::string(rest, '=').c_str());
}

void show(const char* name, const std::string& value) { std::printf("  %-28s %s\n", name, value.c_str()); }
void show(const char* name, const char* value) { show(name, std::string(value)); }
void show(const char* name, bool value) { show(name, value ? "TRUE" : "FALSE"); }
void show(const char* name, REAL value) { std::printf("  %-28s %.2f\n", name, value); }
void show(const char* name, int value) { std::printf("  %-28s %d\n", name, value); }

void show_joints(const char* name, const RobotJointPosition& p) {
    std::printf("  %-28s J1=%8.2f  J2=%8.2f  J3=%8.2f  J4=%8.2f  J5=%8.2f  J6=%8.2f\n", name, p.J1, p.J2, p.J3, p.J4,
                p.J5, p.J6);
}

void show_cartesian(const char* name, const RobotCartesianPosition& p) {
    std::printf("  %-28s X=%8.2f  Y=%8.2f  Z=%8.2f  Rx=%8.2f  Ry=%8.2f  Rz=%8.2f\n", name, p.X, p.Y, p.Z, p.Rx, p.Ry,
                p.Rz);
}

/// Every log entry of the library on the console (--debug).
class ConsoleLogger : public IMessageLogger {
public:
    void AddMessageLog(const AlarmMessage& message) override { std::printf("[message] %s\n", message.MessageText.c_str()); }
    void AddSystemLog(const STRING<255>& line) override { std::printf("[log] %s\n", line.c_str()); }
};

// ---------------------------------------------------------------------------- 1. RobotTask

void configure(RobotProgram& program) {
    auto& cfg = program.ParCfg;
    // cyclic position data RC -> PLC for MC_ReadActualPositionCyclicFB (spec 5.6.3)
    cfg.Rob.OptionalCyclic.UseJointPosition = true;
    cfg.Rob.OptionalCyclic.UseCartesianPosition = true;
    // messages of the robot controller from severity WARNING on (read by the RobotTask)
    cfg.Rob.Parameter.MessageLevel = MessageLevel::WARNING;
    cfg.Com.LifeSignTimeOut = 500;  // [ms] a PC is no real-time system (default 50)
}

void demo_robot_task(SrciClient& client) {
    section("RobotTask - initialization");
    client.wait_initialized(10.0);
    client.call([&] {  // between two cycles: the values belong together
        const auto& program = client.program();
        const auto& state = program.axes_group.Cyclic.RobToPlc;
        show("Initialized", program.robot_task.Initialized);
        show("TelegramState", static_cast<int>(state.TelegramState));
        std::printf("  %-28s %d.%d\n", "SRCI version RC", state.SRCIVersion.MajorVersion, state.SRCIVersion.MinorVersion);
    });
    show("cycles until initialized", static_cast<int>(client.cycle()));
}

// ---------------------------------------------------------------------------- 2. robot data, configuration, messages

void demo_robot_data_configuration_messages(SrciClient& client) {
    section("RobotTask - robot data, configuration, messages");
    // ReadRobotData, ExchangeConfiguration and ReadMessages are executed by the RobotTask itself (during the
    // initialization, ReadMessages permanently). Their results are available in the axes group and in the
    // outputs of the RobotTask - the blocks are not called by the user.
    client.call([&] {
        const auto& state = client.program().axes_group.State;
        const auto& robot = state.RobotData;  // ReadRobotData
        show("RCManufacturer", robot.RCManufacturer.c_str());
        show("RCSerialNumber", robot.RCSerialNumber.c_str());
        show("RCFirmwareVersion", robot.RCFirmwareVersion.c_str());
        show("InterpreterCycleTime [ms]", static_cast<int>(robot.InterpreterCycleTime));
        show("supports MoveLinearAbsolute", robot.RCSupportedFunctions.MoveLinearAbsolute);
        const auto& config = state.ConfigurationData;  // ExchangeConfiguration
        show("HighestToolIndex", static_cast<int>(config.HighestToolIndex));
        show("HighestFrameIndex", static_cast<int>(config.HighestFrameIndex));
        show("HighestLoadIndex", static_cast<int>(config.HighestLoadIndex));
        int messages = 0;
        for (const auto& m : client.program().message_log.data) messages += m.MessageCode != 0 ? 1 : 0;
        show("messages in the buffer", messages);  // ReadMessages + client
    });
}

void demo_group_reset_and_enable(SrciClient& client, MC_EnableRobotFB& enable) {
    section("GroupReset, EnableRobot");
    client.execute<MC_GroupResetFB>();
    show("GroupReset", "done");
    client.enable(enable);  // keep Enable = TRUE while the robot shall have power
    show("EnableRobot", "enabled");
}

void demo_change_speed_override(SrciClient& client, UINT percent) {
    section("ChangeSpeedOverride");
    MC_ChangeSpeedOverrideFB ov;
    ov.ParCmd.Override = percent;
    client.execute(ov);
    show("Override [%]", static_cast<int>(percent));
}

// ---------------------------------------------------------------------------- 3. positions

void demo_read_actual_position(SrciClient& client) {
    section("ReadActualPosition");
    MC_ReadActualPositionFB rp;
    client.execute(rp);
    show_joints("joints", rp.OutCmd.ActualJointPosition);
    show_cartesian("cartesian", rp.OutCmd.ActualCartesianPosition);
}

void demo_read_actual_position_cyclic(SrciClient& client, MC_ReadActualPositionCyclicFB& cyclic) {
    section("ReadActualPositionCyclic");
    // needs the cyclic position data (Rob.OptionalCyclic, see configure);
    // no command: the block copies the positions of every received telegram
    cyclic.ParCmd.ReadJointPosition = true;
    cyclic.ParCmd.ReadCartesianPosition = true;
    client.enable(cyclic);  // stays enabled: OutCmd follows the robot in every cycle
    client.run(2);
    client.call([&] { show_joints("joints", cyclic.OutCmd.JointPosition); });
}

// ---------------------------------------------------------------------------- 4. tool, frame, load, dynamics

void demo_tool_frame_load(SrciClient& client) {
    section("WriteToolData / ReadToolData");
    MC_WriteToolDataFB wt;
    wt.ParCmd.ToolNo = TOOL;
    wt.ParCmd.ToolData.Z = 150.0F;  // TCP 150 mm in front of the flange
    wt.ParCmd.ToolData.LoadNo = 1;  // load of the tool
    client.execute(wt);
    MC_ReadToolDataFB rt;
    rt.ParCmd.ToolNo = TOOL;
    client.execute(rt);
    const auto& tool = rt.OutCmd.ToolData;
    std::printf("  %-28s X=%.1f Y=%.1f Z=%.1f Load=%d\n", "Tool[1]", tool.X, tool.Y, tool.Z, tool.LoadNo);

    section("WriteFrameData / ReadFrameData");
    MC_WriteFrameDataFB wf;
    wf.ParCmd.FrameNo = 1;
    wf.ParCmd.FrameData.X = 500.0F;  // work piece origin
    wf.ParCmd.FrameData.Y = -200.0F;
    client.execute(wf);
    MC_ReadFrameDataFB rf;
    rf.ParCmd.FrameNo = 1;
    client.execute(rf);
    const auto& frame = rf.OutCmd.FrameData;
    std::printf("  %-28s X=%.1f Y=%.1f Z=%.1f\n", "Frame[1]", frame.X, frame.Y, frame.Z);

    section("WriteLoadData / ReadLoadData");
    MC_WriteLoadDataFB wl;
    wl.ParCmd.LoadNo = 1;
    wl.ParCmd.LoadData.Mass = 2.5F;  // kg
    wl.ParCmd.LoadData.Z = 80.0F;    // center of mass 80 mm in front of the flange
    client.execute(wl);
    MC_ReadLoadDataFB rl;
    rl.ParCmd.LoadNo = 1;
    client.execute(rl);
    const auto& load = rl.OutCmd.LoadData;
    std::printf("  %-28s Mass=%.2f kg  center of mass Z=%.1f\n", "Load[1]", load.Mass, load.Z);
}

void demo_limits_and_dynamics(SrciClient& client) {
    section("ReadRobotSWLimits");
    MC_ReadRobotSWLimitsFB sw;
    client.execute(sw);
    const auto& lim = sw.OutCmd.LimitValues;
    std::printf("  %-28s %.1f .. %.1f\n", "J1", lim.J1LowerLimit, lim.J1UpperLimit);
    std::printf("  %-28s %.1f .. %.1f\n", "J2", lim.J2LowerLimit, lim.J2UpperLimit);

    section("Read/WriteRobotDefaultDynamics");
    MC_ReadRobotDefaultDynamicsFB rd;
    client.execute(rd);
    show("VelocityRate [%] (read)", rd.OutCmd.DynamicValues.VelocityRate);
    MC_WriteRobotDefaultDynamicsFB wd;
    wd.ParCmd.DynamicValues = rd.OutCmd.DynamicValues;  // change one value, keep the others
    wd.ParCmd.DynamicValues.VelocityRate = 50.0F;
    client.execute(wd);
    client.execute(rd);
    show("VelocityRate [%] (new)", rd.OutCmd.DynamicValues.VelocityRate);

    section("Read/WriteRobotReferenceDynamics");
    MC_ReadRobotReferenceDynamicsFB rr;
    client.execute(rr);
    show("VelocityReference", rr.OutCmd.DynamicValues.VelocityReference);
    show("AccelerationReference", rr.OutCmd.DynamicValues.AccelerationReference);
    MC_WriteRobotReferenceDynamicsFB wr;
    wr.ParCmd.DynamicValues = rr.OutCmd.DynamicValues;  // write back unchanged
    client.execute(wr);
    show("WriteRobotReferenceDynamics", "done");
}

// ---------------------------------------------------------------------------- 5. motion

/// Joint move to J1 (all other joints 0) with the tool written in demo_tool_frame_load.
void set_target(MC_MoveAxesAbsoluteFB& move, REAL j1) {
    move.ParCmd.JointPosition.J1 = j1;
    move.ParCmd.ToolNo = TOOL;
    // VelocityRate, AccelerationRate, DecelerationRate, JerkRate: default -1.0 = default dynamics
}

void set_target(MC_MoveLinearAbsoluteFB& move, REAL x, REAL y, REAL z) {
    move.ParCmd.Position.X = x;
    move.ParCmd.Position.Y = y;
    move.ParCmd.Position.Z = z;
    move.ParCmd.ToolNo = TOOL;
}

void demo_moves(SrciClient& client, MC_ReadActualPositionCyclicFB& cyclic) {
    section("MoveAxesAbsolute");
    MC_MoveAxesAbsoluteFB home;
    set_target(home, 0.0F);
    client.execute(home);
    show("at home", "J1..J6 = 0");

    section("MoveDirectAbsolute (PTP to a cartesian position)");
    MC_MoveDirectAbsoluteFB md;
    md.ParCmd.Position.X = 30.0F;
    md.ParCmd.Position.Y = 10.0F;
    md.ParCmd.Position.Z = 20.0F;
    md.ParCmd.ToolNo = TOOL;
    client.execute(md);
    show_cartesian("reached", md.ParCmd.Position);

    section("MoveLinearAbsolute, buffered behind a second MoveLinearAbsolute");
    // create(): blocks that run in the background belong to the client
    auto& first = client.create<MC_MoveLinearAbsoluteFB>();
    set_target(first, 40.0F, 10.0F, 20.0F);
    first.ParCmd.VelocityRate = 50.0F;  // 50 % of the reference velocity
    auto& second = client.create<MC_MoveLinearAbsoluteFB>();
    second.AbortingMode = AbortingMode::BUFFER;  // default: wait for the previous motion (ABORT: replace it)
    set_target(second, 40.0F, 30.0F, 20.0F);
    client.start(first);
    client.start(second);  // executed after the first one
    client.run(3);
    client.call([&] { show("second.CommandBuffered", second.CommandBuffered); });
    client.wait_done(first);
    client.call([&] { show("first done, second active", second.Active || second.Busy); });
    client.wait_done(second);
    show("second done", "yes");
    // the enabled MC_ReadActualPositionCyclicFB follows the robot in every cycle:
    client.call([&] { show_cartesian("cyclic position", cyclic.OutCmd.CartesianPosition); });
}

void demo_interrupt_jog_return_continue(SrciClient& client) {
    section("GroupInterrupt, GroupJog, ReturnToPrimary, GroupContinue");
    auto& mv = client.create<MC_MoveAxesAbsoluteFB>();
    set_target(mv, 60.0F);
    client.start(mv);
    client.idle(0.3);  // the motion is running
    client.execute<MC_GroupInterruptFB>();
    show("interrupted", "primary sequence paused");

    // jogging runs in the secondary sequence while the primary sequence is interrupted
    auto& jog = client.create<MC_GroupJogFB>();
    jog.ParCmd.Mode = JogMode::JOG_AXES;
    jog.ParCmd.Override = 50;
    jog.ParCmd.ToolNo = TOOL;
    client.enable(jog);
    client.call([&] { jog.ParCmd.Control.Y_J2_Pos = true; });  // J2 + (hold-to-run like a jog key)
    client.idle(0.3);
    client.call([&] {
        show("MotionActive while jogging", jog.OutCmd.MotionActive);
        jog.ParCmd.Control.Y_J2_Pos = false;
    });
    client.idle(0.1);
    client.disable(jog);

    // back to the position where the primary sequence was interrupted
    auto& rtp = client.create<MC_ReturnToPrimaryFB>();
    rtp.ParCmd.ToolNo = TOOL;  // tool of the interrupted motion, else the RC refuses (16#8C26)
    rtp.ParCmd.TrajectoryMode = TrajectoryMode::LINEAR_MOVEMENT;  // linear or PTP, 0 is invalid
    rtp.Enable = true;
    client.add(rtp);  // Enable-type: moves while Enable = TRUE, Done at the position
    client.run_until([&] { return rtp.Done || rtp.Error; }, 30.0, "ReturnToPrimary");
    client.call([&] { show("ReturnToPrimary.Progress [%]", rtp.OutCmd.Progress); });
    client.disable(rtp);

    client.execute<MC_GroupContinueFB>();
    client.wait_done(mv);
    show("interrupted move", "finished after GroupContinue");
}

void demo_group_stop(SrciClient& client) {
    section("GroupStop");
    auto& mv = client.create<MC_MoveAxesAbsoluteFB>();
    set_target(mv, -60.0F);
    client.start(mv);
    client.idle(0.3);
    client.execute<MC_GroupStopFB>();
    bool aborted = false;
    client.run_until(
        [&] {
            aborted = mv.CommandAborted;
            return mv.CommandAborted || mv.Done || mv.Error;
        },
        10.0, "abort");
    show("move CommandAborted", aborted);
    client.wait_done(mv, 10.0, false);  // resets Execute and removes the aborted block
}

void demo_set_sequence(SrciClient& client) {
    section("SetSequence");
    MC_SetSequenceFB seq;
    seq.ParCmd.TargetSequence = SequenceFlag::SECONDARY_SEQUENCE;
    client.execute(seq);
    show("active sequence", "SECONDARY");
    seq.ParCmd.TargetSequence = SequenceFlag::PRIMARY_SEQUENCE;
    client.execute(seq);
    show("active sequence", "PRIMARY");
}

// ---------------------------------------------------------------------------- 6. logs

void demo_logs(SrciClient& client) {
    section("Client log / server log / messages");
    // Client log (CreateClientLog / ReadClientLog): every block writes into the system log of the axes group -
    // the RobotTask output SystemLog (ring buffer, newest entry first) and the external logger.
    // Server log (CreateServerLog / ReadServerLog): not implemented in the PLC library yet.
    client.call([&] {
        const auto& program = client.program();
        for (int i = 0; i < 3; ++i) std::printf("    %s\n", program.system_log[i].c_str());
        // Messages of the RC (read by the RobotTask) and of the commands: RobotTask output MessageLog
        for (int i = 0; i < 3; ++i) {
            const auto& m = program.message_log[i];
            if (m.MessageCode != 0) std::printf("    severity %d: %s\n", static_cast<int>(m.Severity), m.MessageText.c_str());
        }
    });
}

}  // namespace

// ---------------------------------------------------------------------------- main

int main(int argc, char** argv) {
    std::string host;
    int port = 5000;
    int length = 256;  // bytes per direction, must match the gateway / robot configuration
    bool debug = false;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--debug") {
            debug = true;
        } else if (arg == "--gateway" && i + 1 < argc) {
            host = argv[++i];
            const auto colon = host.rfind(':');
            if (colon != std::string::npos) {
                port = std::atoi(host.c_str() + colon + 1);
                host.resize(colon);
            }
        } else if (arg == "--length" && i + 1 < argc) {
            length = std::atoi(argv[++i]);
        } else {
            host.clear();
            break;
        }
    }
    if (host.empty() || port <= 0 || length <= 0) {
        std::printf("usage: core_profile_demo --gateway HOST:PORT [--length 256] [--debug]\nTHE ROBOT MOVES.\n");
        return 2;
    }

    try {
        ConsoleLogger logger;
        TcpOptions options;
        options.response_timeout = 0.5;
        TcpTransport transport(host, port, static_cast<std::size_t>(length), static_cast<std::size_t>(length), options);
        SrciClient client(transport);
        configure(client.program());
        if (debug) {
            client.program().external_logger = &logger;
            client.program().log_level = Severity::DEBUG;
        }
        auto& enable = client.create<MC_EnableRobotFB>();
        auto& cyclic = client.create<MC_ReadActualPositionCyclicFB>();
        demo_robot_task(client);
        demo_robot_data_configuration_messages(client);
        demo_group_reset_and_enable(client, enable);
        demo_change_speed_override(client, 100);
        demo_read_actual_position(client);
        demo_read_actual_position_cyclic(client, cyclic);
        demo_tool_frame_load(client);
        demo_limits_and_dynamics(client);
        demo_moves(client, cyclic);
        demo_interrupt_jog_return_continue(client);
        demo_group_stop(client);
        demo_set_sequence(client);
        demo_logs(client);
        section("EnableRobot - disable");
        client.disable(cyclic);
        client.disable(enable);
        show("EnableRobot", "disabled");
    } catch (const std::exception& e) {
        std::printf("\nERROR: %s\n", e.what());
        return 1;
    }
    std::printf("\nall Core functions executed\n");
    return 0;
}
