// SRCI Robot Library - C++ client: SwapIecDate (ST source: Functions/Swap/SwapIecDate.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapIecDate.hpp"

namespace srci {

UINT SwapIecDate(UINT Value) {
    UINT SwapIecDate = 0;
    SwapBytes(adr(&Value), 2);

    SwapIecDate = Value;
    return SwapIecDate;
}

}  // namespace srci
