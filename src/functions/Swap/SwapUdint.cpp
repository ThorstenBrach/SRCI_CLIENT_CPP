// SRCI Robot Library - C++ client: SwapUdint (ST source: Functions/Swap/SwapUdint.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapUdint.hpp"

namespace srci {

UDINT SwapUdint(UDINT Value) {
    UDINT SwapUdint = 0;
    SwapBytes(adr(&Value), 4);

    SwapUdint = Value;
    return SwapUdint;
}

}  // namespace srci
