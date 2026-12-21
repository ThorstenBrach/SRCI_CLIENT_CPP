// SRCI Robot Library - C++ client: RobotProgram and SrciClient
// SPDX-License-Identifier: MIT
#pragma once

#include <condition_variable>
#include <cstdint>
#include <exception>
#include <functional>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

#include "srci/axes_group.hpp"
#include "srci/fb/General/MC_RobotTask/MC_RobotTaskFB.hpp"
#include "srci/interfaces/IMessageLogger.hpp"
#include "srci/transport.hpp"

namespace srci {

/// Version of the client = version of the PLC library it is generated from.
inline constexpr const char* CLIENT_VERSION = "1.5.8.1";

/// Current date and time in the local time zone, input SystemTime of MC_RobotTaskFB.
SystemTime system_time_now();

/// The "PLC program" around MC_RobotTaskFB: RobotTask, user data (tools, frames, loads, logs ...) and the
/// function blocks. One cycle calls the blocks in the order they were added, then the RobotTask, which
/// builds the telegram from the commands of this cycle.
///
/// The object is large (arrays and logs of the PLC program): do not put it on the stack.
class RobotProgram {
public:
    explicit RobotProgram(std::size_t send_size = 256, std::size_t recv_size = 256, const char* robot_name = "Robot1");
    RobotProgram(const RobotProgram&) = delete;
    RobotProgram& operator=(const RobotProgram&) = delete;

    /// Adds a function block: it is called in every cycle until remove(). The program keeps a reference,
    /// so the block must live as long as it is part of the program.
    template <typename FB>
    void add(FB& block) {
        if (contains(block)) return;
        block.AxesGroup = &axes_group;
        if (external_logger != nullptr) {
            block.ExternalLogger = external_logger;
            block.LogLevel = log_level;
        }
        _blocks.push_back({&block, [&block] { block(); }});
    }
    void remove(const FunctionBlock& block);
    bool contains(const FunctionBlock& block) const;

    /// One cycle: telegram of the robot in (recv_size bytes), telegram to the robot out (send_size bytes).
    void step(const std::uint8_t* robot_in_data, std::uint8_t* robot_out_data);

    bool initialized() const { return robot_task.Initialized || robot_task.Synchronized; }
    /// True when commands can be sent (RobotTask initialized).
    bool commands_enabled() const { return axes_group.State.CMDsEnabled; }

    const std::size_t send_size;
    const std::size_t recv_size;
    MC_RobotTaskFB robot_task;
    AxesGroup axes_group;
    /// Configuration of the RobotTask (its input ParCfg), used for the initialization.
    RobotTaskParCfg& ParCfg = robot_task.ParCfg;

    ARRAY<0, RobotLibraryParameter::TOOL_MAX - 1, Tool> tools;
    ARRAY<0, RobotLibraryParameter::FRAME_MAX - 1, Frame> frames;
    ARRAY<0, RobotLibraryParameter::LOAD_MAX - 1, Load> loads;
    ARRAY<0, RobotLibraryParameter::WORK_AREAS_MAX - 1, RobotWorkArea> work_areas;
    SWLimits sw_limits;
    DefaultDynamics default_dynamics;
    ReferenceDynamics reference_dynamics;
    UserData user_data;
    ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX, STRING<255>> system_log;     ///< newest entry first
    ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX, AlarmMessage> message_log;  ///< newest entry first

    /// Receives every log entry and message (in the cycle thread). Set it before the first add().
    IMessageLogger* external_logger = nullptr;
    Severity log_level = Severity::INFO;  ///< level for external_logger

private:
    struct Entry {
        const FunctionBlock* block;
        std::function<void()> call;
    };
    std::vector<Entry> _blocks;
    std::vector<BYTE> _in, _out;
};

/// Base class of the errors of SrciClient.
class SrciError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// A function block ended with Error or was aborted.
class CommandError : public SrciError {
public:
    CommandError(const std::string& block, const std::string& text, WORD error_id);
    const std::string block;  ///< e.g. "MC_MoveAxesAbsoluteFB"
    const WORD error_id;      ///< ErrorID of the block
};

/// A condition was not reached within the timeout.
class WaitTimeoutError : public SrciError {
public:
    using SrciError::SrciError;
};

namespace detail {

#define SRCI_HAS_MEMBER(name)                                                               \
    template <typename FB, typename = void>                                                 \
    struct has_##name : std::false_type {};                                                 \
    template <typename FB>                                                                  \
    struct has_##name<FB, std::void_t<decltype(std::declval<FB&>().name)>> : std::true_type {}; \
    template <typename FB>                                                                  \
    bool get_##name([[maybe_unused]] const FB& block) {                                     \
        if constexpr (has_##name<FB>::value) {                                              \
            return block.name;                                                              \
        } else {                                                                            \
            return false;                                                                   \
        }                                                                                   \
    }
SRCI_HAS_MEMBER(CommandAborted)
SRCI_HAS_MEMBER(Enabled)
SRCI_HAS_MEMBER(Valid)
SRCI_HAS_MEMBER(Active)
SRCI_HAS_MEMBER(Done)
SRCI_HAS_MEMBER(Busy)
#undef SRCI_HAS_MEMBER

}  // namespace detail

/// Runs a RobotProgram from a sequential program: the cycle runs in a background thread (like a PLC task),
/// the program sets inputs and waits for results:
///
///     TcpTransport transport("192.168.0.10", 5000, 256, 256);
///     SrciClient client(transport);
///     client.wait_initialized();
///     client.execute<MC_GroupResetFB>();
///     auto& enable = client.create<MC_EnableRobotFB>();
///     client.enable(enable);
///     MC_MoveAxesAbsoluteFB move;
///     move.ParCmd.JointPosition.J1 = 45.0F;
///     client.execute(move);
///
/// - The thread starts with the first call of a function that waits, after the configuration of the program,
///   and stops with close() or the destructor.
/// - A block that stays in the program after the call (start, enable, add) must live until it is removed.
///   Blocks made with create() belong to the client and live as long as it.
/// - The outputs of a finished block can be read directly. A block that is still in the program is written
///   by the cycle thread: read or change it in call(), or wait with run_until().
class SrciClient {
public:
    explicit SrciClient(Transport& transport, double cycle_time = 0.01);
    ~SrciClient();
    SrciClient(const SrciClient&) = delete;
    SrciClient& operator=(const SrciClient&) = delete;

    /// The program: configuration (before the first wait), axes group, user data, logs.
    RobotProgram& program() { return *_program; }
    Transport& transport() { return _transport; }

    // ---- cycles

    /// Waits for the given number of cycles.
    void run(int cycles = 1);
    /// Pause; the communication keeps running (the same as std::this_thread::sleep_for).
    void idle(double seconds);
    /// Waits until condition() is true; it is checked in the cycle thread after every cycle and must not
    /// call the client. Returns the number of cycles, throws WaitTimeoutError.
    int run_until(const std::function<bool()>& condition, double timeout = 10.0, const std::string& what = "condition");
    /// Executes fn between two cycles, e.g. to set several inputs together or to copy outputs.
    void call(const std::function<void()>& fn);
    /// Number of cycles since the start.
    std::uint64_t cycle();
    /// Error of the last exchange with the robot controller, empty if it was successful.
    std::string communication_error();

    // ---- function blocks

    /// A new function block that belongs to the client.
    template <typename FB>
    FB& create() {
        std::shared_ptr<FB> block;
        const std::lock_guard<std::mutex> lock(_mutex);
        block = std::make_shared<FB>();
        _owned.push_back(block);
        return *block;
    }

    /// Waits until the RobotTask is initialized and commands are enabled.
    void wait_initialized(double timeout = 10.0);

    /// Adds a block to the program (called in every cycle from now on) / removes it.
    template <typename FB>
    void add(FB& block) {
        check_running();
        call([&] { _program->add(block); });
    }
    void remove(FunctionBlock& block);

    /// Execute-type block: rising edge on Execute, waits for Done / Error / CommandAborted, resets Execute and
    /// removes the block. Throws CommandError if the block did not end with Done (not with check = false) and
    /// WaitTimeoutError after the timeout [s]; Execute is reset as well, but the command may still run.
    template <typename FB>
    FB& execute(FB& block, double timeout = 30.0, bool check = true) {
        rising_edge(block);
        return wait_done(block, timeout, check);
    }
    /// The same with a new block, for commands without parameters: execute<MC_GroupResetFB>().
    template <typename FB>
    void execute(double timeout = 30.0, bool check = true) {
        FB block;
        execute(block, timeout, check);
    }
    /// Only the rising edge on Execute, e.g. for a motion that runs while the program goes on.
    template <typename FB>
    void start(FB& block) {
        rising_edge(block);
    }
    /// Waits for a block started with start(), like execute().
    template <typename FB>
    FB& wait_done(FB& block, double timeout = 30.0, bool check = true) {
        Result r;
        try {
            run_until(
                [&] {
                    r = {block.Done, block.Error, detail::get_CommandAborted(block), block.ErrorID};
                    return r.done || r.error || r.aborted;
                },
                timeout, name(block) + " Done");
        } catch (const WaitTimeoutError&) {
            release(block);
            throw WaitTimeoutError(name(block) + " not done in time - Execute reset, the command may still run on the RC");
        }
        release(block);
        if (check && !r.done) throw CommandError(name(block), r.error ? "error" : "aborted", r.error_id);
        return block;
    }

    /// Enable-type block: sets Enable and waits until the block works (Enabled, Valid, Active or Done) or
    /// reports an error. The block stays in the program until disable().
    template <typename FB>
    FB& enable(FB& block, double timeout = 10.0, bool check = true) {
        check_running();
        call([&] {
            block.Enable = true;
            _program->add(block);
        });
        Result r;
        run_until(
            [&] {
                r = {detail::get_Enabled(block) || detail::get_Valid(block) || detail::get_Active(block) ||
                         detail::get_Done(block),
                     block.Error, false, block.ErrorID};
                return r.done || r.error;
            },
            timeout, name(block) + " Enabled");
        if (check && r.error) throw CommandError(name(block), "error", r.error_id);
        return block;
    }
    /// Resets Enable, waits until the block is no longer enabled or busy and removes it.
    template <typename FB>
    FB& disable(FB& block, double timeout = 10.0) {
        call([&] { block.Enable = false; });
        try {
            run_until([&] { return !detail::get_Enabled(block) && !detail::get_Busy(block); }, timeout,
                      name(block) + " disabled");
        } catch (...) {
            remove(block);
            throw;
        }
        remove(block);
        return block;
    }

    /// Stops the cycle thread and closes the transport.
    void close();

private:
    struct Result {
        bool done = false;
        bool error = false;
        bool aborted = false;
        WORD error_id = 0;
    };
    struct Waiter {
        const std::function<bool()>* condition;
        int cycles = 0;
        bool finished = false;
        std::exception_ptr error;
    };

    template <typename FB>
    static std::string name(const FB& block) {
        return block._myType.c_str();
    }
    template <typename FB>
    void rising_edge(FB& block) {
        check_running();
        bool again = false;
        call([&] {
            _program->add(block);
            again = block.Execute;  // a new rising edge needs one cycle with FALSE
            block.Execute = !again;
        });
        if (again) {
            run(1);
            call([&] { block.Execute = true; });
        }
    }
    template <typename FB>
    void release(FB& block) {
        try {
            call([&] { block.Execute = false; });
            run(1);  // the block sees the falling edge
        } catch (...) {
            remove(block);
            throw;
        }
        remove(block);
    }
    void check_running();
    void thread();
    void one_cycle();

    Transport& _transport;
    const double _cycle_time;
    std::unique_ptr<RobotProgram> _program;
    std::vector<std::shared_ptr<void>> _owned;
    std::vector<std::uint8_t> _in, _out;

    std::mutex _mutex;  // held by the cycle thread while the program runs
    std::condition_variable _wake;
    std::vector<Waiter*> _waiters;
    std::uint64_t _cycle = 0;
    std::string _communication_error;
    std::exception_ptr _failure;  // exception that stopped the cycle thread
    bool _stop = false;
    bool _closed = false;
    std::thread _thread;
};

}  // namespace srci
