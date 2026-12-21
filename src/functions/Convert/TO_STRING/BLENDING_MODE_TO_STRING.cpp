// SRCI Robot Library - C++ client: BLENDING_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/BLENDING_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/BLENDING_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> BLENDING_MODE_TO_STRING(BlendingMode Value) {
    STRING<80> BLENDING_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case BlendingMode::EXACT_STOP: {
            BLENDING_MODE_TO_STRING = StrReplace("EXACT_STOP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case BlendingMode::DEFINED_VELOCITY: {
            BLENDING_MODE_TO_STRING = StrReplace("DEFINED_VELOCITY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case BlendingMode::CORNER_DISTANCE: {
            BLENDING_MODE_TO_STRING = StrReplace("CORNER_DISTANCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case BlendingMode::MAX_CORNER_DEVIATION: {
            BLENDING_MODE_TO_STRING = StrReplace("MAX_CORNER_DEVIATION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case BlendingMode::CORNER_DISTANCE_2R: {
            BLENDING_MODE_TO_STRING = StrReplace("CORNER_DISTANCE_2R ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case BlendingMode::RAMP_OVERLAP: {
            BLENDING_MODE_TO_STRING = StrReplace("RAMP_OVERLAP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case BlendingMode::CORNER_DISTANCE_1R: {
            BLENDING_MODE_TO_STRING = StrReplace("CORNER_DISTANCE_1R ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            BLENDING_MODE_TO_STRING = CONCAT("BLENDING_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return BLENDING_MODE_TO_STRING;
}

}  // namespace srci
