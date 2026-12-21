// SRCI Robot Library - C++ client: LOG_LEVEL_TO_STRING (ST source: Functions/Convert/TO_STRING/LOG_LEVEL_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/LOG_LEVEL_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> LOG_LEVEL_TO_STRING(Severity Value) {
    STRING<80> LOG_LEVEL_TO_STRING = STRING<80>();
    switch (Value) {
        case Severity::DEACTIVATE: {
            LOG_LEVEL_TO_STRING = StrReplace("DEACTIVATE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case Severity::DEBUG: {
            LOG_LEVEL_TO_STRING = StrReplace("DEBUG ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case Severity::INFO: {
            LOG_LEVEL_TO_STRING = StrReplace("INFO ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case Severity::WARNING: {
            LOG_LEVEL_TO_STRING = StrReplace("WARNING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case Severity::ERROR: {
            LOG_LEVEL_TO_STRING = StrReplace("ERROR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case Severity::FATAL_ERROR: {
            LOG_LEVEL_TO_STRING = StrReplace("FATAL_ERROR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            LOG_LEVEL_TO_STRING = CONCAT("LOG_LEVEL_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return LOG_LEVEL_TO_STRING;
}

}  // namespace srci
