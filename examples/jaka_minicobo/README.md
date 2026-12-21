# Example: first steps with a JAKA MiniCobo behind a TwinCAT PLC gateway

[`minicobo.cpp`](minicobo.cpp) connects to a real robot over the PLC gateway and has four commands:

- `info`: initialize and read everything that does not move the robot
- `move`: enable the robot and move **one** joint by a few degrees relative to its current
  position, then back
- `tour`: eleven linear and joint moves around the current position
- `blending`: probe which TurnMode / ConfigMode and BlendingModes the robot accepts (tiny moves)

> The same example of the [Python client](https://github.com/ThorstenBrach/SRCI_CLIENT_PY) was used with the
> JAKA MiniCobo. This C++ version was tested on the robot as well (2026-12-21, firmware 3.3.15): `info`, `move` and `tour`
> in T1 external. `blending` has only run with the Python client there. Start with `info`, which does not move the robot.

```
PC (C++, srci)  --TCP 192.168.2.10:5000-->  TwinCAT PLC (FB_SrciTcpIpBridge)  --PROFINET-->  JAKA MiniCobo (SRCI)
                <-- 256 bytes per request --                                 <-- 256 bytes --
```

The PLC only forwards the telegrams (256 bytes in, 256 bytes out, lockstep); the whole SRCI logic
(`MC_RobotTaskFB`, commands) runs in the C++ program. The PLC project is the TwinCAT example of
[SRCI_SERVER_BRIDGE_TCP_IP](https://github.com/ThorstenBrach/SRCI_SERVER_BRIDGE_TCP_IP) (TF6310, `FB_SrciTcpIpBridge`).

The JAKA MiniCobo supports only the profile **Core**, so the example uses only Core functions:
the RobotTask (ReadRobotData, ExchangeConfiguration, ReadMessages), GroupReset, EnableRobot,
ChangeSpeedOverride, ReadRobotSWLimits, ReadActualPosition, MoveAxesAbsolute, MoveLinearAbsolute
(`tour`, `blending`), GroupStop and GroupContinue. The synchronization of user data stays off (it would need
e.g. ReadWorkArea, which is not Core). `info` shows which Core functions the robot reports in
`RCSupportedFunctions`.

## 1. Prerequisites

| What | Check |
|---|---|
| The built example | see [Software delivery](../../README.md#software-delivery); the program is `build/examples/Release/minicobo.exe` (Visual Studio) or `build/examples/minicobo` |
| PLC gateway running | `GVL_Bridge.Bridge.Listening = TRUE`, port 5000 open in the Windows firewall of the PLC |
| PROFINET | the robot is an online PROFINET device of the PLC, `RobotInData`/`RobotOutData` are linked to its SRCI input/output modules (256 bytes each) |
| Robot | SRCI/PROFINET control enabled on the JAKA controller (see the JAKA documentation), no pending error, operating mode that allows external control |
| Network | the PC reaches 192.168.2.10 (`ping 192.168.2.10`) |

## 2. `info` – the robot does not move

```bash
minicobo info                    # 192.168.2.10:5000, 256 bytes
minicobo info --host 192.168.2.10 --port 5000 --length 256
```

Shows: initialization (SRCI version of the RC, time), robot data (manufacturer, serial numbers,
firmware, Core functions supported / missing), configuration (tool/frame/load indices), software
limits, actual position (joints and Cartesian, tool 0 / frame 0), messages of the RC and
round-trip times of the TCP connection.

## 3. `move` – THE ROBOT MOVES

```bash
minicobo move                         # J6 +5 deg, override 10 %, velocity 10 %
minicobo move --joint 1 --delta -3    # J1 -3 deg
```

Sequence: read SW limits and actual position → check the target against the limits →
**confirmation prompt** (skip with `--yes`) → GroupReset → EnableRobot → ChangeSpeedOverride →
MoveAxesAbsolute to the target → MoveAxesAbsolute back → EnableRobot off.

- `--delta` is limited to ±30°, `--override` to 1…100 %, `--velocity` to 0 < x ≤ 100 %.
  `--velocity -1` uses the default dynamics of the RC (if it does not support `VelocityRate`).
- On an error or Ctrl+C during the motion the program sends **GroupStop** and disables the robot. A
  second Ctrl+C ends the program at once; the RC then notices the missing LifeSign.
- Have the emergency stop of the robot within reach. SRCI is not a safety interface; a PC is
  not a real-time system.

### `tour` – THE ROBOT MOVES

```bash
minicobo tour --override 30 --velocity 30
```

Eleven moves around the current position, each with an exact stop: linear 50 mm up, J1 +10 / -10 deg and back, J4 J5 J6
together (+10 / -10 / +30 deg) and back, a linear square of 40 mm (first away from the base), linear down to the start.
The program compares the position after every move with the target; on a deviation or an error it stops the robot like
`move`. The path has to be free for the current pose: only the targets of the joint moves are checked against the limits.
Override and velocity rate multiply: 30 % and 30 % are about 9 % of the maximum speed.

## 4. Options

| Option | Default | Meaning |
|---|---|---|
| `--host`, `--port` | 192.168.2.10, 5000 | PLC gateway |
| `--length` | 256 | telegram length per direction = PROFINET module size |
| command `blending` | – | which TurnMode/ConfigMode and BlendingModes the RC accepts: every mode with a 1 mm linear / 0.5° joint move and back (`16#8E05` = not supported). After every failed probe the robot is switched off, reset (GroupReset) and on again: the JAKA switches its drives off after a rejected command |
| `--joint`, `--delta` | 6, 5.0 | joint and relative move [deg] (`move`) |
| `--override`, `--velocity` | 10, 10 | speed override [%] / velocity rate [%] (`move`) |
| `--lifesign-ms` | 500 | LifeSign timeout (sent with ExchangeConfiguration, also checked by the client). The JAKA sends no LifeSign for about 200 ms while it switches the drives off after a rejected command - with 100 ms the connection was lost |
| `--timeout` | 15 | time for the initialization [s] |
| `--force-core` | – | the functions of the profile Core count as supported, whatever the RC reports in `RCSupportedFunctions`. Firmware 3.3.15 reports none of them although it executes the commands; without the option they end with `16#0005` |
| `--hold-to-run` | – | `move` and `tour` in T1 / T2 external: the program sets `HoldToRun` of EnableRobot while the motion runs. Without the option they refuse these modes |
| `--yes` | – | move without confirmation |
| `--log FILE` | `minicobo_<date>_<time>.log` | log file in the current folder (see 7.) |
| `--no-log` | – | no log file |
| `--trace-all` | – | log file: every telegram (default: the first ones, changes of the state and every 100th) |
| `--debug` | – | show the log on the console as well |

## 5. Results with the JAKA MiniCobo

Measured with the **Python client**, controller 1.7.1 (1.7.1_46), SRCI 1.1:

| Item | Result |
|---|---|
| Functions | the 28 functions of the profile Core, nothing beyond |
| MoveLinearAbsolute | TurnMode only FREE (others `16#8E10`), ConfigMode SAME or FREE (USE_CONFIG `16#8E09`) |
| Blending | only MAX_CORNER_DEVIATION, for linear and joint moves; all other modes `16#8E05` |
| Rejected command | the RC reports a pending error and switches the drives off (EnableRobot goes to ERROR). It sends no LifeSign for about 200 ms meanwhile, so use a LifeSign timeout of 500 ms (default) |
| Pending error | EnableRobot is refused with `16#8C04` until the error is reset: GroupReset first |
| After GroupStop | the next motion runs after GroupReset |
| Firmware | the automatic update to controller 1.7.2 broke the PROFINET communication with JSI 1.6.33 (the inputs stayed 0); 1.7.1 works |

With firmware **3.3.15** use `--force-core`. A waiting motion is reported only as `CommandInterrupted`, not as
`CommandBuffered`. After a restart ReadActualPosition returns 0 for **all joints without an error** until the drives have
been switched on. `move` reads the position again after EnableRobot and does not move if it differs.

Measured with this **C++ example** (2026-12-21, firmware 3.3.15, SRCI 1.5, T1 external, 256 bytes):
`move --joint 6 --delta 1 --force-core --hold-to-run`: initialized after 0.7 s, drives on after 5 s, J6 -52.77 -> -51.77 ->
-52.77 deg, 452 exchanges without a timeout, round trip at most 25 ms. The two messages `16#6F01` (interrupted) are expected:
each motion waits for the rising edge of `HoldToRun`.
`tour --override 30 --velocity 30 --force-core --hold-to-run`: all 11 linear and joint moves reached their targets, 2344
exchanges without a timeout, round trip at most 29 ms.

## 6. Troubleshooting

| Symptom | Cause / check |
|---|---|
| `cannot connect to 192.168.2.10:5000` | PLC not in RUN, gateway `Enable`/`Listening`, firewall, IP |
| not initialized, no exchanges, timeouts | connection accepted, but no answers: gateway `Connected`, `ErrorID`, lengths in `MAIN` |
| not initialized, all input bytes 0 | the PLC answers, but `RobotInData` stays 0: PROFINET device not in data exchange, mapping of `RobotInData`, robot not in SRCI mode |
| TelegramState 163 | telegram length mismatch: `--length` ≠ PROFINET module size of the robot |
| TelegramState 164 | SRCI version of the robot firmware ≠ 1.x |
| initialized, then lost again (LifeSign timeout) | cycle too slow or blocked: `MaxInterval` of the gateway, `--lifesign-ms` higher, PLC task / PROFINET cycle shorter |
| `16#8E03 … Optional parameter value not supported` | the RC does not support an optional parameter (e.g. `VelocityRate`): `--velocity -1` |
| `16#0070` control source is not SRCI | switch the control source of the JAKA to external control; the robot must be in automatic mode for the switch |
| EnableRobot refused, `16#8C04` | an error of the RC is pending (e.g. from the last connection): GroupReset first (`move` and `blending` do that) |
| move refused (`16#8xxx`) | the message text in the "Messages" section names the reason (mode, enable, limits) |

If the RobotTask does not initialize, the program prints a diagnosis with the state of the RobotTask,
the TelegramState and the communication error.

## 7. Log file

Every run writes `minicobo_<date>_<time>.log` into the current folder. Every line has the time in
seconds since the start and its source:

| Source | Content |
|---|---|
| `plc` | system log of all function blocks at level DEBUG: state changes of the RobotTask, commands sent, responses, errors (the same texts as `SystemLog` in the PLC) |
| `telegram` | the raw telegrams as hex (`#n PLC->RC …`, `#n RC->PLC …`); `--trace-all` logs every telegram |
| `transport` | communication errors |

Header bytes for reading the telegram trace: PLC→RC byte 0 SRCI version (16#25 from this
library), byte 1 LifeSign, bytes 2..5 lengths, byte 6 AxesGroupID (high nibble) / Control (low
nibble: 1 INITIALIZE, 3 RESET); RC→PLC byte 1 LifeSign (high nibble), byte 3 TelegramState
(254 READY_FOR_INITIALIZATION, 255 INITIALIZED, 161..173 errors).

## 8. Visual Studio: run and debug

1. *File → Open → Folder* on the repository folder. Visual Studio finds `CMakeLists.txt` and configures it.
2. Choose `minicobo.exe` as startup item, then *Debug → Debug and Launch Settings* and add the
   arguments: `"args": [ "info" ]`, or `"args": [ "move", "--joint", "6", "--delta", "5" ]` (the robot moves).
3. Set a breakpoint and start with F5. You can also step into the library (`src/fb`, e.g.
   `MC_RobotTaskFB.cpp`).

Visual Studio Code works the same way with the extensions *C/C++* and *CMake Tools*.

**Breakpoints with the real robot:** a breakpoint stops all threads, including the cycle thread
of `SrciClient`. No telegram is sent while the program stands - after the LifeSign timeout
(500 ms) the robot controller leaves the initialized state, and the TCP connection runs into its
response timeout. After continuing, the RobotTask has to initialize again (restart the program).
So: with the real robot use the log file.
