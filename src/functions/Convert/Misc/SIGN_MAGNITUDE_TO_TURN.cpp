// SRCI Robot Library - C++ client: SIGN_MAGNITUDE_TO_TURN (ST source: Functions/Convert/Misc/SIGN_MAGNITUDE_TO_TURN.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/SIGN_MAGNITUDE_TO_TURN.hpp"

namespace srci {

SINT SIGN_MAGNITUDE_TO_TURN(BYTE Value, USINT Bits) {
    SINT SIGN_MAGNITUDE_TO_TURN = 0;
    // Sign bit
    BYTE _signBit = 0;
    // Mask of the value bits
    BYTE _mask = 0;
    _signBit = SHL(static_cast<BYTE>(1), Bits);
    _mask = convert<BYTE>(convert<INT>(_signBit) - 1);

    SIGN_MAGNITUDE_TO_TURN = convert<SINT>(Value & _mask);

    if ((Value & _signBit) != 0) {
        SIGN_MAGNITUDE_TO_TURN = static_cast<SINT>(-1 * SIGN_MAGNITUDE_TO_TURN);
    }
    return SIGN_MAGNITUDE_TO_TURN;
}

}  // namespace srci
