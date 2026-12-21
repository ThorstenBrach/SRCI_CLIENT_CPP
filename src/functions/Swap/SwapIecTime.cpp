// SRCI Robot Library - C++ client: SwapIecTime (ST source: Functions/Swap/SwapIecTime.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapIecTime.hpp"

namespace srci {

TOD SwapIecTime(TOD Value) {
    TOD SwapIecTime = 0;
    SwapBytes(adr(&Value), 4);

    SwapIecTime = Value;
    return SwapIecTime;
}

}  // namespace srci
