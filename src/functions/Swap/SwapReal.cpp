// SRCI Robot Library - C++ client: SwapReal (ST source: Functions/Swap/SwapReal.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapReal.hpp"

namespace srci {

REAL SwapReal(REAL Value) {
    REAL SwapReal = 0.0F;
    SwapBytes(adr(&Value), 4);

    SwapReal = Value;
    return SwapReal;
}

}  // namespace srci
