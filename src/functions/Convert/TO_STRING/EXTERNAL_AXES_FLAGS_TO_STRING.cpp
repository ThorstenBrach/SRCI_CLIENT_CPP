// SRCI Robot Library - C++ client: EXTERNAL_AXES_FLAGS_TO_STRING (ST source: Functions/Convert/TO_STRING/EXTERNAL_AXES_FLAGS_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/EXTERNAL_AXES_FLAGS_TO_STRING.hpp"

namespace srci {

STRING<80> EXTERNAL_AXES_FLAGS_TO_STRING(const ExternalAxesFlags& Value) {
    STRING<80> EXTERNAL_AXES_FLAGS_TO_STRING = STRING<80>();
    BYTE _tmpByte = 0;
    _tmpByte = set_bit(_tmpByte, 0, Value.Bit00);
    _tmpByte = set_bit(_tmpByte, 1, Value.AxisE1);
    _tmpByte = set_bit(_tmpByte, 2, Value.AxisE2);
    _tmpByte = set_bit(_tmpByte, 3, Value.AxisE3);
    _tmpByte = set_bit(_tmpByte, 4, Value.AxisE4);
    _tmpByte = set_bit(_tmpByte, 5, Value.AxisE5);
    _tmpByte = set_bit(_tmpByte, 6, Value.AxisE6);
    _tmpByte = set_bit(_tmpByte, 7, Value.Bit07);

    EXTERNAL_AXES_FLAGS_TO_STRING = BYTE_TO_STRING_BIN(_tmpByte);
    return EXTERNAL_AXES_FLAGS_TO_STRING;
}

}  // namespace srci
