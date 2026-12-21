// SRCI Robot Library - C++ client: OPERATION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/OPERATION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/OPERATION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> OPERATION_MODE_TO_STRING(OperationMode Value) {
    STRING<80> OPERATION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case OperationMode::T1_LOCAL: {
            OPERATION_MODE_TO_STRING = StrReplace("T1_LOCAL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OperationMode::T2_LOCAL: {
            OPERATION_MODE_TO_STRING = StrReplace("T2_LOCAL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OperationMode::AUTO: {
            OPERATION_MODE_TO_STRING = StrReplace("AUTO ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OperationMode::AUTO_EXT: {
            OPERATION_MODE_TO_STRING = StrReplace("AUTO_EXT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OperationMode::T1_EXT: {
            OPERATION_MODE_TO_STRING = StrReplace("T1_EXT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OperationMode::T2_EXT: {
            OPERATION_MODE_TO_STRING = StrReplace("T2_EXT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            OPERATION_MODE_TO_STRING = CONCAT("OPERATION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return OPERATION_MODE_TO_STRING;
}

}  // namespace srci
