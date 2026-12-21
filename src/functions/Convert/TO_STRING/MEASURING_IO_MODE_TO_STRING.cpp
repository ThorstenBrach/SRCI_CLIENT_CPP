// SRCI Robot Library - C++ client: MEASURING_IO_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/MEASURING_IO_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/MEASURING_IO_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> MEASURING_IO_MODE_TO_STRING(MeasuringIoMode Value) {
    STRING<80> MEASURING_IO_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case MeasuringIoMode::MEASUREMENT_AT_NEXT_RISING_EDGE: {
            MEASURING_IO_MODE_TO_STRING = StrReplace("MEASUREMENT_AT_NEXT_RISING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MeasuringIoMode::MEASUREMENT_AT_NEXT_FALLING_EDGE: {
            MEASURING_IO_MODE_TO_STRING = StrReplace("MEASUREMENT_AT_NEXT_FALLING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MeasuringIoMode::MEASUREMENT_AT_NEXT_EDGE: {
            MEASURING_IO_MODE_TO_STRING = StrReplace("MEASUREMENT_AT_NEXT_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MeasuringIoMode::MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_RISING: {
            MEASURING_IO_MODE_TO_STRING = StrReplace("MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_RISING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MeasuringIoMode::MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_FALLING: {
            MEASURING_IO_MODE_TO_STRING = StrReplace("MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_FALLING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            MEASURING_IO_MODE_TO_STRING = CONCAT("MEASURING_IO_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return MEASURING_IO_MODE_TO_STRING;
}

}  // namespace srci
