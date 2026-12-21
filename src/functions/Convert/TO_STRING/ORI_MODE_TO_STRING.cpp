// SRCI Robot Library - C++ client: ORI_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/ORI_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/ORI_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> ORI_MODE_TO_STRING(OriMode Value) {
    STRING<80> ORI_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case OriMode::LINEAR_INTERPOLATED: {
            ORI_MODE_TO_STRING = StrReplace("LINEAR_INTERPOLATED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OriMode::JOINT_INTERPOLATED: {
            ORI_MODE_TO_STRING = StrReplace("JOINT_INTERPOLATED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OriMode::FIX: {
            ORI_MODE_TO_STRING = StrReplace("FIX ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case OriMode::PATH: {
            ORI_MODE_TO_STRING = StrReplace("PATH ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            ORI_MODE_TO_STRING = CONCAT("ORI_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return ORI_MODE_TO_STRING;
}

}  // namespace srci
