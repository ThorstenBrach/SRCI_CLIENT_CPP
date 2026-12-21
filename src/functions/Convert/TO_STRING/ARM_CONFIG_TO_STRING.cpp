// SRCI Robot Library - C++ client: ARM_CONFIG_TO_STRING (ST source: Functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_ELBOW_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.hpp"

namespace srci {

STRING<80> ARM_CONFIG_TO_STRING(const ArmConfigParameter& Value) {
    STRING<80> ARM_CONFIG_TO_STRING = STRING<80>();
    // temporary byte
    BYTE _tmpByte = 0;
    ARM_CONFIG_TO_STRING = "";
    ARM_CONFIG_TO_STRING = CONCAT(ARM_CONFIG_TO_STRING, ARM_CONFIG_SHOULDER_TO_STRING(Value.Shoulder));
    ARM_CONFIG_TO_STRING = CONCAT(ARM_CONFIG_TO_STRING, " ; ");
    ARM_CONFIG_TO_STRING = CONCAT(ARM_CONFIG_TO_STRING, ARM_CONFIG_ELBOW_TO_STRING(Value.Elbow));
    ARM_CONFIG_TO_STRING = CONCAT(ARM_CONFIG_TO_STRING, " ; ");
    ARM_CONFIG_TO_STRING = CONCAT(ARM_CONFIG_TO_STRING, ARM_CONFIG_WRIST_TO_STRING(Value.Wrist));
    return ARM_CONFIG_TO_STRING;
}

}  // namespace srci
