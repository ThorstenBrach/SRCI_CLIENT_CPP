# Change Log
All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](http://keepachangelog.com/)
and this project adheres to [Semantic Versioning](http://semver.org/).
The version is the version of the PLC library the client is generated from (1.5.8 = RobotLibrary
V1.5.8.0, profile V1.5, specification V1.5.9). Releases of the client only have a fourth digit (1.5.8.1).

## [Unreleased]

## [1.5.8.1] - 2026-12-26

Correction of the C++ client; the PLC library 1.5.8.0 is unchanged.

### Added
- vcpkg: the repository is a vcpkg registry with the port `srci-client` (feature `shared` for the DLL / `.so`). The
  release workflow enters new versions (ThorstenBrach/SRCI_INTERNAL#72).

### Fixed
- A deleted `MC_RobotTaskFB` (also `RobotProgram`, `SrciClient`) releases its telegram buffers. Before, a new one
  could be refused with 16#8008 (`ERR_PERIPHERY_INVALID`) if its buffers got the same addresses.

## [1.5.8] - 2026-12-21

First version of the C++ client, generated from the PLC library 1.5.8.0.

The packages were replaced on the day of the release. The first ones contained an error: function blocks without
input parameters (GroupReset, GroupStop, ReadRobotSWLimits, ReadCallSubprogramCyclic, ...) could take their parameters
as changed in every cycle and send the command again and again. If you downloaded 1.5.8 on 2026-12-21, please
download it again (ThorstenBrach/SRCI_INTERNAL#65).

### Added
- All function blocks, data types and functions of the SRCI PLC library as C++17 classes, kept
  identical to it (`srci/fb.hpp`). The structures have the memory layout of the PLC.
- `srci::RobotProgram` (RobotTask + user data + function blocks) and `srci::SrciClient` (sequential
  programs; the cycle runs in a background thread like a PLC task) in `srci/api.hpp`.
- Transports in `srci/transport.hpp`: TCP/IP to a PLC gateway (lockstep, reconnect), loopback, base
  class for own transports.
- Library parameters as CMake variables (`-DSRCI_TOOL_MAX=20`, ...).
- CMake target `srci::client`, installation with `find_package(srci_client)`; optionally also a shared
  library `srci::client_shared` (`-DSRCI_BUILD_SHARED=ON`).
- Packages for Windows x64 (MSVC) and Linux x64 (GCC) with every release (ThorstenBrach/SRCI_INTERNAL#59).
- Examples: quickstart, every function of the profile Core, JAKA MiniCobo, own project with the
  ready-made package and the DLL (ThorstenBrach/SRCI_INTERNAL#60).
- Example JAKA MiniCobo: command `tour` (linear and joint moves), `--force-core` and `--hold-to-run` for firmware 3.3.15, the position is checked again after
  switching on; first test on the robot (ThorstenBrach/SRCI_INTERNAL#62).
