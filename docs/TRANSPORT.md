# Transport: C++ ↔ PLC gateway

```
C++ (srci)  --TCP, raw telegram-->  PLC gateway  --PROFINET-->  Robot controller (RC)
            <--exactly one reply--
```

## Protocol

| Item | Definition |
|---|---|
| Roles | PLC = TCP server, C++ program = TCP client (one client at a time) |
| Payload | raw SRCI telegram, **no** additional header or framing |
| Lengths | fixed per direction: PLC→RC `TelegramLengthPlcToRob`, RC→PLC `TelegramLengthRobToPlc` (e.g. 256/256). Both sides must be configured identically |
| Order | lockstep: the client sends one telegram per cycle, the PLC answers each received telegram with exactly one telegram. The PLC never sends on its own |
| Cycle | defined by the client (`SrciClient`, default 10 ms). The cycle time must stay well below the LifeSign timeout of the RC |
| Integrity | provided by SRCI itself (LifeSign in header and footer, sequence ACKs) |

## Behaviour of `TcpTransport`

```cpp
srci::TcpOptions options;
options.response_timeout = 0.1;  // [s]
srci::TcpTransport transport("192.168.0.10", 5000, 256, 256, options);
```

- `exchange(out, in)` sends exactly `send_size` bytes and receives exactly `recv_size` bytes. Answers arriving
  in several TCP segments are assembled.
- **Response timeout** (`response_timeout`, default 100 ms): if the answer is not complete in time, the
  connection is closed. Reason: without framing a late answer would be read as the answer of the next
  request and shift the stream. The next `exchange` reconnects and starts with a clean stream.
- **Lockstep check**: if more bytes than one telegram arrive, `TransportProtocolError` is thrown and the
  connection is closed (can be disabled with `check_extra_bytes = false`).
- **Reconnect**: automatic on the next `exchange`, with a growing delay after failed connection attempts
  (`reconnect_initial` 0.1 s, doubled up to `reconnect_max` 2 s).
- Errors: `TransportConnectError`, `TransportTimeoutError`, `TransportClosedError`, `TransportProtocolError`
  (all derived from `TransportError`). Statistics in `transport.statistics` (exchanges, errors, timeouts,
  connects, round trip times).

`SrciClient` catches these errors: the program goes on with the last valid telegram, like PROFINET inputs that
keep their value, and the RobotTask reports a lasting loss by the LifeSign. `client.communication_error()`
returns the text of the last error; a timeout while waiting names it as well.

## Requirements for the PLC gateway FB

1. TCP server on a configurable port, accept one client; a new client replaces the old one.
2. Read exactly `TelegramLengthPlcToRob` bytes, copy them to the PROFINET output data of the robot, answer
   with the current PROFINET input data (`TelegramLengthRobToPlc` bytes).
3. Answer in the same PLC cycle if possible (the timeout of the client is 100 ms by default).
4. Never send without a request.
5. When the client disconnects: stop forwarding. The RC detects the missing LifeSign change and leaves the
   initialized state - no special handling needed.

[SRCI_SERVER_BRIDGE_TCP_IP](https://github.com/ThorstenBrach/SRCI_SERVER_BRIDGE_TCP_IP) contains such a function
block for TwinCAT 3 and CODESYS V3.5.

## Other transports

- `LoopbackTransport(handler, send_size, recv_size)` - in-process, e.g. with your own simulation of the robot
  controller: `handler(out, in)` fills `in` with the answer to `out`.
- **Own transport**, e.g. a PROFINET stack or a fieldbus card: derive from `srci::Transport` and implement
  `do_exchange` (one telegram out, one telegram in; throw a `TransportError` if that fails).

  ```cpp
  class MyFieldbus : public srci::Transport {
  public:
      MyFieldbus() : Transport(256, 256) {}

  protected:
      void do_exchange(const std::uint8_t* out, std::uint8_t* in) override {
          write_outputs(out, send_size);
          read_inputs(in, recv_size);
      }
  };
  ```

- **No transport**: `RobotProgram::step(robot_in_data, robot_out_data)` executes one cycle, e.g. in the cyclic
  task of a real-time system.
- **OPC UA** is not available in C++. The [Python client](https://github.com/ThorstenBrach/SRCI_CLIENT_PY) has an
  OPC UA transport.
