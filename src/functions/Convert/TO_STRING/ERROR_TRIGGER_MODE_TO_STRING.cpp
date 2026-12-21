// SRCI Robot Library - C++ client: ERROR_TRIGGER_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/ERROR_TRIGGER_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/ERROR_TRIGGER_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> ERROR_TRIGGER_MODE_TO_STRING(ErrorTriggerMode Value) {
    STRING<80> ERROR_TRIGGER_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ErrorTriggerMode::ANY_COMMAND: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("ANY_COMMAND ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::GENERAL_COMMANDS: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("GENERAL_COMMANDS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::ADMINISTRATIVE_COMMANDS: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("ADMINISTRATIVE_COMMANDS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::MOVE_COMMANDS: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("MOVE_COMMANDS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::PERIPHERY_COMMANDS: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("PERIPHERY_COMMANDS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::EXTENDED_COMMANDS: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("EXTENDED_COMMANDS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::SPECIFIC_COMMAND_OR_RI_MESSAGE: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("SPECIFIC_COMMAND_OR_RI_MESSAGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::SPECIFIC_RC_OR_RA_MESSAGE_CODE: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("SPECIFIC_RC_OR_RA_MESSAGE_CODE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::ANY_RI_MESSAGE_CODE: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("ANY_RI_MESSAGE_CODE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ErrorTriggerMode::ANY_RC_OR_RA_MESSAGE_CODE: {
            ERROR_TRIGGER_MODE_TO_STRING = StrReplace("ANY_RC_OR_RA_MESSAGE_CODE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            ERROR_TRIGGER_MODE_TO_STRING = CONCAT("ERROR_TRIGGER_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return ERROR_TRIGGER_MODE_TO_STRING;
}

}  // namespace srci
