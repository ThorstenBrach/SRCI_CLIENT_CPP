// SRCI Robot Library - C++ client: standard function blocks of IEC 61131-3
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/iec/types.hpp"

namespace srci {

/// Rising edge detection.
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

/// Falling edge detection.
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

}  // namespace srci
