// SRCI Robot Library - C++ client: CIRC_PLANE_TO_STRING (ST source: Functions/Convert/TO_STRING/CIRC_PLANE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/CIRC_PLANE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> CIRC_PLANE_TO_STRING(CircPlane Value) {
    STRING<80> CIRC_PLANE_TO_STRING = STRING<80>();
    switch (Value) {
        case CircPlane::XZ_PLANE: {
            CIRC_PLANE_TO_STRING = StrReplace("XZ_PLANE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CircPlane::YZ_PLANE: {
            CIRC_PLANE_TO_STRING = StrReplace("YZ_PLANE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CircPlane::XY_PLANE: {
            CIRC_PLANE_TO_STRING = StrReplace("XY_PLANE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            CIRC_PLANE_TO_STRING = CONCAT("CIRC_PLANE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return CIRC_PLANE_TO_STRING;
}

}  // namespace srci
