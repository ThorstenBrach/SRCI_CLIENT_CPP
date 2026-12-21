// SRCI Robot Library - C++ client: SEVERITY_TO_STRING (ST source: Functions/Convert/TO_STRING/SEVERITY_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SEVERITY_TO_STRING.hpp"

namespace srci {

STRING<80> SEVERITY_TO_STRING(Severity Value, BOOL AlignString) {
    STRING<80> SEVERITY_TO_STRING = STRING<80>();
    if (AlignString) {
        switch (Value) {
            case Severity::DEBUG: {
                SEVERITY_TO_STRING = "DEBUG      ";
                break;
            }
            case Severity::INFO: {
                SEVERITY_TO_STRING = "INFO       ";
                break;
            }
            case Severity::WARNING: {
                SEVERITY_TO_STRING = "WARNING    ";
                break;
            }
            case Severity::ERROR: {
                SEVERITY_TO_STRING = "ERROR      ";
                break;
            }
            case Severity::FATAL_ERROR: {
                SEVERITY_TO_STRING = "FATAL_ERROR";
                break;
            }
            default: {
                SEVERITY_TO_STRING = "UNKOWN     ";
                break;
            }
        }
    } else {
        switch (Value) {
            case Severity::DEBUG: {
                SEVERITY_TO_STRING = "DEBUG";
                break;
            }
            case Severity::INFO: {
                SEVERITY_TO_STRING = "INFO";
                break;
            }
            case Severity::WARNING: {
                SEVERITY_TO_STRING = "WARNING";
                break;
            }
            case Severity::ERROR: {
                SEVERITY_TO_STRING = "ERROR";
                break;
            }
            case Severity::FATAL_ERROR: {
                SEVERITY_TO_STRING = "FATAL_ERROR";
                break;
            }
            default: {
                SEVERITY_TO_STRING = "UNKOWN";
                break;
            }
        }
    }
    return SEVERITY_TO_STRING;
}

}  // namespace srci
