// SRCI Robot Library - C++ client: JOG_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/JOG_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/JOG_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> JOG_MODE_TO_STRING(JogMode Value) {
    STRING<80> JOG_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case JogMode::JOG_FRAME: {
            JOG_MODE_TO_STRING = StrReplace("JOG_FRAME ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case JogMode::JOG_TOOL: {
            JOG_MODE_TO_STRING = StrReplace("JOG_TOOL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case JogMode::JOG_AXES: {
            JOG_MODE_TO_STRING = StrReplace("JOG_AXES ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            JOG_MODE_TO_STRING = CONCAT("JOG_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return JOG_MODE_TO_STRING;
}

}  // namespace srci
