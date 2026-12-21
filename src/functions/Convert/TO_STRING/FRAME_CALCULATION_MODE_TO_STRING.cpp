// SRCI Robot Library - C++ client: FRAME_CALCULATION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/FRAME_CALCULATION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/FRAME_CALCULATION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> FRAME_CALCULATION_MODE_TO_STRING(FrameCalculationMode Value) {
    STRING<80> FRAME_CALCULATION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case FrameCalculationMode::THREE_POINT_METHOD: {
            FRAME_CALCULATION_MODE_TO_STRING = StrReplace("THREE_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case FrameCalculationMode::FOUR_POINT_METHOD: {
            FRAME_CALCULATION_MODE_TO_STRING = StrReplace("FOUR_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case FrameCalculationMode::ONE_POINT_METHOD: {
            FRAME_CALCULATION_MODE_TO_STRING = StrReplace("ONE_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            FRAME_CALCULATION_MODE_TO_STRING = CONCAT("FRAME_CALCULATION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return FRAME_CALCULATION_MODE_TO_STRING;
}

}  // namespace srci
