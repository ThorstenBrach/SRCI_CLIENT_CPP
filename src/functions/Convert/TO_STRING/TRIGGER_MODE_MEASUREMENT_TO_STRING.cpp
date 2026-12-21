// SRCI Robot Library - C++ client: TRIGGER_MODE_MEASUREMENT_TO_STRING (ST source: Functions/Convert/TO_STRING/TRIGGER_MODE_MEASUREMENT_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TRIGGER_MODE_MEASUREMENT_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TRIGGER_MODE_MEASUREMENT_TO_STRING(TriggerModeMeasurement Value) {
    STRING<80> TRIGGER_MODE_MEASUREMENT_TO_STRING = STRING<80>();
    switch (Value) {
        case TriggerModeMeasurement::NO_TRIGGER: {
            TRIGGER_MODE_MEASUREMENT_TO_STRING = StrReplace("NO_TRIGGER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeMeasurement::POSITIVE_START_NEGATIVE_STOP: {
            TRIGGER_MODE_MEASUREMENT_TO_STRING = StrReplace("POSITIVE_START_NEGATIVE_STOP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeMeasurement::POSITIVE_START_STOP: {
            TRIGGER_MODE_MEASUREMENT_TO_STRING = StrReplace("POSITIVE_START_STOP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TRIGGER_MODE_MEASUREMENT_TO_STRING = CONCAT("TRIGGER_MODE_MEASUREMENT_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TRIGGER_MODE_MEASUREMENT_TO_STRING;
}

}  // namespace srci
