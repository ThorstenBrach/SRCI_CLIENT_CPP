// SRCI Robot Library - C++ client: REFERENCE_TYPE_TO_STRING (ST source: Functions/Convert/TO_STRING/REFERENCE_TYPE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/REFERENCE_TYPE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> REFERENCE_TYPE_TO_STRING(ReferenceType Value) {
    STRING<80> REFERENCE_TYPE_TO_STRING = STRING<80>();
    switch (Value) {
        case ReferenceType::TOOL: {
            REFERENCE_TYPE_TO_STRING = StrReplace("TOOL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReferenceType::FRAME: {
            REFERENCE_TYPE_TO_STRING = StrReplace("FRAME ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            REFERENCE_TYPE_TO_STRING = CONCAT("REFERENCE_TYPE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return REFERENCE_TYPE_TO_STRING;
}

}  // namespace srci
