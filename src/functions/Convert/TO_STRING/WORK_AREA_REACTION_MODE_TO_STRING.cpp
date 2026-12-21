// SRCI Robot Library - C++ client: WORK_AREA_REACTION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/WORK_AREA_REACTION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/WORK_AREA_REACTION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> WORK_AREA_REACTION_MODE_TO_STRING(WorkAreaReactionMode Value) {
    STRING<80> WORK_AREA_REACTION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case WorkAreaReactionMode::NO_REACTION: {
            WORK_AREA_REACTION_MODE_TO_STRING = StrReplace("NO_REACTION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case WorkAreaReactionMode::ABORT: {
            WORK_AREA_REACTION_MODE_TO_STRING = StrReplace("ABORT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case WorkAreaReactionMode::INTERRUPT: {
            WORK_AREA_REACTION_MODE_TO_STRING = StrReplace("INTERRUPT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            WORK_AREA_REACTION_MODE_TO_STRING = CONCAT("WORK_AREA_REACTION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return WORK_AREA_REACTION_MODE_TO_STRING;
}

}  // namespace srci
