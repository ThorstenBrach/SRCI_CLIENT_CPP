// SRCI Robot Library - C++ client: JOG_CONTROL_TO_STRING (ST source: Functions/Convert/TO_STRING/JOG_CONTROL_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/JOG_CONTROL_TO_STRING.hpp"

namespace srci {

STRING<80> JOG_CONTROL_TO_STRING(const JogControl& Value) {
    STRING<80> JOG_CONTROL_TO_STRING = STRING<80>();
    JOG_CONTROL_TO_STRING = "2#";

    if (Value.E6_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E6_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E5_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E5_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1_");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0_");
    }

    if (Value.E4_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E4_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E3_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E3_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "_");

    if (Value.E2_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E2_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E1_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.E1_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Rz_J6_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Rz_J6_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Ry_J5_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Ry_J5_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "_");

    if (Value.Rx_J4_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Rx_J4_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Z_J3_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Z_J3_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Y_J2_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.Y_J2_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.X_J1_Neg) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }

    if (Value.X_J1_Pos) {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "1");
    } else {
        JOG_CONTROL_TO_STRING = CONCAT(JOG_CONTROL_TO_STRING, "0");
    }
    return JOG_CONTROL_TO_STRING;
}

}  // namespace srci
