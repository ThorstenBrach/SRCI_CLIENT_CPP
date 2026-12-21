// SRCI Robot Library - C++ client: TELEGRAM_STATE_TO_STRING (ST source: Functions/Convert/TO_STRING/TELEGRAM_STATE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TELEGRAM_STATE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TELEGRAM_STATE_TO_STRING(TelegramState State) {
    STRING<80> TELEGRAM_STATE_TO_STRING = STRING<80>();
    switch (State) {
        case TelegramState::UNDEFINED: {
            TELEGRAM_STATE_TO_STRING = StrReplace("UNDEFINED ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_161_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_161_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_162_INIT_LOST_UNKNOWN: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_162_INIT_LOST_UNKNOWN ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_163_TELEGRAM_LENGTH_MISMATCH: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_163_TELEGRAM_LENGTH_MISMATCH ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_164_SRCI_MAJOR_VERSION_INCOMPATIBLE: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_164_SRCI_MAJOR_VERSION_INCOMPATIBLE ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_165_LIFESIGN_TIMEOUT: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_165_LIFESIGN_TIMEOUT ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_166_CYCLIC_DATA_TOO_LARGE: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_166_CYCLIC_DATA_TOO_LARGE ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_167_INTERFACE_WAS_RESET_AFTER_INIT: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_167_INTERFACE_WAS_RESET_AFTER_INIT ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_168_TELEGRAM_SEQ_TIMEOUT: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_168_TELEGRAM_SEQ_TIMEOUT ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_169_TELEGRAM_NO_CHANGED_AFTER_INIT: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_169_TELEGRAM_NO_CHANGED_AFTER_INIT ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_170_AXESGROUP_ID_INVALID: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_170_AXESGROUP_ID_INVALID ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_171_TELEGRAM_NUMBER_INVALID: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_171_TELEGRAM_NUMBER_INVALID ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_172_TELEGRAM_NUMBER_NOT_SUPPORTED: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_172_TELEGRAM_NUMBER_NOT_SUPPORTED ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::ERROR_173_SERVER_CONNECTION_LOST: {
            TELEGRAM_STATE_TO_STRING = StrReplace("ERROR_173_SERVER_CONNECTION_LOST ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::READY_TO_RESUME: {
            TELEGRAM_STATE_TO_STRING = StrReplace("READY_TO_RESUME ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::READY_FOR_INITIALIZATION: {
            TELEGRAM_STATE_TO_STRING = StrReplace("READY_FOR_INITIALIZATION ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        case TelegramState::INITIALIZED: {
            TELEGRAM_STATE_TO_STRING = StrReplace("INITIALIZED ({0})", "{0}", INT_TO_STRING(to_int(State)));
            break;
        }
        default: {
            TELEGRAM_STATE_TO_STRING = CONCAT("TELEGRAM_STATE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(State)));
            break;
        }
    }
    return TELEGRAM_STATE_TO_STRING;
}

}  // namespace srci
