// SRCI Robot Library - C++ client: ARM_CONFIG_SHOULDER_TO_STRING (ST source: Functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> ARM_CONFIG_SHOULDER_TO_STRING(ArmConfigShoulder Value) {
    STRING<80> ARM_CONFIG_SHOULDER_TO_STRING = STRING<80>();
    switch (Value) {
        case ArmConfigShoulder::USE_CONFIG: {
            ARM_CONFIG_SHOULDER_TO_STRING = StrReplace("Shoulder = USE_CONFIG ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigShoulder::SAME: {
            ARM_CONFIG_SHOULDER_TO_STRING = StrReplace("Shoulder = SAME ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigShoulder::FREE: {
            ARM_CONFIG_SHOULDER_TO_STRING = StrReplace("Shoulder = FREE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigShoulder::BACK: {
            ARM_CONFIG_SHOULDER_TO_STRING = StrReplace("Shoulder = BACK ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ArmConfigShoulder::FRONT: {
            ARM_CONFIG_SHOULDER_TO_STRING = StrReplace("Shoulder = FRONT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            ARM_CONFIG_SHOULDER_TO_STRING = CONCAT("ARM_CONFIG_SHOULDER_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return ARM_CONFIG_SHOULDER_TO_STRING;
}

}  // namespace srci
