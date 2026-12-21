// SRCI Robot Library - C++ client: INTERPOLATION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/INTERPOLATION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/INTERPOLATION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> INTERPOLATION_MODE_TO_STRING(InterpolationMode Value) {
    STRING<80> INTERPOLATION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case InterpolationMode::Linear_interpolation: {
            INTERPOLATION_MODE_TO_STRING = StrReplace("LINEAR_INTERPOLATION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case InterpolationMode::Direct_interpolation: {
            INTERPOLATION_MODE_TO_STRING = StrReplace("DIRECT_INTERPOLATION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            INTERPOLATION_MODE_TO_STRING = CONCAT("INTERPOLATION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return INTERPOLATION_MODE_TO_STRING;
}

}  // namespace srci
