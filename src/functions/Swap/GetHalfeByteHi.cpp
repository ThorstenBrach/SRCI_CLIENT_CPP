// SRCI Robot Library - C++ client: GetHalfeByteHi (ST source: Functions/Swap/GetHalfeByteHi.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/GetHalfeByteHi.hpp"

namespace srci {

BYTE GetHalfeByteHi(BYTE Value) {
    BYTE GetHalfeByteHi = 0;
    GetHalfeByteHi = set_bit(GetHalfeByteHi, 0, bit(Value, 4));
    GetHalfeByteHi = set_bit(GetHalfeByteHi, 1, bit(Value, 5));
    GetHalfeByteHi = set_bit(GetHalfeByteHi, 2, bit(Value, 6));
    GetHalfeByteHi = set_bit(GetHalfeByteHi, 3, bit(Value, 7));
    return GetHalfeByteHi;
}

}  // namespace srci
