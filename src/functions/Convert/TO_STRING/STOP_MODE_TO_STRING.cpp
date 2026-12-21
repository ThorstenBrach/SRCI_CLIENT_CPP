// SRCI Robot Library - C++ client: STOP_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/STOP_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/STOP_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> STOP_MODE_TO_STRING(StopMode Value) {
    STRING<80> STOP_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case StopMode::STOP_ALL_SUBPROGRAMS: {
            STOP_MODE_TO_STRING = StrReplace("STOP_ALL_SUBPROGRAMS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case StopMode::STOP_INSTANCE_ID: {
            STOP_MODE_TO_STRING = StrReplace("STOP_INSTANCE_ID ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case StopMode::STOP_JOB_ID: {
            STOP_MODE_TO_STRING = StrReplace("STOP_JOB_ID ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            STOP_MODE_TO_STRING = CONCAT("STOP_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return STOP_MODE_TO_STRING;
}

}  // namespace srci
