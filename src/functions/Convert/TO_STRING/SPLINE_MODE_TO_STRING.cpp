// SRCI Robot Library - C++ client: SPLINE_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/SPLINE_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SPLINE_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SPLINE_MODE_TO_STRING(SplineMode Value) {
    STRING<80> SPLINE_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case SplineMode::DISCRETE_POINTS: {
            SPLINE_MODE_TO_STRING = StrReplace("DISCRETE_POINTS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SplineMode::BEZIER_SPLINE: {
            SPLINE_MODE_TO_STRING = StrReplace("BEZIER_SPLINE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SplineMode::B_SPLINES: {
            SPLINE_MODE_TO_STRING = StrReplace("B_SPLINES ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SplineMode::CUBIC_HERMITE_SPLINE: {
            SPLINE_MODE_TO_STRING = StrReplace("CUBIC_HERMITE_SPLINE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SplineMode::C_SPLINES: {
            SPLINE_MODE_TO_STRING = StrReplace("C_SPLINES ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SPLINE_MODE_TO_STRING = CONCAT("SPLINE_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SPLINE_MODE_TO_STRING;
}

}  // namespace srci
