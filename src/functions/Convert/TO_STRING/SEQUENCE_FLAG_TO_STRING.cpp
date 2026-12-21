// SRCI Robot Library - C++ client: SEQUENCE_FLAG_TO_STRING (ST source: Functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SEQUENCE_FLAG_TO_STRING(SequenceFlag Value) {
    STRING<80> SEQUENCE_FLAG_TO_STRING = STRING<80>();
    switch (Value) {
        case SequenceFlag::NO_SEQUENCE: {
            SEQUENCE_FLAG_TO_STRING = StrReplace("NO_SEQUENCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SequenceFlag::PRIMARY_SEQUENCE: {
            SEQUENCE_FLAG_TO_STRING = StrReplace("PRIMARY_SEQUENCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SequenceFlag::SECONDARY_SEQUENCE: {
            SEQUENCE_FLAG_TO_STRING = StrReplace("SECONDARY_SEQUENCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SEQUENCE_FLAG_TO_STRING = CONCAT("SEQUENCE_FLAG_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SEQUENCE_FLAG_TO_STRING;
}

}  // namespace srci
