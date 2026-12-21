// SRCI Robot Library - C++ client: SYNC_TIME_TO_STRING (ST source: Functions/Convert/TO_STRING/SYNC_TIME_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SYNC_TIME_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SYNC_TIME_TO_STRING(SyncTime Value) {
    STRING<80> SYNC_TIME_TO_STRING = STRING<80>();
    switch (Value) {
        case SyncTime::DURING_START_UP: {
            SYNC_TIME_TO_STRING = StrReplace("DURING_START_UP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncTime::AFTER_START_UP: {
            SYNC_TIME_TO_STRING = StrReplace("AFTER_START_UP ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SYNC_TIME_TO_STRING = CONCAT("SYNC_TIME_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SYNC_TIME_TO_STRING;
}

}  // namespace srci
