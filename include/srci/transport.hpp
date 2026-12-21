// SRCI Robot Library - C++ client: exchange of the telegrams with the robot controller
// SPDX-License-Identifier: MIT
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <string>

namespace srci {

/// Base class of all errors of a transport.
class TransportError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
/// The connection cannot be opened (or the next attempt is not due yet).
class TransportConnectError : public TransportError {
public:
    using TransportError::TransportError;
};
/// No complete answer within the response timeout.
class TransportTimeoutError : public TransportError {
public:
    using TransportError::TransportError;
};
/// The connection was closed or lost.
class TransportClosedError : public TransportError {
public:
    using TransportError::TransportError;
};
/// The other side does not follow the lockstep protocol.
class TransportProtocolError : public TransportError {
public:
    using TransportError::TransportError;
};

struct TransportStatistics {
    std::uint64_t exchanges = 0;  ///< successful exchanges
    std::uint64_t errors = 0;     ///< failed exchanges
    std::uint64_t timeouts = 0;   ///< of these: no complete answer in time
    std::uint64_t connects = 0;   ///< connections opened
    double last_rtt = 0.0;        ///< round trip time of the last exchange [s]
    double max_rtt = 0.0;         ///< longest round trip time [s]
};

/// One exchange per cycle: the telegram to the robot controller (send_size bytes) out, the telegram of
/// the robot controller (recv_size bytes) in. Derive from it for another fieldbus or protocol.
class Transport {
public:
    Transport(std::size_t send_size, std::size_t recv_size) : send_size(send_size), recv_size(recv_size) {}
    virtual ~Transport() = default;
    Transport(const Transport&) = delete;
    Transport& operator=(const Transport&) = delete;

    /// Sends send_size bytes and receives recv_size bytes; throws TransportError.
    void exchange(const std::uint8_t* out, std::uint8_t* in);
    /// Opens the connection (exchange does it as well).
    virtual void connect() {}
    virtual void close() {}

    const std::size_t send_size;
    const std::size_t recv_size;
    TransportStatistics statistics;

protected:
    virtual void do_exchange(const std::uint8_t* out, std::uint8_t* in) = 0;
};

struct TcpOptions {
    double response_timeout = 0.1;   ///< time for one complete answer [s]
    double connect_timeout = 1.0;    ///< [s]
    bool reconnect = true;           ///< reconnect after an error
    double reconnect_initial = 0.1;  ///< delay after the first failed attempt [s], doubled every time
    double reconnect_max = 2.0;      ///< longest delay between two attempts [s]
    bool check_extra_bytes = true;   ///< more bytes than one telegram are an error
};

/// TCP client for the PLC gateway: raw telegrams without framing, exactly one answer per request. After an
/// error the connection is closed and the next exchange reconnects, so a late answer cannot be taken for
/// the answer of the next request. See docs/TRANSPORT.md.
class TcpTransport : public Transport {
public:
    TcpTransport(std::string host, int port, std::size_t send_size, std::size_t recv_size, TcpOptions options = {});
    ~TcpTransport() override;

    void connect() override;
    void close() override;
    bool connected() const;

    const std::string host;
    const int port;

protected:
    void do_exchange(const std::uint8_t* out, std::uint8_t* in) override;

private:
    using Clock = std::chrono::steady_clock;
    void drop();
    void ensure_connected();
    void failed_attempt();
    void transfer(const std::uint8_t* out, std::uint8_t* in);

    const TcpOptions _options;
    std::intptr_t _socket = -1;
    bool _closed = false;
    double _delay = 0.0;
    Clock::time_point _next_attempt{};
};

/// Exchange within the process, e.g. with an own simulation of the robot controller:
/// handler(out, in) fills `in` (recv_size bytes) with the answer to `out` (send_size bytes).
class LoopbackTransport : public Transport {
public:
    using Handler = std::function<void(const std::uint8_t* out, std::uint8_t* in)>;
    LoopbackTransport(Handler handler, std::size_t send_size, std::size_t recv_size)
        : Transport(send_size, recv_size), _handler(std::move(handler)) {}

protected:
    void do_exchange(const std::uint8_t* out, std::uint8_t* in) override { _handler(out, in); }

private:
    Handler _handler;
};

}  // namespace srci
