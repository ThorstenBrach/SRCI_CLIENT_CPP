// SRCI Robot Library - C++ client: SwapDword (ST source: Functions/Swap/SwapDword.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapDword.hpp"

namespace srci {

DWORD SwapDword(DWORD Value) {
    DWORD SwapDword = 0;
    SwapBytes(adr(&Value), 4);

    SwapDword = Value;
    return SwapDword;
}

}  // namespace srci
