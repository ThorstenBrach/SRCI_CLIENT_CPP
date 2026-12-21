// SRCI Robot Library - C++ client: ERROR_REACTION_TO_STRING (ST source: Functions/Convert/TO_STRING/ERROR_REACTION_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/ERROR_REACTION_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> ERROR_REACTION_TO_STRING(ErrorReaction Value) {
    STRING<80> ERROR_REACTION_TO_STRING = STRING<80>();
    switch (Value) {
        case ErrorReaction::ABORT_AND_MOVE: {
            ERROR_REACTION_TO_STRING = StrReplace("ABORT_AND_MOVE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorReaction::ABORT: {
            ERROR_REACTION_TO_STRING = StrReplace("ABORT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorReaction::NO_REACTION: {
            ERROR_REACTION_TO_STRING = StrReplace("NO_REACTION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            ERROR_REACTION_TO_STRING = CONCAT("ERROR_REACTION_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return ERROR_REACTION_TO_STRING;
}

}  // namespace srci
