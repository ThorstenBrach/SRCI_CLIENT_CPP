// SRCI Robot Library - C++ client: precise waiting for the next cycle (internal)
// SPDX-License-Identifier: MIT
#include "timer.hpp"

#include <thread>

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
#endif

namespace srci::detail {

#ifdef _WIN32
CycleTimer::CycleTimer()
    : _handle(CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS)) {}
CycleTimer::~CycleTimer() {
    if (_handle != nullptr) CloseHandle(_handle);
}
#else
CycleTimer::CycleTimer() = default;
CycleTimer::~CycleTimer() = default;
#endif

void CycleTimer::sleep_until(std::chrono::steady_clock::time_point time) {
#ifdef _WIN32
    const auto left = std::chrono::duration_cast<std::chrono::nanoseconds>(time - std::chrono::steady_clock::now()).count();
    if (left <= 0) return;
    LARGE_INTEGER due;
    due.QuadPart = -(left / 100);  // relative, in units of 100 ns
    if (_handle != nullptr && SetWaitableTimer(_handle, &due, 0, nullptr, nullptr, FALSE) != 0) {
        WaitForSingleObject(_handle, INFINITE);
        return;
    }
#endif
    std::this_thread::sleep_until(time);
}

}  // namespace srci::detail
