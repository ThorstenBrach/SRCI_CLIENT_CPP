// SRCI Robot Library - C++ client: AREA_TYPE_TO_STRING (ST source: Functions/Convert/TO_STRING/AREA_TYPE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/AREA_TYPE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> AREA_TYPE_TO_STRING(AreaType Value) {
    STRING<80> AREA_TYPE_TO_STRING = STRING<80>();
    switch (Value) {
        case AreaType::AXES: {
            AREA_TYPE_TO_STRING = StrReplace("AXES ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case AreaType::BOX: {
            AREA_TYPE_TO_STRING = StrReplace("BOX ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case AreaType::CYLINDER: {
            AREA_TYPE_TO_STRING = StrReplace("CYLINDER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case AreaType::SPHERE: {
            AREA_TYPE_TO_STRING = StrReplace("SPHERE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            AREA_TYPE_TO_STRING = CONCAT("AREA_TYPE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return AREA_TYPE_TO_STRING;
}

}  // namespace srci
