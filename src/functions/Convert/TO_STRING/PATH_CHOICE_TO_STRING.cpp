// SRCI Robot Library - C++ client: PATH_CHOICE_TO_STRING (ST source: Functions/Convert/TO_STRING/PATH_CHOICE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/PATH_CHOICE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> PATH_CHOICE_TO_STRING(PathChoice Value) {
    STRING<80> PATH_CHOICE_TO_STRING = STRING<80>();
    switch (Value) {
        case PathChoice::CLOCKWISE: {
            PATH_CHOICE_TO_STRING = StrReplace("CLOCKWISE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case PathChoice::COUNTERCLOCKWISE: {
            PATH_CHOICE_TO_STRING = StrReplace("COUNTERCLOCKWISE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            PATH_CHOICE_TO_STRING = CONCAT("PATH_CHOICE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return PATH_CHOICE_TO_STRING;
}

}  // namespace srci
