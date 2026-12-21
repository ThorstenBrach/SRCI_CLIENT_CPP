// SRCI Robot Library - C++ client: LOGON_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/LOGON_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/LOGON_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> LOGON_MODE_TO_STRING(LogonMode Value) {
    STRING<80> LOGON_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case LogonMode::PASSWORD_ONLY: {
            LOGON_MODE_TO_STRING = StrReplace("PASSWORD_ONLY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LogonMode::USERNAME_AND_PASSWORD: {
            LOGON_MODE_TO_STRING = StrReplace("USERNAME_AND_PASSWORD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case LogonMode::LEVEL_ID_AND_PASSWORD: {
            LOGON_MODE_TO_STRING = StrReplace("LEVEL_ID_AND_PASSWORD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            LOGON_MODE_TO_STRING = CONCAT("LOGON_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return LOGON_MODE_TO_STRING;
}

}  // namespace srci
