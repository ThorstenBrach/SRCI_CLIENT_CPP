// SRCI Robot Library - C++ client: CombineHalfBytes (ST source: Functions/Convert/Misc/CombineHalfBytes.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/CombineHalfBytes.hpp"

namespace srci {

USINT CombineHalfBytes(BYTE HalfByteHi, BYTE HalfByteLo) {
    USINT CombineHalfBytes = 0;
    // merage ParSeq and Priority to combined variable
    CombineHalfBytes = set_bit(CombineHalfBytes, 0, bit(HalfByteLo, 0));
    CombineHalfBytes = set_bit(CombineHalfBytes, 1, bit(HalfByteLo, 1));
    CombineHalfBytes = set_bit(CombineHalfBytes, 2, bit(HalfByteLo, 2));
    CombineHalfBytes = set_bit(CombineHalfBytes, 3, bit(HalfByteLo, 3));

    CombineHalfBytes = set_bit(CombineHalfBytes, 4, bit(HalfByteHi, 0));
    CombineHalfBytes = set_bit(CombineHalfBytes, 5, bit(HalfByteHi, 1));
    CombineHalfBytes = set_bit(CombineHalfBytes, 6, bit(HalfByteHi, 2));
    CombineHalfBytes = set_bit(CombineHalfBytes, 7, bit(HalfByteHi, 3));
    return CombineHalfBytes;
}

}  // namespace srci
