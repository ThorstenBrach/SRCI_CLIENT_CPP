// SRCI Robot Library - C++ client: TRANSFORM_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/TRANSFORM_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TRANSFORM_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TRANSFORM_MODE_TO_STRING(TransformMode Value) {
    STRING<80> TRANSFORM_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case TransformMode::MIRROR_AT_POINT: {
            TRANSFORM_MODE_TO_STRING = StrReplace("MIRROR_AT_POINT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TransformMode::MIRROR_AT_STRAIGHT_LINE: {
            TRANSFORM_MODE_TO_STRING = StrReplace("MIRROR_AT_STRAIGHT_LINE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TransformMode::MIRROR_AT_PLANE: {
            TRANSFORM_MODE_TO_STRING = StrReplace("MIRROR_AT_PLANE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TransformMode::ROTATE_AROUND_STRAIGHT_LINE: {
            TRANSFORM_MODE_TO_STRING = StrReplace("ROTATE_AROUND_STRAIGHT_LINE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TransformMode::SHIFT_BY_VECTOR: {
            TRANSFORM_MODE_TO_STRING = StrReplace("SHIFT_BY_VECTOR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TRANSFORM_MODE_TO_STRING = CONCAT("TRANSFORM_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TRANSFORM_MODE_TO_STRING;
}

}  // namespace srci
