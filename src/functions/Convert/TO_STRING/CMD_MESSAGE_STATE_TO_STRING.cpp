// SRCI Robot Library - C++ client: CMD_MESSAGE_STATE_TO_STRING (ST source: Functions/Convert/TO_STRING/CMD_MESSAGE_STATE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/CMD_MESSAGE_STATE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> CMD_MESSAGE_STATE_TO_STRING(CmdMessageState Value) {
    STRING<80> CMD_MESSAGE_STATE_TO_STRING = STRING<80>();
    switch (Value) {
        case CmdMessageState::EMPTY: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("EMPTY ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::CREATED: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("CREATED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::BUFFERED: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("BUFFERED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::BUFFERED_IN_PLANNER: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("BUFFERED_IN_PLANNER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::ACTIVE: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("ACTIVE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::INTERRUPTED: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("INTERRUPTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::ABORT_REQUEST: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("ABORT_REQUEST ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::DONE: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("DONE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::ABORTED: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("ABORTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CmdMessageState::ERROR: {
            CMD_MESSAGE_STATE_TO_STRING = StrReplace("ERROR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            CMD_MESSAGE_STATE_TO_STRING = CONCAT("CMD_MESSAGE_STATE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return CMD_MESSAGE_STATE_TO_STRING;
}

}  // namespace srci
