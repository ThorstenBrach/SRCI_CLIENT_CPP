// SRCI Robot Library - C++ client: LIMIT_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/LIMIT_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/LIMIT_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> LIMIT_MODE_TO_STRING(LimitMode Value) {
    STRING<80> LIMIT_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case LimitMode::LIMIT_DEFINED: {
            LIMIT_MODE_TO_STRING = StrReplace("LIMIT_DEFINED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LimitMode::NO_LIMIT_DEFINED: {
            LIMIT_MODE_TO_STRING = StrReplace("NO_LIMIT_DEFINED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            LIMIT_MODE_TO_STRING = CONCAT("LIMIT_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return LIMIT_MODE_TO_STRING;
}

}  // namespace srci
