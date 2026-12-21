// SRCI Robot Library - C++ client: CONNECTION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/CONNECTION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/CONNECTION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> CONNECTION_MODE_TO_STRING(ConnectionMode Value) {
    STRING<80> CONNECTION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ConnectionMode::RC_CONNECTED: {
            CONNECTION_MODE_TO_STRING = StrReplace("RC_CONNECTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ConnectionMode::PLC_CONNECTED: {
            CONNECTION_MODE_TO_STRING = StrReplace("PLC_CONNECTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            CONNECTION_MODE_TO_STRING = CONCAT("CONNECTION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return CONNECTION_MODE_TO_STRING;
}

}  // namespace srci
