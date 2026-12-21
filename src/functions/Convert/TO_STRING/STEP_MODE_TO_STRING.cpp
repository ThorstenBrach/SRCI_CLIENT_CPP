// SRCI Robot Library - C++ client: STEP_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/STEP_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/STEP_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> STEP_MODE_TO_STRING(StepMode Value) {
    STRING<80> STEP_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case StepMode::DEACTIVATE: {
            STEP_MODE_TO_STRING = StrReplace("DEACTIVATE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case StepMode::BLENDING: {
            STEP_MODE_TO_STRING = StrReplace("BLENDING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case StepMode::EXACT_STOP: {
            STEP_MODE_TO_STRING = StrReplace("EXACT_STOP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            STEP_MODE_TO_STRING = CONCAT("STEP_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return STEP_MODE_TO_STRING;
}

}  // namespace srci
