// SRCI Robot Library - C++ client: standard function blocks of IEC 61131-3 and the clock
// SPDX-License-Identifier: MIT
#pragma once

#include <chrono>

#include "srci/iec/types.hpp"

namespace srci {

/// Time source of the timers. Tests replace it with a clock they control.
class Clock {
public:
    virtual ~Clock() = default;
    virtual std::uint64_t milliseconds() {
        using namespace std::chrono;
        return static_cast<std::uint64_t>(
            duration_cast<std::chrono::milliseconds>(steady_clock::now().time_since_epoch()).count());
    }
};

inline Clock*& current_clock() {
    static Clock system;
    static Clock* clock = &system;
    return clock;
}
/// Sets the clock of all timers. The clock must live as long as it is used.
inline void set_clock(Clock& clock) { current_clock() = &clock; }

/// Rising edge: Q is TRUE for one call when CLK changes FALSE -> TRUE.
struct R_TRIG {
    BOOL CLK = false;
    BOOL Q = false;
    void operator()() {
        Q = CLK && !_last;
        _last = CLK;
    }

private:
    BOOL _last = false;
};

/// Falling edge: Q is TRUE for one call when CLK changes TRUE -> FALSE.
struct F_TRIG {
    BOOL CLK = false;
    BOOL Q = false;
    void operator()() {
        Q = !CLK && !_last;
        _last = !CLK;
    }

private:
    BOOL _last = true;  // no edge in the first call with CLK = FALSE
};

struct TimerBase {
    BOOL IN = false;
    TIME PT = 0;
    BOOL Q = false;
    TIME ET = 0;

protected:
    TIME elapsed(std::uint64_t now) const {
        const std::uint64_t t = now - _start;
        return t < PT ? static_cast<TIME>(t) : PT;
    }
    std::uint64_t _start = 0;
    BOOL _last = false;
};

/// On delay: Q becomes TRUE PT after IN became TRUE.
struct TON : TimerBase {
    void operator()() {
        const std::uint64_t now = current_clock()->milliseconds();
        if (IN) {
            if (!_last) _start = now;
            ET = elapsed(now);
            Q = ET >= PT;
        } else {
            ET = 0;
            Q = false;
        }
        _last = IN;
    }
};

/// Off delay: Q follows IN and stays TRUE for PT after IN became FALSE.
struct TOF : TimerBase {
    void operator()() {
        const std::uint64_t now = current_clock()->milliseconds();
        if (IN) {
            Q = true;
            ET = 0;
        } else {
            if (_last) _start = now;
            if (Q) {
                ET = elapsed(now);
                Q = ET < PT;
            }
        }
        _last = IN;
    }
};

/// Pulse: Q is TRUE for PT after a rising edge of IN (not retriggerable).
struct TP : TimerBase {
    void operator()() {
        const std::uint64_t now = current_clock()->milliseconds();
        if (!Q && IN && !_last && ET == 0) {
            _start = now;
            Q = true;
        }
        if (Q) {
            ET = elapsed(now);
            if (ET >= PT) Q = false;
        } else if (!IN) {
            ET = 0;
        }
        _last = IN;
    }
};

}  // namespace srci
