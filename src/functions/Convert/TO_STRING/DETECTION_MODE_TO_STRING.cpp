// SRCI Robot Library - C++ client: DETECTION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/DETECTION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/DETECTION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> DETECTION_MODE_TO_STRING(DetectionMode Value) {
    STRING<80> DETECTION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case DetectionMode::TORQUE: {
            DETECTION_MODE_TO_STRING = StrReplace("TORQUE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DetectionMode::FORCE: {
            DETECTION_MODE_TO_STRING = StrReplace("FORCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DetectionMode::ELECTRICAL_CURRENT: {
            DETECTION_MODE_TO_STRING = StrReplace("ELECTRICAL_CURRENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DetectionMode::FOLLOWING_ERROR: {
            DETECTION_MODE_TO_STRING = StrReplace("FOLLOWING_ERROR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            DETECTION_MODE_TO_STRING = CONCAT("DETECTION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return DETECTION_MODE_TO_STRING;
}

}  // namespace srci
