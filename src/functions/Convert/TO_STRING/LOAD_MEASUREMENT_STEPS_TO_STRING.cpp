// SRCI Robot Library - C++ client: LOAD_MEASUREMENT_STEPS_TO_STRING (ST source: Functions/Convert/TO_STRING/LOAD_MEASUREMENT_STEPS_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/LOAD_MEASUREMENT_STEPS_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> LOAD_MEASUREMENT_STEPS_TO_STRING(LoadMeasurementSteps Value) {
    STRING<80> LOAD_MEASUREMENT_STEPS_TO_STRING = STRING<80>();
    switch (Value) {
        case LoadMeasurementSteps::RESET: {
            LOAD_MEASUREMENT_STEPS_TO_STRING = StrReplace("RESET ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementSteps::FIRST_POSITION: {
            LOAD_MEASUREMENT_STEPS_TO_STRING = StrReplace("FIRST_POSITION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementSteps::SECOND_POSITION: {
            LOAD_MEASUREMENT_STEPS_TO_STRING = StrReplace("SECOND_POSITION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementSteps::THIRD_POSITION: {
            LOAD_MEASUREMENT_STEPS_TO_STRING = StrReplace("THIRD_POSITION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementSteps::FOURTH_POSITION: {
            LOAD_MEASUREMENT_STEPS_TO_STRING = StrReplace("FOURTH_POSITION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LoadMeasurementSteps::LOAD_CALCULATION: {
            LOAD_MEASUREMENT_STEPS_TO_STRING = StrReplace("LOAD_CALCULATION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            LOAD_MEASUREMENT_STEPS_TO_STRING = CONCAT("LOAD_MEASUREMENT_STEPS_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return LOAD_MEASUREMENT_STEPS_TO_STRING;
}

}  // namespace srci
