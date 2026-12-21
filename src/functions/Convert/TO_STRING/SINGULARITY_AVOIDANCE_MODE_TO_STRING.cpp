// SRCI Robot Library - C++ client: SINGULARITY_AVOIDANCE_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/SINGULARITY_AVOIDANCE_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SINGULARITY_AVOIDANCE_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SINGULARITY_AVOIDANCE_MODE_TO_STRING(SingularityAvoidanceMode Value) {
    STRING<80> SINGULARITY_AVOIDANCE_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case SingularityAvoidanceMode::NO_CHANGE: {
            SINGULARITY_AVOIDANCE_MODE_TO_STRING = StrReplace("NO_CHANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SingularityAvoidanceMode::LOCK_J4: {
            SINGULARITY_AVOIDANCE_MODE_TO_STRING = StrReplace("LOCK_J4 ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SingularityAvoidanceMode::TOOL_ORIENTATION: {
            SINGULARITY_AVOIDANCE_MODE_TO_STRING = StrReplace("TOOL_ORIENTATION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SINGULARITY_AVOIDANCE_MODE_TO_STRING = CONCAT("SINGULARITY_AVOIDANCE_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SINGULARITY_AVOIDANCE_MODE_TO_STRING;
}

}  // namespace srci
