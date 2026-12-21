// SRCI Robot Library - C++ client: CIRC_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/CIRC_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/CIRC_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> CIRC_MODE_TO_STRING(CircMode Value) {
    STRING<80> CIRC_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case CircMode::BORDER: {
            CIRC_MODE_TO_STRING = StrReplace("BORDER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CircMode::CENTER: {
            CIRC_MODE_TO_STRING = StrReplace("CENTER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CircMode::CENTER_WITH_ANGLE: {
            CIRC_MODE_TO_STRING = StrReplace("CENTER_WITH_ANGLE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CircMode::RADIUS: {
            CIRC_MODE_TO_STRING = StrReplace("RADIUS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            CIRC_MODE_TO_STRING = CONCAT("CIRC_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return CIRC_MODE_TO_STRING;
}

}  // namespace srci
