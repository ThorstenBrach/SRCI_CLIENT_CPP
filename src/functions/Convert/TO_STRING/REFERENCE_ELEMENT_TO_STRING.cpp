// SRCI Robot Library - C++ client: REFERENCE_ELEMENT_TO_STRING (ST source: Functions/Convert/TO_STRING/REFERENCE_ELEMENT_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/REFERENCE_ELEMENT_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> REFERENCE_ELEMENT_TO_STRING(ReferenceElement Value) {
    STRING<80> REFERENCE_ELEMENT_TO_STRING = STRING<80>();
    switch (Value) {
        case ReferenceElement::NOT_USED: {
            REFERENCE_ELEMENT_TO_STRING = StrReplace("NOT_USED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReferenceElement::X_AXIS: {
            REFERENCE_ELEMENT_TO_STRING = StrReplace("X_AXIS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReferenceElement::Y_AXIS: {
            REFERENCE_ELEMENT_TO_STRING = StrReplace("Y_AXIS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReferenceElement::Z_AXIS: {
            REFERENCE_ELEMENT_TO_STRING = StrReplace("Z_AXIS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReferenceElement::XY_PLANE: {
            REFERENCE_ELEMENT_TO_STRING = StrReplace("XY_PLANE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReferenceElement::XZ_PLANE: {
            REFERENCE_ELEMENT_TO_STRING = StrReplace("XZ_PLANE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ReferenceElement::YZ_PLANE: {
            REFERENCE_ELEMENT_TO_STRING = StrReplace("YZ_PLANE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            REFERENCE_ELEMENT_TO_STRING = CONCAT("REFERENCE_ELEMENT_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return REFERENCE_ELEMENT_TO_STRING;
}

}  // namespace srci
