// SRCI Robot Library - C++ client: WORD_TO_STRING_HEX (ST source: Functions/Convert/TO_STRING/WORD_TO_STRING_HEX.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/WORD_TO_STRING_HEX.hpp"

namespace srci {

STRING<80> WORD_TO_STRING_HEX(WORD Value) {
    STRING<80> WORD_TO_STRING_HEX = STRING<80>();
    // high Byte
    BYTE _highByte = 0;
    // low Byte
    BYTE _lowByte = 0;
    // high Nibble
    BYTE _highNibble = 0;
    // low Nibble
    BYTE _lowNibble = 0;
    // single Hex char
    STRING<1> hexChar = STRING<1>();
    // Hex chars
    ARRAY<0, 15, STRING<1>> hexChars = [] { ARRAY<0, 15, STRING<1>> v; v[0] = "0"; v[1] = "1"; v[2] = "2"; v[3] = "3"; v[4] = "4"; v[5] = "5"; v[6] = "6"; v[7] = "7"; v[8] = "8"; v[9] = "9"; v[10] = "A"; v[11] = "B"; v[12] = "C"; v[13] = "D"; v[14] = "E"; v[15] = "F"; return v; }();
    // get high and low byte from word
    _highByte = convert<BYTE>(SHR(static_cast<WORD>(Value), 8));
    _lowByte = convert<BYTE>(Value & 255);

    // convert highest Byte to HEX
    _highNibble = SHR(static_cast<BYTE>(_highByte), 4);
    _lowNibble = static_cast<BYTE>(_highByte & 15);
    WORD_TO_STRING_HEX = CONCAT(hexChars[_highNibble], hexChars[_lowNibble]);

    // convert lowest Byte to HEX
    _highNibble = SHR(static_cast<BYTE>(_lowByte), 4);
    _lowNibble = static_cast<BYTE>(_lowByte & 15);
    WORD_TO_STRING_HEX = CONCAT(WORD_TO_STRING_HEX, CONCAT(hexChars[_highNibble], hexChars[_lowNibble]));
    return WORD_TO_STRING_HEX;
}

}  // namespace srci
