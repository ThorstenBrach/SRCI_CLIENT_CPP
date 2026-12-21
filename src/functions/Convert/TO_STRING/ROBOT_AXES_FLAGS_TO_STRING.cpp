// SRCI Robot Library - C++ client: ROBOT_AXES_FLAGS_TO_STRING (ST source: Functions/Convert/TO_STRING/ROBOT_AXES_FLAGS_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/ROBOT_AXES_FLAGS_TO_STRING.hpp"

namespace srci {

STRING<80> ROBOT_AXES_FLAGS_TO_STRING(const RobotAxesFlags& Value) {
    STRING<80> ROBOT_AXES_FLAGS_TO_STRING = STRING<80>();
    BYTE _tmpByte = 0;
    _tmpByte = set_bit(_tmpByte, 0, Value.Bit00);
    _tmpByte = set_bit(_tmpByte, 1, Value.AxisJ1);
    _tmpByte = set_bit(_tmpByte, 2, Value.AxisJ2);
    _tmpByte = set_bit(_tmpByte, 3, Value.AxisJ3);
    _tmpByte = set_bit(_tmpByte, 4, Value.AxisJ4);
    _tmpByte = set_bit(_tmpByte, 5, Value.AxisJ5);
    _tmpByte = set_bit(_tmpByte, 6, Value.AxisJ6);
    _tmpByte = set_bit(_tmpByte, 7, Value.Bit07);

    ROBOT_AXES_FLAGS_TO_STRING = BYTE_TO_STRING_BIN(_tmpByte);
    return ROBOT_AXES_FLAGS_TO_STRING;
}

}  // namespace srci
