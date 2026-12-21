// SRCI Robot Library - C++ client: TURN_TO_SIGN_MAGNITUDE (ST source: Functions/Convert/Misc/TURN_TO_SIGN_MAGNITUDE.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/TURN_TO_SIGN_MAGNITUDE.hpp"

namespace srci {

BYTE TURN_TO_SIGN_MAGNITUDE(SINT Turns, USINT Bits) {
    BYTE TURN_TO_SIGN_MAGNITUDE = 0;
    // Sign bit
    BYTE _signBit = 0;
    // Largest magnitude
    INT _max = 0;
    // Magnitude
    INT _abs = 0;
    _signBit = SHL(static_cast<BYTE>(1), Bits);
    _max = static_cast<INT>(convert<INT>(_signBit) - 1);
    _abs = static_cast<INT>(ABS<LINT>(convert<INT>(Turns)));

    // out of range -> clamp
    if (_abs > _max) {
        _abs = _max;
    }

    TURN_TO_SIGN_MAGNITUDE = convert<BYTE>(_abs);

    if (Turns < 0) {
        TURN_TO_SIGN_MAGNITUDE = static_cast<BYTE>(TURN_TO_SIGN_MAGNITUDE | _signBit);
    }
    return TURN_TO_SIGN_MAGNITUDE;
}

}  // namespace srci
