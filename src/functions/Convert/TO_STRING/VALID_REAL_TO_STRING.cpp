// SRCI Robot Library - C++ client: VALID_REAL_TO_STRING (ST source: Functions/Convert/TO_STRING/VALID_REAL_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

STRING<80> VALID_REAL_TO_STRING(REAL Value) {
    STRING<80> VALID_REAL_TO_STRING = STRING<80>();
    if (SysDepIsValidReal(Value)) {
        VALID_REAL_TO_STRING = REAL_TO_STRING(Value);
    } else {
        VALID_REAL_TO_STRING = "NaN";
    }
    return VALID_REAL_TO_STRING;
}

}  // namespace srci
