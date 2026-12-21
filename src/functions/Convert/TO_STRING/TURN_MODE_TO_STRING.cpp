// SRCI Robot Library - C++ client: TURN_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/TURN_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TURN_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TURN_MODE_TO_STRING(TurnMode Value) {
    STRING<80> TURN_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case TurnMode::USE_TURN_NUMBER: {
            TURN_MODE_TO_STRING = StrReplace("USE_TURN_NUMBER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TurnMode::SAME: {
            TURN_MODE_TO_STRING = StrReplace("SAME ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TurnMode::FREE: {
            TURN_MODE_TO_STRING = StrReplace("FREE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TURN_MODE_TO_STRING = CONCAT("TURN_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TURN_MODE_TO_STRING;
}

}  // namespace srci
