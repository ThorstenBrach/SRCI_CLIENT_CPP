// SRCI Robot Library - C++ client: SwapInt (ST source: Functions/Swap/SwapInt.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapInt.hpp"

namespace srci {

INT SwapInt(INT Value) {
    INT SwapInt = 0;
    SwapBytes(adr(&Value), 2);

    SwapInt = Value;
    return SwapInt;
}

}  // namespace srci
