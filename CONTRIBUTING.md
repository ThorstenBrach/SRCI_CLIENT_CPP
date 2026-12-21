# Contributing

Thank you for your interest in the SRCI C++ client.

## How this repository is maintained

Almost all of the code in `include/srci` and `src` (function blocks, data types, functions) is
**generated** from the open SRCI PLC library
([SRCI_CLIENT_PLC](https://github.com/ThorstenBrach/SRCI_CLIENT_PLC)), so that the C++ client, the
[Python client](https://github.com/ThorstenBrach/SRCI_CLIENT_PY) and the PLC library stay identical: same
function blocks, same inputs and outputs, same error IDs. The generator and the tests (comparison with the
Python client, simulated robot controller) live in a separate development repository; this repository
receives the result.

This means a change made directly in a generated file (first lines: "DO NOT EDIT") would be overwritten by
the next release. Such changes are made in the PLC library or the generator first and come back here with
the next release. Written by hand are only

- `include/srci/api.hpp`, `include/srci/transport.hpp` and `src/api` (client and transports),
- `include/srci/iec` (types, operators and standard function blocks of IEC 61131-3),
- the examples and the documentation.

## Reporting bugs and ideas

Please open an [issue](https://github.com/ThorstenBrach/SRCI_CLIENT_CPP/issues/new/choose) and use one of the
forms. Helpful in every report:

- the version (`srci::CLIENT_VERSION` or the commit), compiler and operating system,
- the robot controller (manufacturer, firmware, SRCI version and profile),
- what you did, what you expected and what happened - ideally with the log (`program().system_log`, an
  `IMessageLogger`, or the log file of `minicobo`).

Results with a robot are very welcome with the form *Experience with a robot*.

Security problems (for example a robot that moves unexpectedly) please report privately, see
[SECURITY.md](SECURITY.md), not as a public issue.

## Pull requests

Pull requests are welcome, also for the examples and the documentation. Please describe what and why,
refer to the issue and, for a change of behavior, to the SRCI specification (chapter / table). They are not
merged directly: the change is carried over into the development repository (with tests and, for the
function blocks, into the PLC library as well) and published with the next release. The pull request is then
closed with a reference to that release, and you are named as co-author of the change.

## Code of conduct

Please follow the [code of conduct](CODE_OF_CONDUCT.md).
