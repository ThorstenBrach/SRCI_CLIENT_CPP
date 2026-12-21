// SRCI Robot Library - C++ client: BYTE_TO_STRING_BIN (ST source: Functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"

namespace srci {

STRING<80> BYTE_TO_STRING_BIN(BYTE Value) {
    STRING<80> BYTE_TO_STRING_BIN = STRING<80>();
    BYTE_TO_STRING_BIN = "2#";

    if (bit(Value, 7)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0");
    }

    if (bit(Value, 6)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0");
    }

    if (bit(Value, 5)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0");
    }

    if (bit(Value, 4)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1_");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0_");
    }

    if (bit(Value, 3)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0");
    }

    if (bit(Value, 2)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0");
    }

    if (bit(Value, 1)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0");
    }

    if (bit(Value, 0)) {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "1");
    } else {
        BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, "0");
    }

    BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, " (");
    BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, INT_TO_STRING(Value));
    BYTE_TO_STRING_BIN = CONCAT(BYTE_TO_STRING_BIN, ")");
    return BYTE_TO_STRING_BIN;
}

}  // namespace srci
