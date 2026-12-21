// SRCI Robot Library - C++ client: TRIGGER_MODE_LIMIT_TO_STRING (ST source: Functions/Convert/TO_STRING/TRIGGER_MODE_LIMIT_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TRIGGER_MODE_LIMIT_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TRIGGER_MODE_LIMIT_TO_STRING(TriggerModeLimit Value) {
    STRING<80> TRIGGER_MODE_LIMIT_TO_STRING = STRING<80>();
    switch (Value) {
        case TriggerModeLimit::INVALID: {
            TRIGGER_MODE_LIMIT_TO_STRING = StrReplace("INVALID ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeLimit::JOINT_CURRENT: {
            TRIGGER_MODE_LIMIT_TO_STRING = StrReplace("JOINT_CURRENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeLimit::FORCE: {
            TRIGGER_MODE_LIMIT_TO_STRING = StrReplace("FORCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeLimit::FOLLOWING_ERROR: {
            TRIGGER_MODE_LIMIT_TO_STRING = StrReplace("FOLLOWING_ERROR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeLimit::TEMPERATURE: {
            TRIGGER_MODE_LIMIT_TO_STRING = StrReplace("TEMPERATURE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TRIGGER_MODE_LIMIT_TO_STRING = CONCAT("TRIGGER_MODE_LIMIT_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TRIGGER_MODE_LIMIT_TO_STRING;
}

}  // namespace srci
