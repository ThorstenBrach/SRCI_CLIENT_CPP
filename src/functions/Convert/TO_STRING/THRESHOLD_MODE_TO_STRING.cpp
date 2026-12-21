// SRCI Robot Library - C++ client: THRESHOLD_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/THRESHOLD_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/THRESHOLD_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> THRESHOLD_MODE_TO_STRING(ThresholdMode Value) {
    STRING<80> THRESHOLD_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ThresholdMode::AUTOMATIC: {
            THRESHOLD_MODE_TO_STRING = StrReplace("AUTOMATIC ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ThresholdMode::MANUAL: {
            THRESHOLD_MODE_TO_STRING = StrReplace("MANUAL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            THRESHOLD_MODE_TO_STRING = CONCAT("THRESHOLD_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return THRESHOLD_MODE_TO_STRING;
}

}  // namespace srci
