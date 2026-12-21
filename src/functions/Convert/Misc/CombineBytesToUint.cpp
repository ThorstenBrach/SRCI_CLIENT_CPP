// SRCI Robot Library - C++ client: CombineBytesToUint (ST source: Functions/Convert/Misc/CombineBytesToUint.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/CombineBytesToUint.hpp"

namespace srci {

UINT CombineBytesToUint(BYTE HiByte, BYTE LoByte) {
    UINT CombineBytesToUint = 0;
    CombineBytesToUint = set_bit(CombineBytesToUint, 0, bit(LoByte, 0));
    CombineBytesToUint = set_bit(CombineBytesToUint, 1, bit(LoByte, 1));
    CombineBytesToUint = set_bit(CombineBytesToUint, 2, bit(LoByte, 2));
    CombineBytesToUint = set_bit(CombineBytesToUint, 3, bit(LoByte, 3));
    CombineBytesToUint = set_bit(CombineBytesToUint, 4, bit(LoByte, 4));
    CombineBytesToUint = set_bit(CombineBytesToUint, 5, bit(LoByte, 5));
    CombineBytesToUint = set_bit(CombineBytesToUint, 6, bit(LoByte, 6));
    CombineBytesToUint = set_bit(CombineBytesToUint, 7, bit(LoByte, 7));

    CombineBytesToUint = set_bit(CombineBytesToUint, 8, bit(HiByte, 0));
    CombineBytesToUint = set_bit(CombineBytesToUint, 9, bit(HiByte, 1));
    CombineBytesToUint = set_bit(CombineBytesToUint, 10, bit(HiByte, 2));
    CombineBytesToUint = set_bit(CombineBytesToUint, 11, bit(HiByte, 3));
    CombineBytesToUint = set_bit(CombineBytesToUint, 12, bit(HiByte, 4));
    CombineBytesToUint = set_bit(CombineBytesToUint, 13, bit(HiByte, 5));
    CombineBytesToUint = set_bit(CombineBytesToUint, 14, bit(HiByte, 6));
    CombineBytesToUint = set_bit(CombineBytesToUint, 15, bit(HiByte, 7));
    return CombineBytesToUint;
}

}  // namespace srci
