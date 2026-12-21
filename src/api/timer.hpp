// SRCI Robot Library - C++ client: precise waiting for the next cycle (internal)
// SPDX-License-Identifier: MIT
#pragma once

#include <chrono>

namespace srci::detail {

/// Like std::this_thread::sleep_until; on Windows with a high resolution timer, because the default
/// resolution (about 15 ms) is longer than a cycle.
class CycleTimer {
public:
    CycleTimer();
    ~CycleTimer();
    CycleTimer(const CycleTimer&) = delete;
    CycleTimer& operator=(const CycleTimer&) = delete;

    void sleep_until(std::chrono::steady_clock::time_point time);

private:
    void* _handle = nullptr;
};

}  // namespace srci::detail
