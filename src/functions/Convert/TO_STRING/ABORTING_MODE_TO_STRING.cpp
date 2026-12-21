// SRCI Robot Library - C++ client: ABORTING_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/ABORTING_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/ABORTING_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> ABORTING_MODE_TO_STRING(AbortingMode Value) {
    STRING<80> ABORTING_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case AbortingMode::BUFFER: {
            ABORTING_MODE_TO_STRING = StrReplace("BUFFER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case AbortingMode::ABORT: {
            ABORTING_MODE_TO_STRING = StrReplace("ABORT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            ABORTING_MODE_TO_STRING = CONCAT("ABORTING_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return ABORTING_MODE_TO_STRING;
}

}  // namespace srci
