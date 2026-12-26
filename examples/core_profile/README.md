# Example: the SRCI profile "Core" in C++

[`core_profile_demo.cpp`](core_profile_demo.cpp) executes **every function of the profile "Core"**
(SRCI profile V1.5.9, table 5-2) one after the other and prints what the robot controller answers.
This document explains the library concepts the demo uses and walks through each function
with the relevant code excerpt.

- [1. Building](#1-building)
- [2. How the library works](#2-how-the-library-works)
- [3. Running the demo](#3-running-the-demo)
- [4. The Core functions step by step](#4-the-core-functions-step-by-step)
- [5. Patterns for your own program](#5-patterns-for-your-own-program)
- [6. Troubleshooting](#6-troubleshooting)

## 1. Building

The library needs a C++17 compiler and CMake ≥ 3.16 and has no dependencies. The examples are built
together with the library:

```bash
git clone https://github.com/ThorstenBrach/SRCI_CLIENT_CPP.git
cd SRCI_CLIENT_CPP
cmake -S . -B build
cmake --build build --config Release --parallel
```

The programs are in `build/examples/Release` (Visual Studio) or `build/examples`. In your own CMake
project link `srci::client` (see the main README):

```cpp
#include "srci/api.hpp"  // RobotProgram, SrciClient, transports
#include "srci/fb.hpp"   // all function blocks

std::printf("%s\n", srci::CLIENT_VERSION);  // 1.5.8.1
```

## 2. How the library works

### PLC function blocks in C++

The library is a 1:1 port of the SRCI PLC library for Codesys/TwinCAT. Every function block
(`MC_…FB`) has the same name, the same inputs and outputs and behaves the same way as in the PLC:

| Kind | Start | Result | Examples |
|---|---|---|---|
| **Execute** blocks | rising edge of `Execute` | `Done` / `Error` + `ErrorID` / `CommandAborted`, values in `OutCmd` | `MC_GroupResetFB`, `MC_MoveAxesAbsoluteFB`, `MC_ReadToolDataFB` |
| **Enable** blocks | `Enable = true` | `Enabled` (or `Valid`), runs until `Enable = false` | `MC_EnableRobotFB`, `MC_GroupJogFB`, `MC_ReadActualPositionCyclicFB` |

Command parameters are in `ParCmd`, results in `OutCmd` – exactly the structures of the PLC
library and of the specification:

```cpp
srci::MC_MoveAxesAbsoluteFB move;
move.ParCmd.JointPosition.J1 = 45.0F;  // degrees
move.ParCmd.VelocityRate = 50.0F;      // % of the reference velocity (-1.0 = default)
```

Data types and enums have the names of the PLC library (`srci::Tool`, `srci::BlendingMode::EXACT_STOP`,
`srci::REAL`). A `STRING` has the method `c_str()`.

### Cycles and telegrams

SRCI is cyclic: in every cycle (e.g. 10 ms) the client sends one telegram to the robot controller
(RC) and receives one. `MC_RobotTaskFB` builds and parses the telegrams; the command blocks
register their commands with it. In a PLC all of them are called once per cycle – in C++ the
same happens in a **`RobotProgram`**:

```
cycle n:  command blocks (in the order they were added)  ->  MC_RobotTaskFB  ->  telegram to the RC
                                                                        <-  telegram of the RC
```

`RobotProgram` holds the RobotTask, its configuration (`ParCfg`, the input of `MC_RobotTaskFB`), the
user data arrays (tools, frames, loads, work areas, SW limits, dynamics, logs) and the list of command
blocks. The object is large, do not put it on the stack.

### Transport

How the telegram reaches the robot is the job of a *transport*:

| Transport | Use |
|---|---|
| `TcpTransport(host, port, send_size, recv_size)` | real robot: a PLC acts as gateway between TCP and PROFINET (see the main README) |
| `LoopbackTransport(handler, send_size, recv_size)` | your own simulation / unit tests |

The telegram lengths (`send_size`, `recv_size`) must match the configuration of the robot /
gateway (here 256 bytes each). More in [docs/TRANSPORT.md](../../docs/TRANSPORT.md).

### `SrciClient`: sequential programs

A robot program on a PC is usually written sequentially ("reset, enable, move, wait"). But the
RobotTask needs a cycle at least every *LifeSignTimeOut* (default 50 ms), also while the program waits.
**`SrciClient`** therefore runs the `RobotProgram` like a PLC task: cyclically in a background thread,
which starts with the first waiting call (after the configuration) and stops with `close()` or the
destructor. The program only sets inputs and waits for outputs – a plain
`std::this_thread::sleep_for` does not interrupt the communication:

| Method | Does |
|---|---|
| `wait_initialized()` | waits until the RobotTask is initialized (commands enabled) |
| `execute(block)` | Execute block: rising edge, waits for `Done`, resets `Execute` and removes the block; throws `CommandError` on `Error`/abort, `WaitTimeoutError` after the timeout (`Execute` is reset as well – the command may still run on the RC) |
| `execute<MC_GroupResetFB>()` | the same for a block without parameters |
| `start(block)` / `wait_done(block)` | the same in two steps (e.g. to start several motions) |
| `enable(block)` / `disable(block)` | Enable block: sets `Enable`, waits for `Enabled`/`Valid`/`Active` (or back); `disable` removes the block |
| `add(block)`, `remove(block)` | call a block in every cycle / remove it |
| `create<FB>()` | a new block that belongs to the client |
| `call(fn)` | executes `fn` between two cycles, e.g. to set several inputs together |
| `run(n)`, `idle(seconds)`, `run_until(condition)` | wait for n cycles / a time / a condition |

Because the cycle runs in its own thread, two rules apply:

1. **Life time:** a block that is still in the program after the call (`start`, `enable`, `add`) must
   live until it is removed. Blocks made with `client.create<FB>()` live as long as the client. A local
   variable is fine for `execute`, which removes the block before it returns.
2. **Access:** a block that is still in the program is written by the cycle thread. Read and change it in
   `client.call([&] { … })`, or in the condition of `run_until`, which is checked in the cycle thread.
   After `execute`, `wait_done` and `disable` the outputs can be read directly.

## 3. Running the demo

**THE ROBOT MOVES – check the positions in the code first!**

```bash
# Windows (Visual Studio)
build\examples\Release\core_profile_demo.exe --gateway 192.168.0.10:5000

# Linux
build/examples/core_profile_demo --gateway 192.168.0.10:5000
```

Options: `--length 256` (telegram length per direction), `--debug` (print the whole log).

Output with a simulated robot controller (shortened):

```
=== RobotTask - initialization ============================================
  Initialized                  TRUE
  SRCI version RC              1.5
=== RobotTask - robot data, configuration, messages =======================
  InterpreterCycleTime [ms]    10
  HighestToolIndex             19
...
=== GroupInterrupt, GroupJog, ReturnToPrimary, GroupContinue ==============
  interrupted                  primary sequence paused
  MotionActive while jogging   TRUE
  ReturnToPrimary.Progress [%] 100.00
  interrupted move             finished after GroupContinue
...
all Core functions executed
```

## 4. The Core functions step by step

The 33 functions of table 5-2 and where the demo uses them:

| # | Function | Block | Demo function |
|---:|---|---|---|
| 1 | RobotTask | `MC_RobotTaskFB` (in `RobotProgram`) | `configure`, `demo_robot_task` |
| 2 | ReadRobotData | inside the RobotTask (`axes_group.State.RobotData`) | `demo_robot_data_configuration_messages` |
| 3 | EnableRobot | `MC_EnableRobotFB` | `demo_group_reset_and_enable` |
| 4 | GroupReset | `MC_GroupResetFB` | `demo_group_reset_and_enable` |
| 5 | ReadActualPosition | `MC_ReadActualPositionFB` | `demo_read_actual_position` |
| 6 | ReadActualPositionCyclic | `MC_ReadActualPositionCyclicFB` | `demo_read_actual_position_cyclic` |
| 7 | ExchangeConfiguration | inside the RobotTask (`axes_group.State.ConfigurationData`) | `demo_robot_data_configuration_messages` |
| 8 | SetSequence | `MC_SetSequenceFB` | `demo_set_sequence` |
| 9 | ChangeSpeedOverride | `MC_ChangeSpeedOverrideFB` | `demo_change_speed_override` |
| 10 | ReadMessages | inside the RobotTask (output `MessageLog`) | `demo_robot_data_configuration_messages` |
| 11–12 | CreateServerLog, ReadServerLog | – (not in the PLC library yet) | `demo_logs` |
| 13–14 | CreateClientLog, ReadClientLog | system log of the library | `demo_logs` |
| 15–16 | Read/WriteRobotReferenceDynamics | `MC_Read…`/`MC_WriteRobotReferenceDynamicsFB` | `demo_limits_and_dynamics` |
| 17–18 | Write/ReadRobotDefaultDynamics | `MC_Write…`/`MC_ReadRobotDefaultDynamicsFB` | `demo_limits_and_dynamics` |
| 19–24 | Write/Read Frame, Tool, LoadData | `MC_Write…`/`MC_Read{Frame,Tool,Load}DataFB` | `demo_tool_frame_load` |
| 25 | ReadRobotSWLimits | `MC_ReadRobotSWLimitsFB` | `demo_limits_and_dynamics` |
| 26 | GroupJog | `MC_GroupJogFB` | `demo_interrupt_jog_return_continue` |
| 27 | MoveLinearAbsolute | `MC_MoveLinearAbsoluteFB` | `demo_moves` |
| 28 | MoveDirectAbsolute | `MC_MoveDirectAbsoluteFB` | `demo_moves` |
| 29 | MoveAxesAbsolute | `MC_MoveAxesAbsoluteFB` | `demo_moves` |
| 30 | GroupStop | `MC_GroupStopFB` | `demo_group_stop` |
| 31 | GroupInterrupt | `MC_GroupInterruptFB` | `demo_interrupt_jog_return_continue` |
| 32 | GroupContinue | `MC_GroupContinueFB` | `demo_interrupt_jog_return_continue` |
| 33 | ReturnToPrimary | `MC_ReturnToPrimaryFB` | `demo_interrupt_jog_return_continue` |

The excerpts below assume `using namespace srci;` and a `SrciClient client`.

### 4.1 RobotTask – connect and initialize

The client creates the `RobotProgram` (with `MC_RobotTaskFB`) for the transport. Everything that
the RobotTask negotiates with the RC during the initialization is configured before the first
cycle – here the cyclic position data needed by `ReadActualPositionCyclic`:

```cpp
SrciClient client(transport);
auto& cfg = client.program().ParCfg;                 // input ParCfg of MC_RobotTaskFB
cfg.Rob.OptionalCyclic.UseJointPosition = true;      // cyclic joint position RC -> PLC
cfg.Rob.OptionalCyclic.UseCartesianPosition = true;  // cyclic Cartesian position RC -> PLC
cfg.Rob.Parameter.MessageLevel = MessageLevel::WARNING;
cfg.Com.LifeSignTimeOut = 500;                       // [ms] a PC is no real-time system

client.wait_initialized(10.0);
```

The RobotTask runs the start-up handshake (telegram state `READY_FOR_INITIALIZATION` →
`INITIALIZE` → `INITIALIZED`), reads the robot data, exchanges the configuration and starts
`ReadMessages` internally. After that `client.program().commands_enabled()` is true and commands can be
sent. The RobotTask also supervises the life sign and reports lost communication
(`robot_task.Error`, `robot_task.ErrorID`).

Optional: synchronisation of tools, frames, loads … between PLC and RC
(`cfg.Plc.Parameter.SynchronizationModes`) – then the user data arrays of the program
(`client.program().tools`, `.frames`, …) are kept equal to the RC and `robot_task.Synchronized`
becomes TRUE.

### 4.2 Robot data, configuration and messages – inside the RobotTask

`ReadRobotData`, `ExchangeConfiguration` and `ReadMessages` are executed by the RobotTask itself:
the first two during the initialization, `ReadMessages` permanently. They are **not** called by
the user program; their results are available in the axes group and in the outputs of the
RobotTask:

```cpp
client.call([&] {  // between two cycles
    const auto& state = client.program().axes_group.State;
    const auto& robot = state.RobotData;  // ReadRobotData
    std::printf("%s %s\n", robot.RCManufacturer.c_str(), robot.RCFirmwareVersion.c_str());
    const bool linear = robot.RCSupportedFunctions.MoveLinearAbsolute;

    const auto& config = state.ConfigurationData;  // ExchangeConfiguration
    const int tools = config.HighestToolIndex;

    for (const auto& m : client.program().message_log.data) {  // RobotTask output MessageLog (RC + commands)
        if (m.MessageCode != 0) std::printf("%s\n", m.MessageText.c_str());
    }
});
```

What the RobotTask sends is configured before the first cycle, e.g. the message level of the RC
messages: `cfg.Rob.Parameter.MessageLevel = MessageLevel::WARNING`.

### 4.3 GroupReset and EnableRobot

`GroupReset` acknowledges errors of the axes group; `EnableRobot` switches the drives on and keeps
them on while `Enable` is TRUE:

```cpp
client.execute<MC_GroupResetFB>();
auto& enable = client.create<MC_EnableRobotFB>();
client.enable(enable);   // the robot has power
// ...
client.disable(enable);  // at the end: drives off
```

### 4.4 ChangeSpeedOverride

```cpp
MC_ChangeSpeedOverrideFB ov;
ov.ParCmd.Override = 50;  // % of the programmed velocity, applies to all motions
client.execute(ov);
```

### 4.5 ReadActualPosition and ReadActualPositionCyclic

`ReadActualPosition` is a command (one answer per `Execute`); `ReadActualPositionCyclic` reads
the positions the RC sends in **every** telegram (configured in 4.1) – no command, no delay:

```cpp
MC_ReadActualPositionFB rp;
client.execute(rp);
std::printf("%.2f %.2f\n", rp.OutCmd.ActualJointPosition.J1, rp.OutCmd.ActualCartesianPosition.X);

auto& cyclic = client.create<MC_ReadActualPositionCyclicFB>();
cyclic.ParCmd.ReadJointPosition = true;
cyclic.ParCmd.ReadCartesianPosition = true;  // in the coordinate system ParCmd.ToolNo / FrameNo
client.enable(cyclic);
// from now on cyclic.OutCmd follows the robot in every cycle
RobotJointPosition now;
client.call([&] { now = cyclic.OutCmd.JointPosition; });
```

`OutCmd.CoordinateSystem` is the tool/frame of the returned position,
`OutCmd.CurrentCoordinateSystem` the tool/frame the robot currently uses.

### 4.6 Tool, frame and load data

Tool, frame and load 0 are fixed on the RC (flange, world, no load); the user data start at
index 1. A tool refers to its load (`LoadNo` ≥ 1):

```cpp
MC_WriteToolDataFB wt;
wt.ParCmd.ToolNo = 1;
wt.ParCmd.ToolData.Z = 150.0F;  // TCP 150 mm in front of the flange
wt.ParCmd.ToolData.LoadNo = 1;
client.execute(wt);

MC_ReadToolDataFB rt;
rt.ParCmd.ToolNo = 1;
client.execute(rt);
std::printf("%.1f\n", rt.OutCmd.ToolData.Z);
```

Frames (`MC_WriteFrameDataFB`/`MC_ReadFrameDataFB`, `FrameNo`, `FrameData.X…Rz`) and loads
(`MC_WriteLoadDataFB`/`MC_ReadLoadDataFB`, `LoadNo`, `LoadData.Mass`, center of mass `X…Z`,
inertia `Ix…Iz`) work the same way.

### 4.7 SW limits and dynamics

```cpp
MC_ReadRobotSWLimitsFB sw;
client.execute(sw);
std::printf("%.1f .. %.1f\n", sw.OutCmd.LimitValues.J1LowerLimit, sw.OutCmd.LimitValues.J1UpperLimit);

MC_ReadRobotDefaultDynamicsFB rd;
client.execute(rd);
MC_WriteRobotDefaultDynamicsFB wd;
wd.ParCmd.DynamicValues = rd.OutCmd.DynamicValues;  // keep all other values
wd.ParCmd.DynamicValues.VelocityRate = 50.0F;
client.execute(wd);
```

The *default dynamics* are used by every motion whose rates are −1.0 (the default of all
`VelocityRate`, `AccelerationRate`, `DecelerationRate`, `JerkRate` inputs); the *reference
dynamics* (`MC_Read/WriteRobotReferenceDynamicsFB`) are the 100 % values the rates refer to.

### 4.8 Motions

All motions are Execute blocks. By default (`AbortingMode::BUFFER`) a new motion waits for the
running one; `ABORT` replaces it.

```cpp
MC_MoveAxesAbsoluteFB move;  // PTP in joint coordinates
move.ParCmd.JointPosition.J1 = 45.0F;
client.execute(move);  // returns when the robot is there

MC_MoveDirectAbsoluteFB md;  // PTP to a Cartesian position
md.ParCmd.Position.X = 30.0F;
md.ParCmd.Position.Y = 10.0F;
md.ParCmd.Position.Z = 20.0F;
md.ParCmd.ToolNo = 1;
client.execute(md);

auto& first = client.create<MC_MoveLinearAbsoluteFB>();  // linear motions
auto& second = client.create<MC_MoveLinearAbsoluteFB>();
// ... positions, ToolNo, VelocityRate
client.start(first);
client.start(second);  // buffered: second.CommandBuffered == TRUE
client.wait_done(first);
client.wait_done(second);
```

### 4.9 Interrupt, jog, return, continue

`GroupInterrupt` pauses the *primary sequence* (the programmed motions). While it is paused the
*secondary sequence* may move the robot, e.g. jogging. `ReturnToPrimary` moves back to the
position where the primary sequence was left, `GroupContinue` resumes it:

```cpp
client.start(mv);  // a running MC_MoveAxesAbsoluteFB made with create()
client.idle(0.3);
client.execute<MC_GroupInterruptFB>();

auto& jog = client.create<MC_GroupJogFB>();
jog.ParCmd.Mode = JogMode::JOG_AXES;
jog.ParCmd.Override = 50;
client.enable(jog);
client.call([&] { jog.ParCmd.Control.Y_J2_Pos = true; });  // like holding the "J2 +" key
client.idle(0.3);
client.call([&] { jog.ParCmd.Control.Y_J2_Pos = false; });
client.disable(jog);

auto& rtp = client.create<MC_ReturnToPrimaryFB>();
rtp.ParCmd.ToolNo = TOOL;  // tool of the interrupted motion
rtp.ParCmd.TrajectoryMode = TrajectoryMode::LINEAR_MOVEMENT;
rtp.Enable = true;
client.add(rtp);
client.run_until([&] { return rtp.Done || rtp.Error; }, 30.0);
client.disable(rtp);

client.execute<MC_GroupContinueFB>();
client.wait_done(mv);  // the interrupted motion finishes
```

### 4.10 GroupStop

Stops the robot and aborts all motions (`CommandAborted` of the running and the buffered blocks):

```cpp
client.start(mv);
client.idle(0.3);
client.execute<MC_GroupStopFB>();
client.run_until([&] { return mv.CommandAborted || mv.Done || mv.Error; });  // Done: it was finished already
client.wait_done(mv, 10.0, false);  // resets Execute and removes the aborted block
```

### 4.11 SetSequence

Switches the active sequence (primary / secondary) explicitly:

```cpp
MC_SetSequenceFB seq;
seq.ParCmd.TargetSequence = SequenceFlag::SECONDARY_SEQUENCE;
client.execute(seq);
seq.ParCmd.TargetSequence = SequenceFlag::PRIMARY_SEQUENCE;
client.execute(seq);
```

Motions are assigned to a sequence with their input `SequenceFlag`.

### 4.12 Logs

- **Client log** (CreateClientLog/ReadClientLog): every block writes its log entries into the
  system log of the axes group – `client.program().system_log` (ring buffer, newest first) and,
  if set, an external logger. The demo prints the entries with an own `IMessageLogger` (`--debug`):

  ```cpp
  class ConsoleLogger : public IMessageLogger {
  public:
      void AddMessageLog(const AlarmMessage& message) override { std::printf("%s\n", message.MessageText.c_str()); }
      void AddSystemLog(const STRING<255>& line) override { std::printf("%s\n", line.c_str()); }
  };

  client.program().external_logger = &logger;  // before the first call; it must outlive the client
  client.program().log_level = Severity::DEBUG;
  ```

  The logger is called in the cycle thread, so it must return quickly.
- **Server log** (CreateServerLog/ReadServerLog): not implemented in the PLC library yet
  (`MC_CreateServerLog_ToDo`, `MC_ReadServerLog` are empty).
- **Messages** of the RC and of the commands: RobotTask output `MessageLog`
  (`client.program().message_log`).

## 5. Patterns for your own program

**Sequential program:** the quick start in the [main README](../../README.md#quick-start) or
[quickstart.cpp](../quickstart/quickstart.cpp).

**Own state machine** in the cycle, like in a PLC: add the blocks once and set their inputs in the
cycle thread.

```cpp
auto& move = client.create<MC_MoveAxesAbsoluteFB>();
client.add(move);  // called in every cycle from now on
client.call([&] { move.Execute = true; });
```

**Own cycle loop** without `SrciClient` and transport, e.g. in the cyclic task of a real-time system:
`step` executes one cycle, and the bytes can be exchanged with any fieldbus stack.

```cpp
auto program = std::make_unique<RobotProgram>(256, 256);
MC_MoveAxesAbsoluteFB move;
program->add(move);
std::vector<std::uint8_t> in(256), out(256);
while (running) {  // every 10 ms
    read_inputs(in.data());
    move.Execute = program->commands_enabled();
    program->step(in.data(), out.data());
    write_outputs(out.data());
}
```

**Library parameters** (array sizes, like the library parameters in Codesys) are CMake variables:
`cmake -S . -B build -DSRCI_TOOL_MAX=20 -DSRCI_FRAME_MAX=20 -DSRCI_LOAD_MAX=20`.

## 6. Troubleshooting

| Symptom | Cause |
|---|---|
| `WaitTimeoutError` in `wait_initialized` | no answer of the RC: gateway address/port, telegram lengths of both sides, robot in the right mode. The text names the last communication error |
| `CommandError … ErrorID 16#80A2` (and `robot_task.Error`) | RobotTask lost the initialization, e.g. life sign timeout: an overloaded computer, a breakpoint, or a slow external logger. Use a larger `LifeSignTimeOut` |
| `CommandError … ErrorID 16#8xxx` | error of the RC, see spec table 7-1 (e.g. `16#8D17` invalid load number, `16#8E03` invalid dynamics) |
| motion does not start | robot not enabled, primary sequence interrupted (→ `GroupContinue`), override 0 |
| `ReturnToPrimary` fails with `16#8C22…8C27` | tool/frame/load differ from the interrupted motion – use the same `ToolNo`/`FrameNo` |
| crash after a function returned | a local block was still in the program (`start`, `enable`, `add`) – use `client.create<FB>()` |
| compiler errors around `ERROR` or `DELETE` on Windows | macros of `windows.h`: include the headers of the library first |

The messages in the RobotTask output `MessageLog` and the system log (`--debug`) usually tell the reason.
