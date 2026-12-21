// SRCI Robot Library - C++ client: TELEGRAM_CONTROL_TO_STRING (ST source: Functions/Convert/TO_STRING/TELEGRAM_CONTROL_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TELEGRAM_CONTROL_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TELEGRAM_CONTROL_TO_STRING(ControlHalfByte Control) {
    STRING<80> TELEGRAM_CONTROL_TO_STRING = STRING<80>();
    switch (Control) {
        case ControlHalfByte::NONE: {
            TELEGRAM_CONTROL_TO_STRING = StrReplace("NONE ({0})", "{0}", INT_TO_STRING(to_int(Control)));
            break;
        }
        case ControlHalfByte::INITIALIZE: {
            TELEGRAM_CONTROL_TO_STRING = StrReplace("INITIALIZE ({0})", "{0}", INT_TO_STRING(to_int(Control)));
            break;
        }
        case ControlHalfByte::RESUME: {
            TELEGRAM_CONTROL_TO_STRING = StrReplace("RESUME ({0})", "{0}", INT_TO_STRING(to_int(Control)));
            break;
        }
        case ControlHalfByte::RESET: {
            TELEGRAM_CONTROL_TO_STRING = StrReplace("RESET ({0})", "{0}", INT_TO_STRING(to_int(Control)));
            break;
        }
        case ControlHalfByte::ACK_ERROR: {
            TELEGRAM_CONTROL_TO_STRING = StrReplace("ACK_ERROR ({0})", "{0}", INT_TO_STRING(to_int(Control)));
            break;
        }
        case ControlHalfByte::CLIENT_ERROR: {
            TELEGRAM_CONTROL_TO_STRING = StrReplace("CLIENT_ERROR ({0})", "{0}", INT_TO_STRING(to_int(Control)));
            break;
        }
        default: {
            TELEGRAM_CONTROL_TO_STRING = CONCAT("TelegramControlToString-Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Control)));
            break;
        }
    }
    return TELEGRAM_CONTROL_TO_STRING;
}

}  // namespace srci
