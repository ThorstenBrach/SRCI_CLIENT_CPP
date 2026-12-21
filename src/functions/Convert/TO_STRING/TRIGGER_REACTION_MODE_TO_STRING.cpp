// SRCI Robot Library - C++ client: TRIGGER_REACTION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/TRIGGER_REACTION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TRIGGER_REACTION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TRIGGER_REACTION_MODE_TO_STRING(TriggerReactionMode Value) {
    STRING<80> TRIGGER_REACTION_MODE_TO_STRING = STRING<80>();
    switch (Value) {

        case TriggerReactionMode::NO_REACTION: {
            TRIGGER_REACTION_MODE_TO_STRING = StrReplace("NO_REACTION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerReactionMode::INTERRUPT: {
            TRIGGER_REACTION_MODE_TO_STRING = StrReplace("INTERRUPT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerReactionMode::GROUP_STOP: {
            TRIGGER_REACTION_MODE_TO_STRING = StrReplace("GROUP_STOP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerReactionMode::DISABLE_ROBOT: {
            TRIGGER_REACTION_MODE_TO_STRING = StrReplace("DISABLE_ROBOT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerReactionMode::STOP_ACTUAL_MOTION_COMMAND: {
            TRIGGER_REACTION_MODE_TO_STRING = StrReplace("STOP_ACTUAL_MOTION_COMMAND ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TRIGGER_REACTION_MODE_TO_STRING = CONCAT("TRIGGER_REACTION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TRIGGER_REACTION_MODE_TO_STRING;
}

}  // namespace srci
