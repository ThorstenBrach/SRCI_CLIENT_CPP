// SRCI Robot Library - C++ client: MC_BrakeTestFB (ST source: POUs/Additional/MC_BrakeTest/MC_BrakeTestFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_BrakeTest/MC_BrakeTestFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/ABORTING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/EXTERNAL_AXES_FLAGS_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ROBOT_AXES_FLAGS_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"

namespace srci {

void MC_BrakeTestFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_BrakeTestFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 7, BYTE> Payload = ARRAY<1, 7, BYTE>();
    // Null Byte array
    ARRAY<1, 7, BYTE> Null = ARRAY<1, 7, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 7, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(BrakeTestSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 7, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 7, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_BrakeTestFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.BrakeTest;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_BrakeTestFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(BrakeTestParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(BrakeTestParCmd))) != RobotLibraryConstants::OK;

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
    }
    return CheckParameterChanged;
}

BOOL MC_BrakeTestFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;

    // Check ParCmd.SequenceFlag valid ?
    if ((SequenceFlag != ::srci::SequenceFlag::PRIMARY_SEQUENCE) && (SequenceFlag != ::srci::SequenceFlag::SECONDARY_SEQUENCE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1}", SEQUENCE_FLAG_TO_STRING(SequenceFlag));
        return CheckParameterValid;
    }

    // Check AbortingMode valid ?
    if ((AbortingMode != ::srci::AbortingMode::BUFFER) && (AbortingMode != ::srci::AbortingMode::ABORT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_ABORTINGMODE_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter AbortingMode = {1}", ABORTING_MODE_TO_STRING(AbortingMode));
        return CheckParameterValid;
    }

    // Check RobotAxesActive valid ?
    if ((((((ParCmd.RobotAxesActive.AxisJ1 && (!AxesGroup.State.RobotData.AxisJointUsed.J1)) || (ParCmd.RobotAxesActive.AxisJ2 && (!AxesGroup.State.RobotData.AxisJointUsed.J2))) || (ParCmd.RobotAxesActive.AxisJ3 && (!AxesGroup.State.RobotData.AxisJointUsed.J3))) || (ParCmd.RobotAxesActive.AxisJ4 && (!AxesGroup.State.RobotData.AxisJointUsed.J4))) || (ParCmd.RobotAxesActive.AxisJ5 && (!AxesGroup.State.RobotData.AxisJointUsed.J5))) || (ParCmd.RobotAxesActive.AxisJ6 && (!AxesGroup.State.RobotData.AxisJointUsed.J6))) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RobotAxesActive = {1}", ROBOT_AXES_FLAGS_TO_STRING(ParCmd.RobotAxesActive));
        return CheckParameterValid;
    }

    // Check ExternalAxesActive valid ?
    if ((((((ParCmd.ExternalAxesActive.AxisE1 && (!AxesGroup.State.RobotData.AxisExternalUsed.E1)) || (ParCmd.ExternalAxesActive.AxisE2 && (!AxesGroup.State.RobotData.AxisExternalUsed.E2))) || (ParCmd.ExternalAxesActive.AxisE3 && (!AxesGroup.State.RobotData.AxisExternalUsed.E3))) || (ParCmd.ExternalAxesActive.AxisE4 && (!AxesGroup.State.RobotData.AxisExternalUsed.E4))) || (ParCmd.ExternalAxesActive.AxisE5 && (!AxesGroup.State.RobotData.AxisExternalUsed.E5))) || (ParCmd.ExternalAxesActive.AxisE6 && (!AxesGroup.State.RobotData.AxisExternalUsed.E6))) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExternalAxesActive = {1}", EXTERNAL_AXES_FLAGS_TO_STRING(ParCmd.ExternalAxesActive));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_BrakeTestFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::BrakeTest;
    // ExecutionMode from AbortingMode and SequenceFlag (spec table 5-77)
    if (SequenceFlag == ::srci::SequenceFlag::SECONDARY_SEQUENCE) {
        if (AbortingMode == ::srci::AbortingMode::ABORT) {
            _command.ExecMode = ExecutionMode::SEQUENCE_ABORT_OTHERS_SECONDARY;
        } else {
            _command.ExecMode = ExecutionMode::SEQUENCE_SECONDARY;
        }
    } else {
        if (AbortingMode == ::srci::AbortingMode::ABORT) {
            _command.ExecMode = ExecutionMode::SEQUENCE_ABORT_OTHERS_PRIMARY;
        } else {
            _command.ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
        }
    }
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 0, _parCmd.RobotAxesActive.Bit00);
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 1, _parCmd.RobotAxesActive.AxisJ1);
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 2, _parCmd.RobotAxesActive.AxisJ2);
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 3, _parCmd.RobotAxesActive.AxisJ3);
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 4, _parCmd.RobotAxesActive.AxisJ4);
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 5, _parCmd.RobotAxesActive.AxisJ5);
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 6, _parCmd.RobotAxesActive.AxisJ6);
    _command.RobotAxesActive = set_bit(_command.RobotAxesActive, 7, _parCmd.RobotAxesActive.Bit07);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 0, _parCmd.ExternalAxesActive.Bit00);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 1, _parCmd.ExternalAxesActive.AxisE1);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 2, _parCmd.ExternalAxesActive.AxisE2);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 3, _parCmd.ExternalAxesActive.AxisE3);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 4, _parCmd.ExternalAxesActive.AxisE4);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 5, _parCmd.ExternalAxesActive.AxisE5);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 6, _parCmd.ExternalAxesActive.AxisE6);
    _command.ExternalAxesActive = set_bit(_command.ExternalAxesActive, 7, _parCmd.ExternalAxesActive.Bit07);

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EmitterID[0]
        CreateCommandPayload.AddByte(_command.RobotAxesActive);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EmitterID[1]
        CreateCommandPayload.AddByte(_command.ExternalAxesActive);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_BrakeTestFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RobotAxesActive
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.RobotAxesActive = {1}", BYTE_TO_STRING_BIN(_command.RobotAxesActive));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ExternalAxesActive
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ExternalAxesActive = {1}", BYTE_TO_STRING_BIN(_command.ExternalAxesActive));
}

BOOL MC_BrakeTestFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_BrakeTestFB");

    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    Priority = PriorityLevel::NORMAL;
    SequenceFlag = ::srci::SequenceFlag::PRIMARY_SEQUENCE;
    return FB_init;
}

void MC_BrakeTestFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(BrakeTestOutCmd)));
    }

    if (State == CmdMessageState::DONE) {
        // Update results
        OutCmd.RobotAxesStatus.Bit00 = bit(_response.RobotAxesStatus, 0);
        OutCmd.RobotAxesStatus.AxisJ1 = bit(_response.RobotAxesStatus, 1);
        OutCmd.RobotAxesStatus.AxisJ2 = bit(_response.RobotAxesStatus, 2);
        OutCmd.RobotAxesStatus.AxisJ3 = bit(_response.RobotAxesStatus, 3);
        OutCmd.RobotAxesStatus.AxisJ4 = bit(_response.RobotAxesStatus, 4);
        OutCmd.RobotAxesStatus.AxisJ5 = bit(_response.RobotAxesStatus, 5);
        OutCmd.RobotAxesStatus.AxisJ6 = bit(_response.RobotAxesStatus, 6);
        OutCmd.RobotAxesStatus.Bit07 = bit(_response.RobotAxesStatus, 7);

        OutCmd.RobotAxesWarning.Bit00 = bit(_response.RobotAxesWarning, 0);
        OutCmd.RobotAxesWarning.AxisJ1 = bit(_response.RobotAxesWarning, 1);
        OutCmd.RobotAxesWarning.AxisJ2 = bit(_response.RobotAxesWarning, 2);
        OutCmd.RobotAxesWarning.AxisJ3 = bit(_response.RobotAxesWarning, 3);
        OutCmd.RobotAxesWarning.AxisJ4 = bit(_response.RobotAxesWarning, 4);
        OutCmd.RobotAxesWarning.AxisJ5 = bit(_response.RobotAxesWarning, 5);
        OutCmd.RobotAxesWarning.AxisJ6 = bit(_response.RobotAxesWarning, 6);
        OutCmd.RobotAxesWarning.Bit07 = bit(_response.RobotAxesWarning, 7);

        OutCmd.ExternalAxesStatus.Bit00 = bit(_response.ExternalAxesStatus, 0);
        OutCmd.ExternalAxesStatus.AxisE1 = bit(_response.ExternalAxesStatus, 1);
        OutCmd.ExternalAxesStatus.AxisE2 = bit(_response.ExternalAxesStatus, 2);
        OutCmd.ExternalAxesStatus.AxisE3 = bit(_response.ExternalAxesStatus, 3);
        OutCmd.ExternalAxesStatus.AxisE4 = bit(_response.ExternalAxesStatus, 4);
        OutCmd.ExternalAxesStatus.AxisE5 = bit(_response.ExternalAxesStatus, 5);
        OutCmd.ExternalAxesStatus.AxisE6 = bit(_response.ExternalAxesStatus, 6);
        OutCmd.ExternalAxesStatus.Bit07 = bit(_response.ExternalAxesStatus, 7);

        OutCmd.ExternalAxesWarning.Bit00 = bit(_response.ExternalAxesWarning, 0);
        OutCmd.ExternalAxesWarning.AxisE1 = bit(_response.ExternalAxesWarning, 1);
        OutCmd.ExternalAxesWarning.AxisE2 = bit(_response.ExternalAxesWarning, 2);
        OutCmd.ExternalAxesWarning.AxisE3 = bit(_response.ExternalAxesWarning, 3);
        OutCmd.ExternalAxesWarning.AxisE4 = bit(_response.ExternalAxesWarning, 4);
        OutCmd.ExternalAxesWarning.AxisE5 = bit(_response.ExternalAxesWarning, 5);
        OutCmd.ExternalAxesWarning.AxisE6 = bit(_response.ExternalAxesWarning, 6);
        OutCmd.ExternalAxesWarning.Bit07 = bit(_response.ExternalAxesWarning, 7);
    }
}

DINT MC_BrakeTestFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    // execution context of the command for the check in the base (spec 5.5.12)
    _ctxUsed = true;
    _ctxActualProcessingMode = ProcessingMode::BUFFERED;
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(BrakeTestOutCmd)));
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

void MC_BrakeTestFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags
    Active = false;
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
            break;
        }
        // Buffered in planner for future execution
        case CmdMessageState::BUFFERED_IN_PLANNER: {
            CommandBuffered = true;
            break;
        }
        // Currently active and in progress
        case CmdMessageState::ACTIVE: {
            Active = true;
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
}

DINT MC_BrakeTestFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(BrakeTestRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get RobotAxesStatus
        _response.RobotAxesStatus = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get ExternalAxesStatus
        _response.ExternalAxesStatus = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get RobotAxesWarning
        _response.RobotAxesWarning = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get ExternalAxesWarning
        _response.ExternalAxesWarning = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_BrakeTestFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RobotAxesStatus
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RobotAxesStatus = {1}", BYTE_TO_STRING_BIN(_response.RobotAxesStatus));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ExternalAxesStatus
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ExternalAxesStatus = {1}", BYTE_TO_STRING_BIN(_response.ExternalAxesStatus));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RobotAxesWarning
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RobotAxesWarning = {1}", BYTE_TO_STRING_BIN(_response.RobotAxesWarning));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ExternalAxesWarning
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ExternalAxesWarning = {1}", BYTE_TO_STRING_BIN(_response.ExternalAxesWarning));
}

DINT MC_BrakeTestFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    Active = false;
    CommandBuffered = false;
    CommandAborted = false;
    CommandInterrupted = false;
    return Reset;
}

}  // namespace srci
