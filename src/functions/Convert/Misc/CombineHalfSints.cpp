// SRCI Robot Library - C++ client: CombineHalfSints (ST source: Functions/Convert/Misc/CombineHalfSints.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/CombineHalfSints.hpp"
#include "srci/functions/Convert/Misc/TURN_TO_SIGN_MAGNITUDE.hpp"

namespace srci {

USINT CombineHalfSints(SINT HalfSintHi, SINT HalfSintLo) {
    USINT CombineHalfSints = 0;
    // sign + magnitude nibbles (bits 0..2 value, bit 3 sign), HalfSintHi in bits 4..7
    CombineHalfSints = convert<USINT>(SHL(static_cast<BYTE>(TURN_TO_SIGN_MAGNITUDE(HalfSintHi, 3)), 4) | TURN_TO_SIGN_MAGNITUDE(HalfSintLo, 3));
    return CombineHalfSints;
}

}  // namespace srci
