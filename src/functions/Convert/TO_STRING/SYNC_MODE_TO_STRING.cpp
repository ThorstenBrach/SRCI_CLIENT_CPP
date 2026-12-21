// SRCI Robot Library - C++ client: SYNC_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/SYNC_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SYNC_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SYNC_MODE_TO_STRING(SyncMode Value) {
    STRING<80> SYNC_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case SyncMode::NO_SYNCHRONIZATION: {
            SYNC_MODE_TO_STRING = StrReplace("NO_SYNCHRONIZATION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncMode::CLIENT_TO_SERVER: {
            SYNC_MODE_TO_STRING = StrReplace("CLIENT_TO_SERVER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncMode::SERVER_TO_CLIENT: {
            SYNC_MODE_TO_STRING = StrReplace("SERVER_TO_CLIENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncMode::AUTOMATIC: {
            SYNC_MODE_TO_STRING = StrReplace("AUTOMATIC ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SYNC_MODE_TO_STRING = CONCAT("SYNC_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SYNC_MODE_TO_STRING;
}

}  // namespace srci
