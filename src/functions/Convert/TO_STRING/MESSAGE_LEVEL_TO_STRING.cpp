// SRCI Robot Library - C++ client: MESSAGE_LEVEL_TO_STRING (ST source: Functions/Convert/TO_STRING/MESSAGE_LEVEL_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/MESSAGE_LEVEL_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> MESSAGE_LEVEL_TO_STRING(MessageLevel Value) {
    STRING<80> MESSAGE_LEVEL_TO_STRING = STRING<80>();
    switch (Value) {
        case MessageLevel::DEBUG: {
            MESSAGE_LEVEL_TO_STRING = StrReplace("DEBUG ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MessageLevel::INFO: {
            MESSAGE_LEVEL_TO_STRING = StrReplace("INFO ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MessageLevel::WARNING: {
            MESSAGE_LEVEL_TO_STRING = StrReplace("WARNING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case MessageLevel::ERROR: {
            MESSAGE_LEVEL_TO_STRING = StrReplace("ERROR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            MESSAGE_LEVEL_TO_STRING = CONCAT("MESSAGE_LEVEL_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return MESSAGE_LEVEL_TO_STRING;
}

}  // namespace srci
