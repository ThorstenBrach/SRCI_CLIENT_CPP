// SRCI Robot Library - C++ client: RESISTANT_FORCE_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/RESISTANT_FORCE_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/RESISTANT_FORCE_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> RESISTANT_FORCE_MODE_TO_STRING(ResistanceForceMode Value) {
    STRING<80> RESISTANT_FORCE_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ResistanceForceMode::RESISTANCE_FORCE_TCP: {
            RESISTANT_FORCE_MODE_TO_STRING = StrReplace("RESISTANCE_FORCE_TCP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ResistanceForceMode::RESISTANCE_FORCE_AXIS: {
            RESISTANT_FORCE_MODE_TO_STRING = StrReplace("RESISTANCE_FORCE_AXIS ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            RESISTANT_FORCE_MODE_TO_STRING = CONCAT("RESISTANT_FORCE_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return RESISTANT_FORCE_MODE_TO_STRING;
}

}  // namespace srci
