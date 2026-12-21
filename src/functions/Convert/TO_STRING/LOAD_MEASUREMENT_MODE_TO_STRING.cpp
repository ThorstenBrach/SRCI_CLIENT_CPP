// SRCI Robot Library - C++ client: LOAD_MEASUREMENT_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/LOAD_MEASUREMENT_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/LOAD_MEASUREMENT_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> LOAD_MEASUREMENT_MODE_TO_STRING(LoadMeasurementMode Value) {
    STRING<80> LOAD_MEASUREMENT_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case LoadMeasurementMode::ONE_POSITION: {
            LOAD_MEASUREMENT_MODE_TO_STRING = StrReplace("ONE_POSITION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementMode::CONFIGURATION_ANGLE: {
            LOAD_MEASUREMENT_MODE_TO_STRING = StrReplace("CONFIGURATION_ANGLE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementMode::AREA: {
            LOAD_MEASUREMENT_MODE_TO_STRING = StrReplace("AREA ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementMode::TWO_POSITIONS: {
            LOAD_MEASUREMENT_MODE_TO_STRING = StrReplace("TWO_POSITIONS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            LOAD_MEASUREMENT_MODE_TO_STRING = CONCAT("LOAD_MEASUREMENT_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return LOAD_MEASUREMENT_MODE_TO_STRING;
}

}  // namespace srci
