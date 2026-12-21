// SRCI Robot Library - C++ client: RobotLibraryBaseEnableFB (ST source: POUs/_internal/BaseFBs/RobotLibraryBaseEnableFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Common/SetTimeout.hpp"

namespace srci {

void RobotLibraryBaseEnableFB::operator()() {
    RobotLibraryBaseFB::operator()();

    // "Enabled" is reset with the falling edge of "Enable" as soon as possible
    // (spec 5.5.10 output status), also while the FB still sends the deactivation to the RC
    if (!Enable) {
        Enabled = false;
    }
}

void RobotLibraryBaseEnableFB::OnCall(::srci::AxesGroup& AxesGroup) {
    // internal return value
    DINT _retVal = 0;
    RobotLibraryBaseFB::OnCall(AxesGroup);

    // building rising and falling edges
    _enable_R.CLK = Enable;
    _enable_R();
    _enable_F.CLK = Enable;
    _enable_F();

    // Check command execution is allowed ?
    // is part of init sequence
    // is part of init sequence
    // is part of init sequence
    if (Both{Both{Both{(Enable && (!AxesGroup.State.Initialized)) && (!AxesGroup.State.Synchronized), MyType() != "MC_ExchangeConfigurationFB"}.all(), MyType() != "MC_ReadMessagesFB"}.all(), MyType() != "MC_ReadRobotDataFB"}.all()) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_COMMANDS_NOT_ENABLED), true);
        Error = true;
        Busy = false;
    }

    // On execution started
    if (_enable_R.Q) {
        // a new enable ends a pending cancel / error clear of the previous enable
        _cancel = false;
        _stepCancel = 0;
        _clearError = false;
        _stepClearError = 0;
        // an error of the previous enable that is still being cleared (falling edge, up
        // to 5 s) is cleared now - otherwise the block (start only without Error) consumes the
        // rising edge and the new enable is ignored (not sent, no Busy, no Error)
        if (Error && (ErrorID != to_int(RobotLibraryErrorIdEnum::ERR_COMMANDS_NOT_ENABLED))) {
            this->Reset();
        }
        this->OnExecStart(AxesGroup);
    }

    // On execution cancel
    if (Busy && _enable_F.Q) {
        // set cancel flag
        _cancel = true;
    }

    if (_cancel) {
        // call Cancel
        _retVal = this->OnExecCancel(AxesGroup);

        // done or error ?
        if (_retVal != RobotLibraryConstants::RUNNING) {
            // reset cancel flag
            _cancel = false;
        }
    }

    // On execution error clear
    if (Error && _enable_F.Q) {
        // set ClearError flag
        _clearError = true;
    }

    if (_clearError) {
        _retVal = this->OnExecErrorClear(AxesGroup);

        // done or error ?
        if (_retVal != RobotLibraryConstants::RUNNING) {
            // reset ClearError flag
            _clearError = false;
        }
    }
}

DINT RobotLibraryBaseEnableFB::OnExecCancel(::srci::AxesGroup& AxesGroup) {
    DINT OnExecCancel = 0;
    // internal return value
    DINT _retVal = 0;
    OnExecCancel = this->Reset();

    // Create log entry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Execution of {1} cancled ", MyType());

    // try to remove cmd
    _retVal = AxesGroup.Acyclic.ActiveCommandRegister.RemoveCmd(_uniqueID);

    if (_retVal == RobotLibraryConstants::OK) {
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "{1} successfully removed from ACR", MyType());
    } else {
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "{1} was not removed from ACR because execution was already in progress", MyType());
    }
    return OnExecCancel;
}

DINT RobotLibraryBaseEnableFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
    DINT OnExecErrorClear = 0;
    OnExecErrorClear = RobotLibraryConstants::RUNNING;

    switch (_stepClearError) {

        case 0: {
            this->Reset();
            // trigger parameter update to disable FB
            _parameterUpdateInternal = true;
            // call Check Parameter changed method to trigger the parameter update to deactivate jogging mode
            this->CheckParameterChanged(AxesGroup);
            // set timeout
            SetTimeout(_timeoutClearError, &_timerClearError);
            // inc step counter
            _stepClearError = static_cast<DINT>(LINT(_stepClearError) + 1);
            break;
        }

        case 1: {
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;
                // reset step counter
                _stepClearError = 0;
                // finished
                OnExecErrorClear = RobotLibraryConstants::OK;
            } else {
                // timeout exceeded ?
                if (CheckTimeout(&_timerClearError) == RobotLibraryConstants::OK) {
                    OnExecErrorClear = RobotLibraryConstants::HAS_ERROR;
                }
            }
            break;
        }
        default: {
            // invalid step
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP), true);
            break;
        }
    }

    // reset step counter
    if (OnExecErrorClear != RobotLibraryConstants::RUNNING) {
        _stepClearError = 0;
    }
    return OnExecErrorClear;
}

DINT RobotLibraryBaseEnableFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    return OnExecRun;
}

DINT RobotLibraryBaseEnableFB::OnExecStart(::srci::AxesGroup& AxesGroup) {
    DINT OnExecStart = 0;
    // Priority (1 = very high ... 4 = low, table 7-1)
    if (Priority < PriorityLevel::VERY_HIGH) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PRIORITY_TOO_HIGH), true);
        // Create log entry
        this->CreateLogMessage(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid input Priority: higher than VERY_HIGH");
        Error = true;
    } else if (Priority > PriorityLevel::LOW) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PRIORITY_TOO_LOW), true);
        // Create log entry
        this->CreateLogMessage(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid input Priority: lower than LOW");
        Error = true;
    }
    return OnExecStart;
}

void RobotLibraryBaseEnableFB::OnUpdateStateFlags(CmdMessageState State) {
    switch (State) {

        // No operation or process is active
        case CmdMessageState::EMPTY: {
            break;
        }
        // Created but not yet started
        case CmdMessageState::CREATED: {
            break;
        }
        // Buffered and awaiting execution
        case CmdMessageState::BUFFERED: {
            break;
        }
        // Buffered in planner for future execution
        case CmdMessageState::BUFFERED_IN_PLANNER: {
            break;
        }
        // Currently active and in progress
        case CmdMessageState::ACTIVE: {
            break;
        }
        // Interrupted and awaiting continuation
        case CmdMessageState::INTERRUPTED: {
            break;
        }
        // Requested for abort
        case CmdMessageState::ABORT_REQUEST: {
            break;
        }
        // Successfully completed
        case CmdMessageState::DONE: {
            Busy = false;
            break;
        }
        // Aborted before completion
        case CmdMessageState::ABORTED: {
            Busy = false;
            break;
        }
        // Encountered an error during execution
        case CmdMessageState::ERROR: {
            Busy = false;
            break;
        }
        default: {
            break;
        }
    }
}

DINT RobotLibraryBaseEnableFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseFB::Reset();

    Busy = false;
    Enabled = false;
    return Reset;
}

}  // namespace srci
