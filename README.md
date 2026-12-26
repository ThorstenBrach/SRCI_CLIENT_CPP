[![build](https://github.com/ThorstenBrach/SRCI_CLIENT_CPP/actions/workflows/build.yml/badge.svg)](https://github.com/ThorstenBrach/SRCI_CLIENT_CPP/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/ThorstenBrach/SRCI_CLIENT_CPP?include_prereleases&label=release)](https://github.com/ThorstenBrach/SRCI_CLIENT_CPP/releases)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
![SRCI V1.5.9](https://img.shields.io/badge/SRCI_specification-V1.5.9-informational)
![Platforms](https://img.shields.io/badge/platforms-Windows_%7C_Linux-lightgrey)
[![Documentation: Wiki](https://img.shields.io/badge/documentation-wiki-2ea44f?logo=github)](https://github.com/ThorstenBrach/SRCI/wiki)

# Standard Robot Command Interface (SRCI) – C++ client

<img src="https://raw.githubusercontent.com/wiki/ThorstenBrach/SRCI/images/SRCI_Logo.png" align="left" width="170" alt="SRCI">

**This is an open C++ client implementation of the SRCI interface, based on SRCI specification V1.5.9 (Dec 2024).**

The Standard Robot Command Interface (SRCI) is an open, manufacturer-independent standard, designed to enable seamless integration and control of robots in PLC-based automation environments. It provides a consistent communication framework that simplifies the programming and operation of industrial and collaborative robots — regardless of the specific PLC or robot brand involved.

This library brings the SRCI client to C++. Function blocks, parameters, outputs and error IDs are the same as in the open SRCI PLC library for Codesys and TwinCAT ([SRCI_CLIENT_PLC](https://github.com/ThorstenBrach/SRCI_CLIENT_PLC)) and in the [Python client](https://github.com/ThorstenBrach/SRCI_CLIENT_PY), so programs and know-how can be transferred between PLC, Python and C++.

<br clear="all">

More information about SRCI :

👉 General Info : https://www.profibus.com/technologies/robotics-srci

👉 Documentation (Wiki) : https://github.com/ThorstenBrach/SRCI/wiki

# Status

All function blocks and functions of the PLC library 1.5.8.0 are available. They are compared automatically with the Python client: for the recorded tests of the Python client, the outputs, logs and telegrams of the C++ client must be identical. The examples run against a simulated robot controller.

The C++ client was **tested with a real robot** for the first time on 2026-12-21: a JAKA MiniCobo (firmware 3.3.15) over the TwinCAT TCP/IP bridge, reading data and slow linear and joint moves ([results](examples/jaka_minicobo/README.md#5-results-with-the-jaka-minicobo)). More tests with robots and further optimizations are required before practical use.

# Documentation

The user manual is the **[SRCI Wiki](https://github.com/ThorstenBrach/SRCI/wiki)**. It applies to the PLC library and to the clients generated from it, the function blocks, parameters and data types have the same names in C++:

* [Architecture](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-Architecture), [RobotTask](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-RobotTask) and [behavior of the function blocks](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-FunctionBlockBehavior)
* [Profiles](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-Profiles), [operation modes](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-OperationModes), [positions and frames](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-PositionsAndFrames), [motion parameters](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-MotionParameters)
* [Diagnostics](https://github.com/ThorstenBrach/SRCI/wiki/Concepts-Diagnostics) and the [TCP/IP bridge](https://github.com/ThorstenBrach/SRCI/wiki/Bridge-TcpIp)

How to use the C++ API is described below and in the READMEs of the [examples](examples).

# Software delivery

The library is delivered as source code and as ready-made packages. Building it needs a C++17 compiler and CMake ≥ 3.16; there are no dependencies. It is developed with Visual Studio 2022; the workflow of this repository builds it with MSVC, GCC and Clang.

**In your CMake project** (`FetchContent`, or the repository as submodule and `add_subdirectory`):

```cmake
include(FetchContent)
FetchContent_Declare(srci_client
    GIT_REPOSITORY https://github.com/ThorstenBrach/SRCI_CLIENT_CPP.git
    GIT_TAG v1.5.8.1)
FetchContent_MakeAvailable(srci_client)

target_link_libraries(my_program PRIVATE srci::client)
```

**Build it with the examples:**

```bash
git clone https://github.com/ThorstenBrach/SRCI_CLIENT_CPP.git
cd SRCI_CLIENT_CPP
cmake -S . -B build
cmake --build build --config Release --parallel
```

`cmake --install build --prefix <folder>` installs the library for `find_package(srci_client)`.

**Ready-made packages** are attached to every [release](https://github.com/ThorstenBrach/SRCI_CLIENT_CPP/releases). They contain the headers, a static and a shared library and the CMake configuration:

| Package | Compiler | Content |
|---|---|---|
| `srci_client-<version>-win-x64.zip` | Visual Studio 2022 or newer, runtime `/MD` or `/MDd` | `.lib` and `.dll`, Release and Debug (file names with `d`) |
| `srci_client-<version>-linux-x64.tar.gz` | GCC, Ubuntu 22.04 or newer | `.a` and `.so`, Release |

```cmake
find_package(srci_client REQUIRED)  # cmake -DCMAKE_PREFIX_PATH=<unpacked package>
target_link_libraries(my_program PRIVATE srci::client)  # or srci::client_shared for the DLL / .so
```

With the shared library the `.dll` (folder `bin`) must be next to your program. The packages are built with the default library parameters and must not be used with other values, because these change the memory layout. For other parameters, compilers (e.g. MinGW) or platforms build the library from source as shown above.

**With [vcpkg](https://vcpkg.io):** this repository is also a vcpkg registry with the port `srci-client`. Put these two files next to your `CMakeLists.txt`. Each `baseline` is a full commit hash: for `microsoft/vcpkg` any recent commit, for this repository the newest one of `main` (`git ls-remote https://github.com/ThorstenBrach/SRCI_CLIENT_CPP main`).

`vcpkg-configuration.json`:

```json
{
  "default-registry": {
    "kind": "git",
    "repository": "https://github.com/microsoft/vcpkg",
    "baseline": "<commit of microsoft/vcpkg>"
  },
  "registries": [
    {
      "kind": "git",
      "repository": "https://github.com/ThorstenBrach/SRCI_CLIENT_CPP",
      "reference": "main",
      "baseline": "<commit of this repository>",
      "packages": [ "srci-client" ]
    }
  ]
}
```

`vcpkg.json` (without `features` only the static library is built):

```json
{
  "dependencies": [ { "name": "srci-client", "features": [ "shared" ] } ]
}
```

Configure with `-DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake` and link `srci::client` or, for the DLL / `.so`, `srci::client_shared` as above. vcpkg copies the DLL next to your program.

# Quick start

```cpp
#include <cstdio>

#include "srci/api.hpp"
#include "srci/fb.hpp"

using namespace srci;

int main() {
    TcpTransport transport("192.168.0.10", 5000, 256, 256);
    SrciClient client(transport);
    client.wait_initialized();  // handshake with the robot controller
    client.execute<MC_GroupResetFB>();
    auto& enable = client.create<MC_EnableRobotFB>();
    client.enable(enable);

    // execute: rising edge on Execute and wait for Done - returns when the robot is there
    MC_MoveAxesAbsoluteFB move;
    move.ParCmd.JointPosition.J1 = 30.0F;
    client.execute(move);

    // the same in two steps: start only sets Execute, the program goes on while the robot moves
    auto& back = client.create<MC_MoveAxesAbsoluteFB>();  // J1 = 0
    client.start(back);
    MC_ReadActualPositionFB position;
    client.execute(position);
    std::printf("J1 = %.1f\n", position.OutCmd.ActualJointPosition.J1);
    client.wait_done(back);  // resets Execute, throws CommandError on Error / CommandAborted

    client.disable(enable);
}
```

| Call | Block type | What it does |
|---|---|---|
| `execute(fb)`, `execute<FB>()` | Execute | rising edge on `Execute`, waits for `Done` (or `Error` / `CommandAborted`: `CommandError`), resets `Execute` |
| `start(fb)` + `wait_done(fb)` | Execute | the same in two steps, e.g. to send the next move in advance (blending) or to do something else while the robot moves |
| `enable(fb)` / `disable(fb)` | Enable | sets `Enable` and waits until the block works (`Enabled`, `Valid`, `Active`) / resets it |
| `add(fb)`, `remove(fb)` | any | call a block in every cycle and set its inputs yourself, like in a PLC program |
| `call(fn)`, `run_until(condition)` | any | access to blocks between two cycles / wait for a condition checked in every cycle |

All waiting calls have a timeout (`WaitTimeoutError`); `check = false` returns instead of throwing `CommandError`.

**Two rules, because the cycle runs in its own thread:**

* A block that is still in the program after the call (`start`, `enable`, `add`) must live until it is removed. Blocks made with `client.create<FB>()` belong to the client and are always safe.
* Read and change a block that is still in the program with `client.call([&] { … })`. After `execute`, `wait_done` and `disable` the outputs can be read directly.

**Headers:**

* `srci/fb.hpp` – all function blocks (`MC_…FB`, same inputs and outputs as in the PLC library); every block also has its own header
* `srci/structs.hpp`, `srci/enums.hpp` – all data types and enums
* `srci/api.hpp` – `RobotProgram`: RobotTask + user data + function blocks (one "PLC program"), `SrciClient`: runs it cyclically in a background thread
* `srci/transport.hpp` – transports

Library parameters (like the library parameters of a Codesys project) are CMake variables, because they change the size of the data types:

```bash
cmake -S . -B build -DSRCI_TOOL_MAX=16 -DSRCI_FRAME_MAX=16 -DSRCI_LOAD_MAX=16
```

On Windows include the headers of the library before `windows.h` (or define `NOGDI` and `#undef DELETE`): `windows.h` defines macros such as `ERROR`, which are also names in the enums of the library.

**Examples:**

* [examples/quickstart/quickstart.cpp](examples/quickstart/quickstart.cpp) – the compact template for users: initialize, switch on the robot, joint moves, a linear rectangle with blended corners, switch off.
* [examples/use_package](examples/use_package) – an independent project that uses the ready-made package with the DLL / `.so`, as a start for your own program ([README](examples/use_package/README.md)).
* [examples/core_profile](examples/core_profile) – executes every function of the profile "Core" and explains the library step by step ([README](examples/core_profile/README.md)).
* [examples/jaka_minicobo](examples/jaka_minicobo) – first steps with a real robot behind the TwinCAT PLC gateway: read everything without motion (`info`), move one joint a few degrees and back (`move`), linear and joint moves around the current position (`tour`), probe the supported TurnMode / ConfigMode / BlendingModes (`blending`).

# How it talks to the robot

SRCI is transported over PROFINET. A PLC acts as gateway: it exchanges the PROFINET process data with the robot controller and forwards the raw SRCI telegram to the C++ program over TCP/IP.

```
C++ (srci)  --TCP, raw telegram-->  PLC gateway  --PROFINET-->  Robot controller
            <--one reply per request--
```

The PLC side is ready-made in [SRCI_SERVER_BRIDGE_TCP_IP](https://github.com/ThorstenBrach/SRCI_SERVER_BRIDGE_TCP_IP): `FB_SrciTcpIpBridge` with an example project for **TwinCAT 3** and for **CODESYS V3.5**.

* The C++ program is the cycle master: it sends one telegram per cycle, the PLC answers each received telegram with exactly one telegram (lockstep).
* No extra framing: the telegram lengths are fixed by configuration on both sides.
* The transport is exchangeable (derive from `srci::Transport`); the library core can also be used without any transport (`program.step(in, out)`), e.g. with a PROFINET stack in the same program.

Details: [docs/TRANSPORT.md](docs/TRANSPORT.md). An OPC UA transport is only available in the [Python client](https://github.com/ThorstenBrach/SRCI_CLIENT_PY).

# Contributing

Most of the code is generated from the PLC library, so that both stay identical. Bug reports and pull requests are welcome, see [CONTRIBUTING.md](CONTRIBUTING.md). Changes are listed in [CHANGELOG.md](CHANGELOG.md), help is described in [SUPPORT.md](SUPPORT.md).

# License

The library is licensed under the [MIT license](LICENSE).
# Disclaimer and Delimitation

The developed software is based on the SRCI technology of "PROFIBUS and PROFINET International" (PI), but it is not an official publication of PI. It is a privately initiated project, created and currently maintained by me — but it is open to contributors for further development, improvement and ongoing maintenance.

The use of PI technology only serves to ensure the interoperability and functionality of the SRCI interface. There is no connection or partnership between this project and the PI organization.

This project is provided without any guarantee and can be used for private and commercial purposes. Any use is at the user’s own risk and responsibility.

[![Donate with PayPal](https://raw.githubusercontent.com/stefan-niedermann/paypal-donate-button/master/paypal-donate-button.png)](https://www.paypal.com/donate/?hosted_button_id=ERN6VH9WA95J6)
