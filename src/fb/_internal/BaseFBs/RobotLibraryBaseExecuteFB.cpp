// SRCI Robot Library - C++ client: RobotLibraryBaseExecuteFB (ST source: POUs/_internal/BaseFBs/RobotLibraryBaseExecuteFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

void RobotLibraryBaseExecuteFB::operator()() {
    // a falling edge of Execute must not cancel the command (spec 5.5.x "Output
    // status"): Execute is held internally while Busy; Done/Error/CommandAborted of a command
    // whose Execute is already FALSE are shown for one cycle, then the block resets
    _executeIn = Execute;
    // rising edge of the Execute input also while Busy (Execute is held)
    _executeRestart_R.CLK = Execute;
    _executeRestart_R();
    Execute = Execute || _executeHold;
    RobotLibraryBaseFB::operator()();
    _executeHold = Busy;
    Execute = _executeIn;
}

void RobotLibraryBaseExecuteFB::OnCall(::srci::AxesGroup& AxesGroup) {
    // internal return value
    DINT _retVal = 0;
    RobotLibraryBaseFB::OnCall(AxesGroup);

    // building rising and falling edges
    _execute_R.CLK = Execute;
    _execute_R();
    _execute_F.CLK = Execute;
    _execute_F();

    // Check command execution is allowed ?
    // keep 16#8617 of a running command
    // is part of init sequence
    // is part of init sequence
    // is part of init sequence
    if (Both{Both{Both{(Execute && (!AxesGroup.State.CMDsEnabled)) && (!Error), MyType() != "MC_ExchangeConfigurationFB"}.all(), MyType() != "MC_ReadMessagesFB"}.all(), MyType() != "MC_ReadRobotDataFB"}.all()) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_COMMANDS_NOT_ENABLED), true);
        Error = true;
        Busy = false;
    }

    // On execution started
    if (_execute_R.Q) {
        this->OnExecStart(AxesGroup);
    }

    // On execution cancel
    if (Busy && _execute_F.Q) {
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
    if (Error && _execute_F.Q) {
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

DINT RobotLibraryBaseExecuteFB::OnExecCancel(::srci::AxesGroup& AxesGroup) {
    DINT OnExecCancel = 0;
    // internal return value
    DINT _retVal = 0;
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

    OnExecCancel = this->Reset();
    return OnExecCancel;
}

DINT RobotLibraryBaseExecuteFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
    DINT OnExecErrorClear = 0;
    OnExecErrorClear = this->Reset();
    return OnExecErrorClear;
}

DINT RobotLibraryBaseExecuteFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // execution context of a running command with ProcessingMode (spec 5.5.12, tables 7-1, 7-4, 7-5):
    // a change of ProcessingMode / SequenceFlag is not applied to a running command; DEACTIVATE ends it
    if ((_ctxUsed && (_uniqueID != 0U)) && (!Error)) {
        if (!_ctxStored) {
            // execution context of the started command
            _ctxProcessingMode = _ctxActualProcessingMode;
            _ctxSequenceFlag = _ctxActualSequenceFlag;
            _ctxStored = true;
            _ctxParChanged = false;
            _ctxInfoShown = false;
        } else {
            _ctxChanged = (_ctxActualProcessingMode != ProcessingMode::DEACTIVATE) && ((_ctxActualProcessingMode != _ctxProcessingMode) || (_ctxActualSequenceFlag != _ctxSequenceFlag));
            _ctxContinuous = (_ctxProcessingMode == ProcessingMode::CONTINUOUS) || (_ctxProcessingMode == ProcessingMode::TRIGGER_CONTINUOUS);
            _ctxTrigger = _ctxProcessingMode >= ProcessingMode::TRIGGER_BUFFERED;
            // a parameter of ParCmd was changed since the start or the last rising edge of Execute
            if (_parameterChanged) {
                _ctxParChanged = true;
            }

            if (_ctxContinuous || _ctxTrigger) {
                // new rising edge of Execute while the command is bound to its instance on the RC
                if (_executeRestart_R.Q && (_ctxActualProcessingMode != ProcessingMode::DEACTIVATE)) {
                    if (_ctxChanged) {
                        // execution relevant parameter changed: ProcessingMode DEACTIVATE first (table 7-4)
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_PARAM_CHANGE_NOT_POSSIBLE_DEACTIVATE_FIRST_CTX), true);
                    } else if (_ctxParChanged && _ctxTrigger) {
                        // parameter of a trigger related command changed: ProcessingMode DEACTIVATE first (table 7-4)
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_PARAM_CHANGE_NOT_POSSIBLE_DEACTIVATE_FIRST), true);
                    } else if (_ctxProcessingMode == ProcessingMode::CONTINUOUS) {
                        // executed again without a parameter change (table 7-5)
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CMD_BOUND_TO_INSTANCE_CONTINUOUS_MODE), true);
                    } else {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CMD_BOUND_TO_INSTANCE_TRIGGER_MODE), true);
                    }
                    _ctxParChanged = false;
                } else if ((_ctxChanged && _ctxContinuous) && (!_ctxInfoShown)) {
                    // execution relevant parameter changed: not applied continuously (table 7-5)
                    this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CONTINUOUS_UPDATE_NOT_POSSIBLE), true);
                    _ctxInfoShown = true;
                }
            } else if (_ctxChanged) {
                // single execution: ProcessingMode / SequenceFlag changed while the command runs (table 7-1)
                AxesGroup.Acyclic.ActiveCommandRegister.RemoveCmd(_uniqueID);
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCSEQFLAG_CHANGED), true);
                // Create log entry (the command keeps running on the RC)
                this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "ProcessingMode or SequenceFlag of {1} changed while the command was running", MyType());
                this->OnUpdateStateFlags(CmdMessageState::ERROR);
            }
        }
    } else if (_uniqueID == 0U) {
        _ctxStored = false;
    }
    return OnExecRun;
}

DINT RobotLibraryBaseExecuteFB::OnExecStart(::srci::AxesGroup& AxesGroup) {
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

void RobotLibraryBaseExecuteFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags
    Done = false;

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
            Done = true;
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
            Error = true;
            Busy = false;
            break;
        }
        default: {
            break;
        }
    }
}

DINT RobotLibraryBaseExecuteFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseFB::Reset();

    Done = false;
    Busy = false;
    return Reset;
}

}  // namespace srci
