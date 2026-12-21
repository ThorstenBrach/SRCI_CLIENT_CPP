// SRCI Robot Library - C++ client: ArmConfigParameterToBytes (ST source: Functions/Convert/Misc/ArmConfigParameterToBytes.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/ArmConfigParameterToBytes.hpp"

namespace srci {

ARRAY<0, 1, BYTE> ArmConfigParameterToBytes(const ArmConfigParameter& Value) {
    ARRAY<0, 1, BYTE> ArmConfigParameterToBytes = ARRAY<0, 1, BYTE>();
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 0, bit(Value.Shoulder, 0));
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 1, bit(Value.Shoulder, 1));
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 2, bit(Value.Shoulder, 2));
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 3, bit(Value.Shoulder, 3));
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 4, bit(Value.Elbow, 0));
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 5, bit(Value.Elbow, 1));
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 6, bit(Value.Elbow, 2));
    ArmConfigParameterToBytes[0] = set_bit(ArmConfigParameterToBytes[0], 7, bit(Value.Elbow, 3));
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 0, bit(Value.Wrist, 0));
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 1, bit(Value.Wrist, 1));
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 2, bit(Value.Wrist, 2));
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 3, bit(Value.Wrist, 3));
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 4, false);
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 5, false);
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 6, false);
    ArmConfigParameterToBytes[1] = set_bit(ArmConfigParameterToBytes[1], 7, false);
    return ArmConfigParameterToBytes;
}

}  // namespace srci
