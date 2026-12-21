// SRCI Robot Library - C++ client: PROCESSING_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/PROCESSING_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/PROCESSING_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> PROCESSING_MODE_TO_STRING(ProcessingMode Value) {
    STRING<80> PROCESSING_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ProcessingMode::BUFFERED: {
            PROCESSING_MODE_TO_STRING = StrReplace("BUFFERED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::ABORTING: {
            PROCESSING_MODE_TO_STRING = StrReplace("ABORTING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::PARALLEL: {
            PROCESSING_MODE_TO_STRING = StrReplace("PARALLEL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::CONTINUOUS: {
            PROCESSING_MODE_TO_STRING = StrReplace("CONTINUOUS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::DEACTIVATE: {
            PROCESSING_MODE_TO_STRING = StrReplace("DEACTIVATE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::TRIGGER_BUFFERED: {
            PROCESSING_MODE_TO_STRING = StrReplace("TRIGGER_BUFFERED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::TRIGGER_ABORTING: {
            PROCESSING_MODE_TO_STRING = StrReplace("TRIGGER_ABORTING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::TRIGGER_ONCE: {
            PROCESSING_MODE_TO_STRING = StrReplace("TRIGGER_ONCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::TRIGGER_CONTINUOUS: {
            PROCESSING_MODE_TO_STRING = StrReplace("TRIGGER_CONTINUOUS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ProcessingMode::TRIGGER_MULTIPLE: {
            PROCESSING_MODE_TO_STRING = StrReplace("TRIGGER_MULTIPLE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            PROCESSING_MODE_TO_STRING = CONCAT("PROCESSING_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return PROCESSING_MODE_TO_STRING;
}

}  // namespace srci
