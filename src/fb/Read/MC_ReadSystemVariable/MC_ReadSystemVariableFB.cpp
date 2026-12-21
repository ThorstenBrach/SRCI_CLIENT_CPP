// SRCI Robot Library - C++ client: MC_ReadSystemVariableFB (ST source: POUs/Read/MC_ReadSystemVariable/MC_ReadSystemVariableFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Read/MC_ReadSystemVariable/MC_ReadSystemVariableFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/PROCESSING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"

namespace srci {

void MC_ReadSystemVariableFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_ReadSystemVariableFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 36, BYTE> Payload = ARRAY<1, 36, BYTE>();
    // Null Byte array
    ARRAY<1, 36, BYTE> Null = ARRAY<1, 36, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 36, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(ReadSystemVariableSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 36, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 36, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;

    // payload order differs from the structure layout -> always add the parameter
    CheckAddParameter = true;
    return CheckAddParameter;
}

BOOL MC_ReadSystemVariableFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.ReadSystemVariable;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_ReadSystemVariableFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(ReadSystemVariableParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(ReadSystemVariableParCmd))) != RobotLibraryConstants::OK;

    // check parameter valid ?
    _parameterValid = this->CheckParameterValid(AxesGroup);

    if ((_parameterChanged && _parameterValid) || _parameterUpdateInternal) {
        // Create log entry for parameter changed event
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "NotifyParameterChanged Event {1}", "");

        // reset internal flag for send parameter update
        _parameterUpdateInternal = false;
        // update internal copy of parameters
        _parCmd = ParCmd;
        // inc parameter sequence
        _command.ParSeq = static_cast<BYTE>(_command.ParSeq + 1);
        // update command data
        CommandData = this->CreateCommandPayload(AxesGroup);  // ( Access via reference to rCommandFB in ACR )
        // notify active command register
        AxesGroup.Acyclic.ActiveCommandRegister.set_NotifyParameterChanged(_uniqueID);
        // Reset Valid output of the FB
        Valid = false;
        // Reset parameter accepted flag
        ParameterAccepted = false;
    }
    return CheckParameterChanged;
}

BOOL MC_ReadSystemVariableFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.ProcessingMode defined ?
    // the values between CONTINUOUS and DEACTIVATE are not defined either
    if (((ProcessingMode < ::srci::ProcessingMode::BUFFERED) || (ProcessingMode > ::srci::ProcessingMode::TRIGGER_MULTIPLE)) || ((ProcessingMode > ::srci::ProcessingMode::CONTINUOUS) && (ProcessingMode < ::srci::ProcessingMode::DEACTIVATE))) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_DEFINED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }

    // Check ProcessingMode valid ?
    if ((((((((ProcessingMode != ::srci::ProcessingMode::BUFFERED) && (ProcessingMode != ::srci::ProcessingMode::ABORTING)) && (ProcessingMode != ::srci::ProcessingMode::PARALLEL)) && (ProcessingMode != ::srci::ProcessingMode::CONTINUOUS)) && (ProcessingMode != ::srci::ProcessingMode::DEACTIVATE)) && (ProcessingMode != ::srci::ProcessingMode::TRIGGER_ONCE)) && (ProcessingMode != ::srci::ProcessingMode::TRIGGER_CONTINUOUS)) && (ProcessingMode != ::srci::ProcessingMode::TRIGGER_MULTIPLE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }

    // Check SequenceFlag valid ?
    if (((SequenceFlag != ::srci::SequenceFlag::NO_SEQUENCE) && (SequenceFlag != ::srci::SequenceFlag::PRIMARY_SEQUENCE)) && (SequenceFlag != ::srci::SequenceFlag::SECONDARY_SEQUENCE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1}", SEQUENCE_FLAG_TO_STRING(SequenceFlag));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check ParCmd.ParameterID valid ?
        if ((ParCmd.ParameterID[_idx] < 0) || (ParCmd.ParameterID[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ParameterID[{2}] = {1}", INT_TO_STRING(ParCmd.ParameterID[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    // Check ParCmd.RCParameter
    // -> no plausibility check for boolean
    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check ParCmd.SubParameterID valid ?
        if ((ParCmd.SubParameterID[_idx] < 0) || (ParCmd.SubParameterID[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SubParameterID[{2}] = {1}", INT_TO_STRING(ParCmd.SubParameterID[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    // Check ParCmd.ListenerID valid ?
    if ((ParCmd.ListenerID < 0) || (ParCmd.ListenerID > 127)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_LISTENERID_MUST_BE_POSITIVE), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ListenerID = {1}", INT_TO_STRING(ParCmd.ListenerID));
        return CheckParameterValid;
    }

    // trigger IDs and SequenceFlag (table 7-1, 5.5.12.4, e.g. table 6-496)
    if ((CheckParameterValid && (ProcessingMode >= ::srci::ProcessingMode::TRIGGER_BUFFERED)) && (ParCmd.ListenerID == 0)) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_LISTENERID_MUST_BE_GREATER_THAN_ZERO), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ListenerID = 0 with ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }
    if (((CheckParameterValid && (ProcessingMode != ::srci::ProcessingMode::DEACTIVATE)) && (!(ProcessingMode >= ::srci::ProcessingMode::TRIGGER_BUFFERED))) && (ParCmd.ListenerID > 0)) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_LISTENERID_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ListenerID <> 0 with ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }
    // not for DEACTIVATE (it is sent with the SequenceFlag of the command it ends)
    if ((CheckParameterValid && (ProcessingMode != ::srci::ProcessingMode::DEACTIVATE)) && (((((ProcessingMode == ::srci::ProcessingMode::BUFFERED) || (ProcessingMode == ::srci::ProcessingMode::ABORTING)) || (ProcessingMode == ::srci::ProcessingMode::TRIGGER_BUFFERED)) || (ProcessingMode == ::srci::ProcessingMode::TRIGGER_ABORTING)) == (SequenceFlag == ::srci::SequenceFlag::NO_SEQUENCE))) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_INVALID_IN_PROC_MODE), true);
        // Create log entry
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1} with ProcessingMode = {2}", SEQUENCE_FLAG_TO_STRING(SequenceFlag), PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_ReadSystemVariableFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // internal index for loops
    DINT _idx = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::ReadSystemVariable;
    // ExecutionMode from ProcessingMode (and SequenceFlag), spec table 5-77
    switch (ProcessingMode) {
        case ::srci::ProcessingMode::BUFFERED:
        case ::srci::ProcessingMode::TRIGGER_BUFFERED: {
            if (SequenceFlag == ::srci::SequenceFlag::SECONDARY_SEQUENCE) {
                _command.ExecMode = ExecutionMode::SEQUENCE_SECONDARY;
            } else {
                _command.ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
            }
            break;
        }
        case ::srci::ProcessingMode::ABORTING:
        case ::srci::ProcessingMode::TRIGGER_ABORTING: {
            if (SequenceFlag == ::srci::SequenceFlag::SECONDARY_SEQUENCE) {
                _command.ExecMode = ExecutionMode::SEQUENCE_ABORT_OTHERS_SECONDARY;
            } else {
                _command.ExecMode = ExecutionMode::SEQUENCE_ABORT_OTHERS_PRIMARY;
            }
            break;
        }
        case ::srci::ProcessingMode::PARALLEL:
        case ::srci::ProcessingMode::TRIGGER_ONCE: {
            _command.ExecMode = ExecutionMode::PARALLEL;
            break;
        }
        case ::srci::ProcessingMode::CONTINUOUS:
        case ::srci::ProcessingMode::TRIGGER_CONTINUOUS: {
            _command.ExecMode = ExecutionMode::CONTINUOUS;
            break;
        }
        case ::srci::ProcessingMode::TRIGGER_MULTIPLE: {
            _command.ExecMode = ExecutionMode::TRIGGER_MULTIPLE;
            break;
        }
        case ::srci::ProcessingMode::DEACTIVATE: {
            _command.ExecMode = ExecutionMode::STOP_PARALLEL_CONTINUOUS_TRIGGER;
            break;
        }
        default: {
            // undefined ProcessingMode -> error, not sent
            _command.ExecMode = ExecMode;
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_DEFINED), true);
            // Create log entry
            this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
            this->OnUpdateStateFlags(CmdMessageState::ERROR);
            break;
        }
    }
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.EmitterID[0] = 0;
    _command.EmitterID[1] = 0;
    _command.EmitterID[2] = 0;
    _command.EmitterID[3] = 0;
    _command.Reserve = 0;
    _command.ListenerID = _parCmd.ListenerID;
    _command.ParameterID = _parCmd.ParameterID;
    _command.SubParameterID = _parCmd.SubParameterID;
    _command.RCParameter = _parCmd.RCParameter;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.EmitterID[x]
            CreateCommandPayload.AddSint(_command.EmitterID[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ListenerID
        CreateCommandPayload.AddSint(_command.ListenerID);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Reserve
        CreateCommandPayload.AddByte(_command.Reserve);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.ParameterID[_idx]
            CreateCommandPayload.AddUint(_command.ParameterID[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.SubParameterID[_idx]
            CreateCommandPayload.AddUsint(_command.SubParameterID[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.RCParameter
        CreateCommandPayload.AddBool(_command.RCParameter);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_ReadSystemVariableFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // internal index for loops
    DINT _idx = 0;
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Create log entry for EmitterID[x]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.EmitterID
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EmitterID[{2}] = {1}", INT_TO_STRING(_command.EmitterID[_idx]), INT_TO_STRING(_idx));
    }

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ListenerID
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ListenerID = {1}", INT_TO_STRING(_command.ListenerID));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Reserve = {1}", INT_TO_STRING(_command.Reserve));

    // Create log entry for ParameterID[x]
    for (_idx = 0; _idx <= 7; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.ParameterID
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ParameterID[{2}] = {1}", INT_TO_STRING(_command.ParameterID[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for SubParameterID[x]
    for (_idx = 0; _idx <= 7; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.SubParameterID
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SubParameterID[{2}] = {1}", INT_TO_STRING(_command.SubParameterID[_idx]), INT_TO_STRING(_idx));
    }

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RCParameter
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.RCParameter = {1}", BOOL_TO_STRING(_command.RCParameter));
}

BOOL MC_ReadSystemVariableFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ReadSystemVariableFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    ProcessingMode = ::srci::ProcessingMode::PARALLEL;
    SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    return FB_init;
}

void MC_ReadSystemVariableFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadSystemVariableOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.OriginID = _response.OriginID;
        OutCmd.InvocationCounter = _response.InvocationCounter;
        OutCmd.DataType = _response.DataType;
        OutCmd.Data_0 = _response.Data_0;
        OutCmd.Data_1 = _response.Data_1;
        OutCmd.Data_2 = _response.Data_2;
        OutCmd.Data_3 = _response.Data_3;
        OutCmd.Data_4 = _response.Data_4;
        OutCmd.Data_5 = _response.Data_5;
        OutCmd.Data_6 = _response.Data_6;
        OutCmd.Data_7 = _response.Data_7;
    }
}

DINT MC_ReadSystemVariableFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    // execution context of the command for the check in the base (spec 5.5.12)
    _ctxUsed = true;
    _ctxActualProcessingMode = ProcessingMode;
    _ctxActualSequenceFlag = SequenceFlag;
    RobotLibraryBaseExecuteFB::OnExecRun(AxesGroup);

    switch (_stepCmd) {

        case 0: {
            if (_execute_R.Q && (!Error)) {
                // Check function is supported and parameter are valid ?
                if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadSystemVariableOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // init parameter sequence
                    _command.ParSeq = 1;
                    // create command data
                    CommandData = this->CreateCommandPayload(AxesGroup);
                    // Add command to active command register
                    _uniqueID = AxesGroup.Acyclic.ActiveCommandRegister.AddCmd(this);
                    // set timeout
                    SetTimeout(_timeoutCmd, &_timerCmd);
                    // inc step counter
                    _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                }
            }
            break;
        }

        case 1: {
            // ProcessingMode DEACTIVATE + new rising edge of Execute while the command runs
            // (continuous / triggered): the same command again with execution mode Stop, the RC ends it with DONE
            if (_executeRestart_R.Q && (ProcessingMode == ::srci::ProcessingMode::DEACTIVATE)) {
                // inc parameter sequence
                _command.ParSeq = static_cast<BYTE>(_command.ParSeq + 1);
                // update command data (execution mode Stop)
                CommandData = this->CreateCommandPayload(AxesGroup);
                // notify active command register
                AxesGroup.Acyclic.ActiveCommandRegister.set_NotifyParameterChanged(_uniqueID);
            }
            // Wait for responce received
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;
                // update state flags
                this->OnUpdateStateFlags(_response.State);
                // update state flags
                this->OnApplyOutCmd(_response.State);

                // Done, Aborted or Error ?
                if (_response.State >= CmdMessageState::DONE) {
                    // set timeout
                    SetTimeout(_timeoutCmd, &_timerCmd);
                    // inc step counter
                    _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                }
            }
            break;
        }

        case 2: {
            if (!Execute) {
                this->Reset();
            }
            break;
        }
        default: {
            // invalid step
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP), true);
            break;
        }
    }

    // Reset FB
    if (!Execute) {
        this->Reset();
    }
    return OnExecRun;
}

void MC_ReadSystemVariableFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags
    CommandAborted = false;
    CommandInterrupted = false;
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
            CommandBuffered = true;
            ParameterAccepted = true;
            break;
        }
        // Buffered in planner for future execution
        case CmdMessageState::BUFFERED_IN_PLANNER: {
            CommandBuffered = true;
            ParameterAccepted = true;
            break;
        }
        // Currently active and in progress
        case CmdMessageState::ACTIVE: {
            break;
        }
        // Interrupted and awaiting continuation
        case CmdMessageState::INTERRUPTED: {
            CommandInterrupted = true;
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
            CommandAborted = true;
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

    // output data are valid while the command is active (continuous) or done
    Valid = (State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE);
}

DINT MC_ReadSystemVariableFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // internal index for loops
    DINT _idx = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(ReadSystemVariableRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.InvocationCounter
        _response.InvocationCounter = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Reserve
        _response.Reserve = ResponseData.GetSint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.OriginID
        _response.OriginID = ResponseData.GetInt();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.DataType[_idx] = ResponseData.GetUsint();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_0[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_1[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_2[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_3[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_4[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_5[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_6[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DataType[_idx]
            _response.Data_7[_idx] = ResponseData.GetByte();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_ReadSystemVariableFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // internal index for loops
    DINT _idx = 0;
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for InvocationCounter
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.InvocationCounter = {1}", INT_TO_STRING(_response.InvocationCounter));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Reserve = {1}", INT_TO_STRING(_response.Reserve));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for OriginID
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.OriginID = {1}", INT_TO_STRING(_response.OriginID));

    // Create log entry for DataType
    for (_idx = 0; _idx <= 7; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log messag for Response.DataType
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataType[{2}] = {1}", INT_TO_STRING(_response.DataType[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_0
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Responde.Data_0
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_0[{2}] = {1}", INT_TO_STRING(_response.Data_0[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_1
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Respnose.Data_1
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_1[{2}] = {1}", INT_TO_STRING(_response.Data_1[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_2
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Respnose.Data_2
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_2[{2}] = {1}", INT_TO_STRING(_response.Data_2[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_3
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Respnose.Data_3
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_3[{2}] = {1}", INT_TO_STRING(_response.Data_3[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_4
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Respnose.Data_4
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_4[{2}] = {1}", INT_TO_STRING(_response.Data_4[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_5
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Respnose.Data_5
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_5[{2}] = {1}", INT_TO_STRING(_response.Data_5[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_6
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Respnose.Data_6
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_6[{2}] = {1}", INT_TO_STRING(_response.Data_6[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_7
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Respnose.Data_7
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Data_7[{2}] = {1}", INT_TO_STRING(_response.Data_7[_idx]), INT_TO_STRING(_idx));
    }
}

DINT MC_ReadSystemVariableFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    Valid = false;
    CommandBuffered = false;
    CommandAborted = false;
    CommandInterrupted = false;
    ParameterAccepted = false;
    return Reset;
}

}  // namespace srci
