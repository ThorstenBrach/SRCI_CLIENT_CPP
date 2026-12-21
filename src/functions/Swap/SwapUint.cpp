// SRCI Robot Library - C++ client: SwapUint (ST source: Functions/Swap/SwapUint.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapUint.hpp"

namespace srci {

UINT SwapUint(UINT Value) {
    UINT SwapUint = 0;
    SwapBytes(adr(&Value), 2);

    SwapUint = Value;
    return SwapUint;
}

}  // namespace srci
