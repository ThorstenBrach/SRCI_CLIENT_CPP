// SRCI Robot Library - C++ client: MESSAGE_TYPE_TO_STRING (ST source: Functions/Convert/TO_STRING/MESSAGE_TYPE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/MESSAGE_TYPE_TO_STRING.hpp"

namespace srci {

STRING<80> MESSAGE_TYPE_TO_STRING(MessageType Value, BOOL AlignString) {
    STRING<80> MESSAGE_TYPE_TO_STRING = STRING<80>();
    if (AlignString) {
        switch (Value) {

            case MessageType::RI: {
                MESSAGE_TYPE_TO_STRING = "RI ";
                break;
            }
            case MessageType::RC: {
                MESSAGE_TYPE_TO_STRING = "RC ";
                break;
            }
            case MessageType::RA: {
                MESSAGE_TYPE_TO_STRING = "RA ";
                break;
            }
            case MessageType::CMD: {
                MESSAGE_TYPE_TO_STRING = "CMD";
                break;
            }
            default: {
                MESSAGE_TYPE_TO_STRING = "?\??";
                break;
            }
        }
    } else {
        switch (Value) {

            case MessageType::RI: {
                MESSAGE_TYPE_TO_STRING = "RI";
                break;
            }
            case MessageType::RC: {
                MESSAGE_TYPE_TO_STRING = "RC";
                break;
            }
            case MessageType::RA: {
                MESSAGE_TYPE_TO_STRING = "RA";
                break;
            }
            case MessageType::CMD: {
                MESSAGE_TYPE_TO_STRING = "CMD";
                break;
            }
            default: {
                MESSAGE_TYPE_TO_STRING = "?\??";
                break;
            }
        }
    }
    return MESSAGE_TYPE_TO_STRING;
}

}  // namespace srci
