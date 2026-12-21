// SRCI Robot Library - C++ client: ARM_CONFIG_WRIST_TO_STRING (ST source: Functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> ARM_CONFIG_WRIST_TO_STRING(ArmConfigWrist Value) {
    STRING<80> ARM_CONFIG_WRIST_TO_STRING = STRING<80>();
    switch (Value) {
        case ArmConfigWrist::USE_CONFIG: {
            ARM_CONFIG_WRIST_TO_STRING = StrReplace("Wrist = USE_CONFIG ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigWrist::SAME: {
            ARM_CONFIG_WRIST_TO_STRING = StrReplace("Wrist = SAME ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigWrist::FREE: {
            ARM_CONFIG_WRIST_TO_STRING = StrReplace("Wrist = FREE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigWrist::FLIP: {
            ARM_CONFIG_WRIST_TO_STRING = StrReplace("Wrist = FLIP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigWrist::NON_FLIP: {
            ARM_CONFIG_WRIST_TO_STRING = StrReplace("Wrist = NON_FLIP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            ARM_CONFIG_WRIST_TO_STRING = CONCAT("ARM_CONFIG_WRIST_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return ARM_CONFIG_WRIST_TO_STRING;
}

}  // namespace srci
