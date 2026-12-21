// SRCI Robot Library - C++ client: WORD_TO_STRING_BIN (ST source: Functions/Convert/TO_STRING/WORD_TO_STRING_BIN.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/WORD_TO_STRING_BIN.hpp"

namespace srci {

STRING<80> WORD_TO_STRING_BIN(WORD Value) {
    STRING<80> WORD_TO_STRING_BIN = STRING<80>();
    WORD_TO_STRING_BIN = "2#";

    if (bit(Value, 15)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 14)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 13)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 12)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1_");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0_");
    }

    if (bit(Value, 11)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 10)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 9)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 8)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1_");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0_");
    }

    if (bit(Value, 7)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 6)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 5)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 4)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1_");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0_");
    }

    if (bit(Value, 3)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 2)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 1)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    if (bit(Value, 0)) {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "1");
    } else {
        WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, "0");
    }

    WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, " (");
    WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, INT_TO_STRING(Value));
    WORD_TO_STRING_BIN = CONCAT(WORD_TO_STRING_BIN, ")");
    return WORD_TO_STRING_BIN;
}

}  // namespace srci
