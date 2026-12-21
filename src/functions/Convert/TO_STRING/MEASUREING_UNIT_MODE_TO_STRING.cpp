// SRCI Robot Library - C++ client: MEASUREING_UNIT_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/MEASUREING_UNIT_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/MEASUREING_UNIT_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> MEASUREING_UNIT_MODE_TO_STRING(MeasuringUnitMode Value) {
    STRING<80> MEASUREING_UNIT_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case MeasuringUnitMode::VECTOR_LENGTH: {
            MEASUREING_UNIT_MODE_TO_STRING = StrReplace("VECTOR_LENGTH ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MeasuringUnitMode::SEGMENT_LENGTH: {
            MEASUREING_UNIT_MODE_TO_STRING = StrReplace("SEGMENT_LENGTH ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MeasuringUnitMode::TIME_DURATION: {
            MEASUREING_UNIT_MODE_TO_STRING = StrReplace("TIME_DURATION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            MEASUREING_UNIT_MODE_TO_STRING = CONCAT("MEASUREING_UNIT_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return MEASUREING_UNIT_MODE_TO_STRING;
}

}  // namespace srci
