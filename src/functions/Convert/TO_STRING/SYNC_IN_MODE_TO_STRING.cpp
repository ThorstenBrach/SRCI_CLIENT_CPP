// SRCI Robot Library - C++ client: SYNC_IN_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/SYNC_IN_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SYNC_IN_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SYNC_IN_MODE_TO_STRING(SyncInMode Value) {
    STRING<80> SYNC_IN_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case SyncInMode::IN_SYNC_IN_ZONE: {
            SYNC_IN_MODE_TO_STRING = StrReplace("IN_SYNC_IN_ZONE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncInMode::AFTER_DISTANCE: {
            SYNC_IN_MODE_TO_STRING = StrReplace("AFTER_DISTANCE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncInMode::AFTER_TIME: {
            SYNC_IN_MODE_TO_STRING = StrReplace("AFTER_TIME ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncInMode::IMMEDIATELY: {
            SYNC_IN_MODE_TO_STRING = StrReplace("IMMEDIATELY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SYNC_IN_MODE_TO_STRING = CONCAT("SYNC_IN_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SYNC_IN_MODE_TO_STRING;
}

}  // namespace srci
