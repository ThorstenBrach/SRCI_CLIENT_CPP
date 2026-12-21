// SRCI Robot Library - C++ client: FRAGMENT_ACTION_TO_STRING (ST source: Functions/Convert/TO_STRING/FRAGMENT_ACTION_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/FRAGMENT_ACTION_TO_STRING.hpp"

namespace srci {

STRING<80> FRAGMENT_ACTION_TO_STRING(BYTE FragmentAction) {
    STRING<80> FRAGMENT_ACTION_TO_STRING = STRING<80>();
    if (bit(FragmentAction, 0)) {
        FRAGMENT_ACTION_TO_STRING = CONCAT(FRAGMENT_ACTION_TO_STRING, " Complete (Bit 0)");
    }

    if (bit(FragmentAction, 1)) {
        FRAGMENT_ACTION_TO_STRING = CONCAT(FRAGMENT_ACTION_TO_STRING, " Reset (Bit 1)");
    }

    if (bit(FragmentAction, 2)) {
        FRAGMENT_ACTION_TO_STRING = CONCAT(FRAGMENT_ACTION_TO_STRING, " Clear (Bit 2)");
    }
    return FRAGMENT_ACTION_TO_STRING;
}

}  // namespace srci
