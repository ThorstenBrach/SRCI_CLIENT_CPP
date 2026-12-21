// SRCI Robot Library - C++ client: TRIGGER_CONDITION_TO_STRING (ST source: Functions/Convert/TO_STRING/TRIGGER_CONDITION_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TRIGGER_CONDITION_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TRIGGER_CONDITION_TO_STRING(TriggerCondition Value) {
    STRING<80> TRIGGER_CONDITION_TO_STRING = STRING<80>();
    switch (Value) {
        case TriggerCondition::TARGET_POSITION_TIME_MS: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("TARGET_POSITION_TIME_MS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::TARGET_POSITION_TCP_VELOCITY_ABSOLUTE: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("TARGET_POSITION_TCP_VELOCITY_ABSOLUTE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::TARGET_POSITION_TCP_VELOCITY_PERCENT: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("TARGET_POSITION_TCP_VELOCITY_PERCENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::TARGET_POSITION_DISTANCE_ABSOLUTE: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("TARGET_POSITION_DISTANCE_ABSOLUTE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::TARGET_POSITION_DISTANCE_PERCENT: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("TARGET_POSITION_DISTANCE_PERCENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::UNDEFINED: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("UNDEFINED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::START_POSITION_DISTANCE_PERCENT: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("START_POSITION_DISTANCE_PERCENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::START_POSITION_DISTANCE_ABSOLUTE: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("START_POSITION_DISTANCE_ABSOLUTE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::START_POSITION_TCP_VELOCITY_PERCENT: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("START_POSITION_TCP_VELOCITY_PERCENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::START_POSITION_TCP_VELOCITY_ABSOLUTE: {
            TRIGGER_CONDITION_TO_STRING = StrReplace("START_POSITION_TCP_VELOCITY_ABSOLUTE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerCondition::START_POSITION_TIME_MS: {
            // was the text of the TCP velocity
            TRIGGER_CONDITION_TO_STRING = StrReplace("START_POSITION_TIME_MS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TRIGGER_CONDITION_TO_STRING = CONCAT("TRIGGER_CONDITION_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TRIGGER_CONDITION_TO_STRING;
}

}  // namespace srci
