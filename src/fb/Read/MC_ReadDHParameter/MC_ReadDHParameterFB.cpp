// SRCI Robot Library - C++ client: MC_ReadDHParameterFB (ST source: POUs/Read/MC_ReadDHParameter/MC_ReadDHParameterFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Read/MC_ReadDHParameter/MC_ReadDHParameterFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"

namespace srci {

void MC_ReadDHParameterFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_ReadDHParameterFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 6, BYTE> Payload = ARRAY<1, 6, BYTE>();
    // Null Byte array
    ARRAY<1, 6, BYTE> Null = ARRAY<1, 6, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 6, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(ReadDHParameterSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 6, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 6, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_ReadDHParameterFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.ReadDHParameter;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_ReadDHParameterFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(ReadDHParameterParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(ReadDHParameterParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_ReadDHParameterFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.ModifiedConvention valid ?
    if ((ParCmd.ModifiedConvention != false) && (ParCmd.ModifiedConvention != true)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ModifiedConvention = {1}", BOOL_TO_STRING(ParCmd.ModifiedConvention));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_ReadDHParameterFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::ReadDHParameter;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.ModifiedConvention = _parCmd.ModifiedConvention;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ModifiedConvention
        CreateCommandPayload.AddBool(_command.ModifiedConvention);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_ReadDHParameterFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ModifiedConvention
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ModifiedConvention = {1}", BOOL_TO_STRING(_command.ModifiedConvention));
}

BOOL MC_ReadDHParameterFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ReadDHParameterFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_ReadDHParameterFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadDHParameterOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.DHParameter = _response.DHParameter;
    }
}

DINT MC_ReadDHParameterFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    RobotLibraryBaseExecuteFB::OnExecRun(AxesGroup);

    switch (_stepCmd) {

        case 0: {
            if (_execute_R.Q && (!Error)) {
                // Check function is supported and parameter are valid ?
                if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadDHParameterOutCmd)));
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

void MC_ReadDHParameterFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_ReadDHParameterFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // internal index for loops
    DINT _idx = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(ReadDHParameterRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DHParameter.Alpha
            _response.DHParameter.Alpha[_idx] = ResponseData.GetReal();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DHParameter.A
            _response.DHParameter.A[_idx] = ResponseData.GetReal();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DHParameter.D
            _response.DHParameter.D[_idx] = ResponseData.GetReal();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DHParameter.Theta
            _response.DHParameter.Theta[_idx] = ResponseData.GetReal();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check payload remaining ?
        if (ResponseData.IsPayloadRemaining()) {
            // Get Response.DHParameter.JointZeroPosition
            _response.DHParameter.JointZeroPosition[_idx] = ResponseData.GetReal();
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // PositiveJointDirection[0..6] are the bits 0..6 of one byte (spec table)
    if (ResponseData.IsPayloadRemaining()) {
        _directionBits = ResponseData.GetByte();
        for (_idx = 0; _idx <= 6; ++_idx) {
            _response.DHParameter.PositiveJointDirection[_idx] = (SHR(static_cast<BYTE>(_directionBits), _idx) & 1) == 1;
        }
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_ReadDHParameterFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // internal index for loops
    DINT _idx = 0;
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Create log entry for DHParameter.Alpha[{x}]
    for (_idx = 0; _idx <= 6; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // create log entry for Response.DHParameter.Aplpha
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DHParameter.Alpha[{2}] = {1}", REAL_TO_STRING(_response.DHParameter.Alpha[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for DHParameter.A[{x}]
    for (_idx = 0; _idx <= 6; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // create log entry for Response.DHParameter.A
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DHParameter.A[{2}] = {1}", REAL_TO_STRING(_response.DHParameter.A[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for DHParameter.D[{x}]
    for (_idx = 0; _idx <= 6; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // create log entry for Response.DHParameter.D
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DHParameter.D[{2}] = {1}", REAL_TO_STRING(_response.DHParameter.D[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for DHParameter.Theta[{x}]
    for (_idx = 0; _idx <= 6; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // create log entry for Response.DHParameter.Theta
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DHParameter.Theta[{2}] = {1}", REAL_TO_STRING(_response.DHParameter.Theta[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for DHParameter.JointZeroPosition[{x}]
    for (_idx = 0; _idx <= 6; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // create log entry for Response.DHParameter.JointZeroPosition
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DHParameter.JointZeroPosition[{2}] = {1}", REAL_TO_STRING(_response.DHParameter.JointZeroPosition[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for DHParameter.PositiveJointDirection[{x}]
    for (_idx = 0; _idx <= 6; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // create log entry for Response.DHParameter.PositiveJointDircetion
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DHParameter.PositiveJointDirection[{2}] = {1}", BOOL_TO_STRING(_response.DHParameter.PositiveJointDirection[_idx]), INT_TO_STRING(_idx));
    }
}

DINT MC_ReadDHParameterFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    return Reset;
}

}  // namespace srci
