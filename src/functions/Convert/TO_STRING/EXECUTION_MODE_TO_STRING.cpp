// SRCI Robot Library - C++ client: EXECUTION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/EXECUTION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/EXECUTION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> EXECUTION_MODE_TO_STRING(ExecutionMode Value) {
    STRING<80> EXECUTION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ExecutionMode::SEQUENCE_PRIMARY: {
            EXECUTION_MODE_TO_STRING = StrReplace("SEQUENCE_PRIMARY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ExecutionMode::SEQUENCE_ABORT_OTHERS_PRIMARY: {
            EXECUTION_MODE_TO_STRING = StrReplace("SEQUENCE_ABORT_OTHERS_PRIMARY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ExecutionMode::PARALLEL: {
            EXECUTION_MODE_TO_STRING = StrReplace("PARALLEL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ExecutionMode::CONTINUOUS: {
            EXECUTION_MODE_TO_STRING = StrReplace("CONTINUOUS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ExecutionMode::TRIGGER_MULTIPLE: {
            EXECUTION_MODE_TO_STRING = StrReplace("TRIGGER_MULTIPLE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ExecutionMode::SEQUENCE_SECONDARY: {
            EXECUTION_MODE_TO_STRING = StrReplace("SEQUENCE_SECONDARY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ExecutionMode::SEQUENCE_ABORT_OTHERS_SECONDARY: {
            EXECUTION_MODE_TO_STRING = StrReplace("SEQUENCE_ABORT_OTHERS_SECONDARY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ExecutionMode::STOP_PARALLEL_CONTINUOUS_TRIGGER: {
            EXECUTION_MODE_TO_STRING = StrReplace("STOP_PARALLEL_CONTINUOUS_TRIGGER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            EXECUTION_MODE_TO_STRING = CONCAT("EXECUTION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return EXECUTION_MODE_TO_STRING;
}

}  // namespace srci
