// SRCI Robot Library - C++ client: DEFINITION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/DEFINITION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/DEFINITION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> DEFINITION_MODE_TO_STRING(DefinitionMode Value) {
    STRING<80> DEFINITION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case DefinitionMode::Center: {
            DEFINITION_MODE_TO_STRING = StrReplace("CENTER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DefinitionMode::Face: {
            DEFINITION_MODE_TO_STRING = StrReplace("FACE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            DEFINITION_MODE_TO_STRING = CONCAT("DEFINITION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return DEFINITION_MODE_TO_STRING;
}

}  // namespace srci
