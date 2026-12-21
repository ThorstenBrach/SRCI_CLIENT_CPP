// SRCI Robot Library - C++ client: RETURN_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/RETURN_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/RETURN_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> RETURN_MODE_TO_STRING(ReturnMode Value) {
    STRING<80> RETURN_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ReturnMode::INTERRUPT_POSITION: {
            RETURN_MODE_TO_STRING = StrReplace("INTERRUPT_POSITION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReturnMode::END_POSITION: {
            RETURN_MODE_TO_STRING = StrReplace("END_POSITION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            RETURN_MODE_TO_STRING = CONCAT("RETURN_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return RETURN_MODE_TO_STRING;
}

}  // namespace srci
