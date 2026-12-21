// SRCI Robot Library - C++ client: RobotProgram and SrciClient
// SPDX-License-Identifier: MIT
#include "srci/api.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <ctime>

#include "timer.hpp"

namespace srci {

namespace {

using Steady = std::chrono::steady_clock;

Steady::duration seconds(double s) { return std::chrono::duration_cast<Steady::duration>(std::chrono::duration<double>(s)); }

/// Days since 1970-01-01.
UDINT days(const std::tm& t) {
    const int y = t.tm_year + 1900 - (t.tm_mon < 2 ? 1 : 0);
    const int era = y / 400;
    const int year = y - era * 400;
    const int day = (153 * ((t.tm_mon + 10) % 12) + 2) / 5 + t.tm_mday - 1;
    return static_cast<UDINT>(era * 146097 + year * 365 + year / 4 - year / 100 + day - 719468);
}

std::string hex(WORD value) {
    char text[8];
    std::snprintf(text, sizeof(text), "%04X", static_cast<unsigned>(value));
    return text;
}

}  // namespace

SystemTime system_time_now() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() % 1000;
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &time);
#else
    localtime_r(&time, &local);
#endif
    SystemTime result;
    result.SystemDate = days(local) * 86400U;
    result.SystemTime_ = static_cast<TOD>((local.tm_hour * 3600 + local.tm_min * 60 + local.tm_sec) * 1000 + ms);
    return result;
}

// ---------------------------------------------------------------------------- RobotProgram

RobotProgram::RobotProgram(std::size_t send_size, std::size_t recv_size, const char* robot_name)
    : send_size(send_size), recv_size(recv_size), _in(recv_size), _out(send_size) {
    robot_task.RobotName = robot_name;
    robot_task.Enable = true;
    ParCfg.Com.TelegramLengthPlcToRob = static_cast<UINT>(send_size);
    ParCfg.Com.TelegramLengthRobToPlc = static_cast<UINT>(recv_size);
    robot_task.RobotInData = ArrayRef<BYTE>(_in.data(), 0, static_cast<int>(recv_size) - 1);
    robot_task.RobotOutData = ArrayRef<BYTE>(_out.data(), 0, static_cast<int>(send_size) - 1);
    robot_task.UserData = &user_data;
    robot_task.ToolData = tools;
    robot_task.FrameData = frames;
    robot_task.LoadData = loads;
    robot_task.WorkAreas = work_areas;
    robot_task.SWLimits = &sw_limits;
    robot_task.DefaultDynamics = &default_dynamics;
    robot_task.ReferenceDynamics = &reference_dynamics;
    robot_task.SystemLog = &system_log;
    robot_task.MessageLog = &message_log;
    robot_task.AxesGroup = &axes_group;
}

void RobotProgram::remove(const FunctionBlock& block) {
    _blocks.erase(std::remove_if(_blocks.begin(), _blocks.end(), [&](const Entry& e) { return e.block == &block; }),
                  _blocks.end());
}

bool RobotProgram::contains(const FunctionBlock& block) const {
    return std::any_of(_blocks.begin(), _blocks.end(), [&](const Entry& e) { return e.block == &block; });
}

void RobotProgram::step(const std::uint8_t* robot_in_data, std::uint8_t* robot_out_data) {
    std::copy(robot_in_data, robot_in_data + recv_size, _in.begin());
    for (const Entry& e : _blocks) e.call();
    if (external_logger != nullptr) {
        robot_task.ExternalLogger = external_logger;
        robot_task.LogLevel = log_level;
    }
    robot_task.SystemTime = system_time_now();
    robot_task();
    std::copy(_out.begin(), _out.end(), robot_out_data);
}

// ---------------------------------------------------------------------------- SrciClient

CommandError::CommandError(const std::string& block, const std::string& text, WORD error_id)
    : SrciError(block + ": " + text + " (ErrorID 16#" + hex(error_id) + ")"), block(block), error_id(error_id) {}

SrciClient::SrciClient(Transport& transport, double cycle_time)
    : _transport(transport),
      _cycle_time(cycle_time),
      _program(std::make_unique<RobotProgram>(transport.send_size, transport.recv_size)),
      _in(transport.recv_size),
      _out(transport.send_size) {
    if (!(cycle_time > 0.0)) throw std::invalid_argument("cycle_time must be > 0");
}

SrciClient::~SrciClient() { close(); }

void SrciClient::close() {
    {
        const std::lock_guard<std::mutex> lock(_mutex);
        _stop = _closed = true;
    }
    _wake.notify_all();
    if (_thread.joinable()) _thread.join();
    _transport.close();
}

void SrciClient::check_running() {
    const std::lock_guard<std::mutex> lock(_mutex);
    if (_closed) throw SrciError("client is closed");
    if (_failure) std::rethrow_exception(_failure);
    if (!_thread.joinable()) _thread = std::thread(&SrciClient::thread, this);
}

void SrciClient::thread() {
    try {
        detail::CycleTimer timer;
        auto next = Steady::now();
        const auto period = seconds(_cycle_time);
        for (;;) {
            {
                const std::lock_guard<std::mutex> lock(_mutex);
                if (_stop) return;
            }
            one_cycle();
            next += period;
            const auto now = Steady::now();
            if (now > next) next += ((now - next) / period + 1) * period;  // overrun: skip the missed cycles
            timer.sleep_until(next);
        }
    } catch (...) {
        const std::lock_guard<std::mutex> lock(_mutex);
        _failure = std::current_exception();
    }
    _wake.notify_all();
}

void SrciClient::one_cycle() {
    // without a new telegram the program runs with the last one (like PROFINET inputs that keep their
    // value); the RobotTask detects a lasting loss by the LifeSign
    std::string error;
    try {
        _transport.exchange(_out.data(), _in.data());
    } catch (const TransportError& e) {
        error = e.what();
        if (error.empty()) error = "transport error";
    }
    bool notify = false;
    {
        const std::lock_guard<std::mutex> lock(_mutex);
        _communication_error = error;
        _program->step(_in.data(), _out.data());
        ++_cycle;
        for (Waiter* w : _waiters) {
            if (w->finished) continue;
            ++w->cycles;
            try {
                w->finished = (*w->condition)();
            } catch (...) {
                w->error = std::current_exception();
                w->finished = true;
            }
            notify = notify || w->finished;
        }
    }
    if (notify) _wake.notify_all();
}

int SrciClient::run_until(const std::function<bool()>& condition, double timeout, const std::string& what) {
    check_running();
    Waiter waiter{&condition, 0, false, nullptr};
    const auto deadline = Steady::now() + seconds(timeout);
    std::unique_lock<std::mutex> lock(_mutex);
    _waiters.push_back(&waiter);
    _wake.wait_until(lock, deadline, [&] { return waiter.finished || _stop || _failure; });
    _waiters.erase(std::remove(_waiters.begin(), _waiters.end(), &waiter), _waiters.end());
    if (waiter.error) std::rethrow_exception(waiter.error);
    if (waiter.finished) return waiter.cycles;
    if (_failure) std::rethrow_exception(_failure);
    if (_stop) throw SrciError("client is closed");
    std::string text = "timeout waiting for " + what;
    if (!_communication_error.empty()) text += " (" + _communication_error + ")";
    throw WaitTimeoutError(text);
}

void SrciClient::run(int cycles) {
    int count = 0;
    run_until([&] { return ++count >= cycles; }, 10.0 + 2.0 * cycles * _cycle_time, std::to_string(cycles) + " cycles");
}

void SrciClient::idle(double time) {
    check_running();
    std::this_thread::sleep_for(seconds(time));
}

void SrciClient::call(const std::function<void()>& fn) {
    const std::lock_guard<std::mutex> lock(_mutex);
    fn();
}

std::uint64_t SrciClient::cycle() {
    const std::lock_guard<std::mutex> lock(_mutex);
    return _cycle;
}

std::string SrciClient::communication_error() {
    const std::lock_guard<std::mutex> lock(_mutex);
    return _communication_error;
}

void SrciClient::remove(FunctionBlock& block) {
    call([&] { _program->remove(block); });
}

void SrciClient::wait_initialized(double timeout) {
    bool error = false;
    WORD error_id = 0;
    run_until(
        [&] {
            error = _program->robot_task.Error;
            error_id = _program->robot_task.ErrorID;
            return error || _program->commands_enabled();
        },
        timeout, "the initialization of the RobotTask");
    if (error) throw CommandError("MC_RobotTaskFB", "initialization failed", error_id);
}

}  // namespace srci
