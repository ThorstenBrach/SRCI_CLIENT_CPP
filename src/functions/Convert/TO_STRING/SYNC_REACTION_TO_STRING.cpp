// SRCI Robot Library - C++ client: SYNC_REACTION_TO_STRING (ST source: Functions/Convert/TO_STRING/SYNC_REACTION_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SYNC_REACTION_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SYNC_REACTION_TO_STRING(SyncReaction Value) {
    STRING<80> SYNC_REACTION_TO_STRING = STRING<80>();
    switch (Value) {
        case SyncReaction::NO_REACTION: {
            SYNC_REACTION_TO_STRING = StrReplace("NO_REACTION ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncReaction::NO_AUTOMATIC_DISABLE: {
            SYNC_REACTION_TO_STRING = StrReplace("NO_AUTOMATIC_DISABLE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncReaction::INTERRUPT_WHEN_SEQUENCE_IS_EMPTY: {
            SYNC_REACTION_TO_STRING = StrReplace("INTERRUPT_WHEN_SEQUENCE_IS_EMPTY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SyncReaction::IMMEDIATE_INTERRUPT: {
            SYNC_REACTION_TO_STRING = StrReplace("IMMEDIATE_INTERRUPT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SYNC_REACTION_TO_STRING = CONCAT("SYNC_REACTION_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SYNC_REACTION_TO_STRING;
}

}  // namespace srci
