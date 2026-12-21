// SRCI Robot Library - C++ client: GetHalfeByteLo (ST source: Functions/Swap/GetHalfeByteLo.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/GetHalfeByteLo.hpp"

namespace srci {

BYTE GetHalfeByteLo(BYTE Value) {
    BYTE GetHalfeByteLo = 0;
    GetHalfeByteLo = set_bit(GetHalfeByteLo, 0, bit(Value, 0));
    GetHalfeByteLo = set_bit(GetHalfeByteLo, 1, bit(Value, 1));
    GetHalfeByteLo = set_bit(GetHalfeByteLo, 2, bit(Value, 2));
    GetHalfeByteLo = set_bit(GetHalfeByteLo, 3, bit(Value, 3));
    return GetHalfeByteLo;
}

}  // namespace srci
