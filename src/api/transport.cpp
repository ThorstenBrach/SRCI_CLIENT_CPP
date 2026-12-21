// SRCI Robot Library - C++ client: exchange of the telegrams with the robot controller
// SPDX-License-Identifier: MIT
//
// No header with the enums of the library here: windows.h defines macros like ERROR and DELETE.
#include "srci/transport.hpp"

#include <algorithm>
#include <utility>

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace srci {

namespace {

using Clock = std::chrono::steady_clock;

#ifdef _WIN32
using Socket = SOCKET;
constexpr int SEND_FLAGS = 0;
void close_socket(Socket s) { closesocket(s); }
void set_non_blocking(Socket s) {
    u_long on = 1;
    ioctlsocket(s, FIONBIO, &on);
}
bool pending() {
    const int e = WSAGetLastError();
    return e == WSAEWOULDBLOCK || e == WSAEINPROGRESS;
}
void start_network() {
    static const int result = [] {
        WSADATA data;
        return WSAStartup(MAKEWORD(2, 2), &data);
    }();
    if (result != 0) throw TransportConnectError("WSAStartup failed");
}
#else
using Socket = int;
constexpr Socket INVALID_SOCKET = -1;
#ifdef MSG_NOSIGNAL
constexpr int SEND_FLAGS = MSG_NOSIGNAL;
#else
constexpr int SEND_FLAGS = 0;
#endif
void close_socket(Socket s) { ::close(s); }
void set_non_blocking(Socket s) { fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK); }
bool pending() { return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINPROGRESS || errno == EINTR; }
void start_network() {}
#endif

Clock::duration seconds(double s) { return std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(s)); }

/// Waits until the socket is ready; false after the deadline.
bool wait_ready(Socket s, bool write, Clock::time_point deadline) {
    const auto left = std::chrono::duration_cast<std::chrono::microseconds>(deadline - Clock::now()).count();
    if (left <= 0) return false;
#ifdef _WIN32
    fd_set ready, failed;
    FD_ZERO(&ready);
    FD_ZERO(&failed);
    FD_SET(s, &ready);
    FD_SET(s, &failed);  // a refused connection is reported here
    timeval time{static_cast<long>(left / 1000000), static_cast<long>(left % 1000000)};
    return select(0, write ? nullptr : &ready, write ? &ready : nullptr, &failed, &time) > 0;
#else
    pollfd fd{s, static_cast<short>(write ? POLLOUT : POLLIN), 0};
    return ::poll(&fd, 1, static_cast<int>((left + 999) / 1000)) > 0;
#endif
}

/// Connects to one address; INVALID_SOCKET if that is not possible before the deadline.
Socket open_socket(const addrinfo& address, Clock::time_point deadline) {
    const Socket s = ::socket(address.ai_family, address.ai_socktype, address.ai_protocol);
    if (s == INVALID_SOCKET) return s;
    set_non_blocking(s);
#ifdef _WIN32
    const int length = static_cast<int>(address.ai_addrlen);
#else
    const socklen_t length = address.ai_addrlen;
#endif
    bool ok = ::connect(s, address.ai_addr, length) == 0;
    if (!ok && pending() && wait_ready(s, true, deadline)) {
        int error = 0;
        socklen_t size = sizeof(error);
        ok = getsockopt(s, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&error), &size) == 0 && error == 0;
    }
    if (!ok) {
        close_socket(s);
        return INVALID_SOCKET;
    }
    const int on = 1;
    setsockopt(s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&on), sizeof(on));
    setsockopt(s, SOL_SOCKET, SO_KEEPALIVE, reinterpret_cast<const char*>(&on), sizeof(on));
    return s;
}

}  // namespace

void Transport::exchange(const std::uint8_t* out, std::uint8_t* in) {
    const auto start = Clock::now();
    try {
        do_exchange(out, in);
    } catch (const TransportTimeoutError&) {
        ++statistics.errors;
        ++statistics.timeouts;
        throw;
    } catch (const TransportError&) {
        ++statistics.errors;
        throw;
    }
    ++statistics.exchanges;
    statistics.last_rtt = std::chrono::duration<double>(Clock::now() - start).count();
    statistics.max_rtt = std::max(statistics.max_rtt, statistics.last_rtt);
}

TcpTransport::TcpTransport(std::string host, int port, std::size_t send_size, std::size_t recv_size, TcpOptions options)
    : Transport(send_size, recv_size), host(std::move(host)), port(port), _options(options) {}

TcpTransport::~TcpTransport() { drop(); }

bool TcpTransport::connected() const { return _socket != -1; }

void TcpTransport::drop() {
    if (_socket != -1) close_socket(static_cast<Socket>(_socket));
    _socket = -1;
}

void TcpTransport::close() {
    _closed = true;
    drop();
}

void TcpTransport::failed_attempt() {
    _delay = _delay == 0.0 ? _options.reconnect_initial : std::min(_delay * 2.0, _options.reconnect_max);
    _next_attempt = Clock::now() + seconds(_delay);
}

void TcpTransport::connect() {
    _closed = false;
    drop();
    start_network();
    const std::string target = host + ":" + std::to_string(port);
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* found = nullptr;
    if (getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &found) != 0) {
        failed_attempt();
        throw TransportConnectError("cannot connect to " + target + ": unknown host");
    }
    const auto deadline = Clock::now() + seconds(_options.connect_timeout);
    Socket s = INVALID_SOCKET;
    for (const addrinfo* a = found; a != nullptr && s == INVALID_SOCKET; a = a->ai_next) s = open_socket(*a, deadline);
    freeaddrinfo(found);
    if (s == INVALID_SOCKET) {
        failed_attempt();
        throw TransportConnectError("cannot connect to " + target);
    }
    _socket = static_cast<std::intptr_t>(s);
    _delay = 0.0;
    ++statistics.connects;
}

void TcpTransport::ensure_connected() {
    if (connected()) return;
    if (_closed) throw TransportClosedError("transport was closed");
    if (statistics.connects > 0 || _delay > 0.0) {
        if (!_options.reconnect) throw TransportConnectError("connection lost and reconnect is disabled");
        if (Clock::now() < _next_attempt) {
            throw TransportConnectError("no connection to " + host + ":" + std::to_string(port) + ", next attempt delayed");
        }
    }
    connect();
}

void TcpTransport::do_exchange(const std::uint8_t* out, std::uint8_t* in) {
    ensure_connected();
    try {
        transfer(out, in);
    } catch (const TransportError&) {
        drop();
        throw;
    }
}

void TcpTransport::transfer(const std::uint8_t* out, std::uint8_t* in) {
    const Socket s = static_cast<Socket>(_socket);
    const auto deadline = Clock::now() + seconds(_options.response_timeout);
    const auto timeout = [&](std::size_t got) {
        return TransportTimeoutError("no complete answer within " + std::to_string(static_cast<int>(_options.response_timeout * 1000)) +
                                     " ms (" + std::to_string(got) + "/" + std::to_string(recv_size) + " bytes)");
    };
    for (std::size_t sent = 0; sent < send_size;) {
        const auto n = ::send(s, reinterpret_cast<const char*>(out) + sent, static_cast<int>(send_size - sent), SEND_FLAGS);
        if (n > 0) {
            sent += static_cast<std::size_t>(n);
        } else if (!pending()) {
            throw TransportClosedError("connection lost (send)");
        } else if (!wait_ready(s, true, deadline)) {
            throw timeout(0);
        }
    }
    for (std::size_t got = 0; got < recv_size;) {
        const auto n = ::recv(s, reinterpret_cast<char*>(in) + got, static_cast<int>(recv_size - got), 0);
        if (n > 0) {
            got += static_cast<std::size_t>(n);
        } else if (n == 0) {
            throw TransportClosedError("the other side closed the connection");
        } else if (!pending()) {
            throw TransportClosedError("connection lost (receive)");
        } else if (!wait_ready(s, false, deadline)) {
            throw timeout(got);
        }
    }
    char extra = 0;
    if (_options.check_extra_bytes && ::recv(s, &extra, 1, MSG_PEEK) > 0) {
        throw TransportProtocolError("received more bytes than one telegram (lockstep violated)");
    }
}

}  // namespace srci
