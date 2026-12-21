// SRCI Robot Library - C++ client: MC_MeasuringInputFB (ST source: POUs/Additional/MC_MeasuringInput/MC_MeasuringInputFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_MeasuringInput/MC_MeasuringInputFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/MEASURING_IO_MODE_TO_STRING.hpp"

namespace srci {

void MC_MeasuringInputFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_MeasuringInputFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 8, BYTE> Payload = ARRAY<1, 8, BYTE>();
    // Null Byte array
    ARRAY<1, 8, BYTE> Null = ARRAY<1, 8, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 8, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(MeasuringInputSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 8, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 8, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_MeasuringInputFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.MeasuringInput;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_MeasuringInputFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(MeasuringInputParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(MeasuringInputParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_MeasuringInputFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;

    // Check ParCmd.MeasuringMode valid ?
    if (((((ParCmd.MeasuringMode != MeasuringIoMode::MEASUREMENT_AT_NEXT_RISING_EDGE) && (ParCmd.MeasuringMode != MeasuringIoMode::MEASUREMENT_AT_NEXT_FALLING_EDGE)) && (ParCmd.MeasuringMode != MeasuringIoMode::MEASUREMENT_AT_NEXT_EDGE)) && (ParCmd.MeasuringMode != MeasuringIoMode::MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_RISING)) && (ParCmd.MeasuringMode != MeasuringIoMode::MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_FALLING)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.MeasuringMode = {1}", MEASURING_IO_MODE_TO_STRING(ParCmd.MeasuringMode));
        return CheckParameterValid;
    }

    // Check ParCmd.Index valid ?
    if ((ParCmd.Index < 0) || (ParCmd.Index > 255)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Index = {1}", INT_TO_STRING(ParCmd.Index));
        return CheckParameterValid;
    }

    // Check ParCmd.BitNumber valid ?
    if ((ParCmd.BitNumber < 0) || (ParCmd.BitNumber > 255)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.BitNumber = {1}", INT_TO_STRING(ParCmd.BitNumber));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_MeasuringInputFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::MeasuringInput;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;

    _command.MeasuringMode = ParCmd.MeasuringMode;
    _command.Index = ParCmd.Index;
    _command.BitNumber = ParCmd.BitNumber;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.MeasuringMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.MeasuringMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Index
        CreateCommandPayload.AddUsint(_command.Index);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.BitNumber
        CreateCommandPayload.AddUsint(_command.BitNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_MeasuringInputFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for MeasuringMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.MeasuringMode = {1}", INT_TO_STRING(to_int(_command.MeasuringMode)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Index
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Index = {1}", INT_TO_STRING(_command.Index));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for BitNumber
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.BitNumber = {1}", INT_TO_STRING(_command.BitNumber));
}

BOOL MC_MeasuringInputFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_MeasuringInputFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_MeasuringInputFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MeasuringInputOutCmd)));
    }

    // MeasuringID already while the measurement is active (abort by ID)
    if (State == CmdMessageState::ACTIVE) {
        OutCmd.MeasuringID = _response.MeasuringID;
    }

    if (State == CmdMessageState::DONE) {
        // Update results
        OutCmd.MeasuringID = _response.MeasuringID;
        OutCmd.Measurings = _response.Measurings;
    }
}

DINT MC_MeasuringInputFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MeasuringInputOutCmd)));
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

void MC_MeasuringInputFB::OnUpdateStateFlags(CmdMessageState State) {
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

    // output CommandAborted
    CommandAborted = State == CmdMessageState::ABORTED;
}

DINT MC_MeasuringInputFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(MeasuringInputRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.MeasuringID
        _response.MeasuringID = ResponseData.GetUint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].ToolNo
        _response.Measurings[1].ToolNo = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].FrameNo
        _response.Measurings[1].FrameNo = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].ToolNo
        _response.Measurings[2].ToolNo = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].FrameNo
        _response.Measurings[2].FrameNo = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.X
        _response.Measurings[1].MeasuredCartesianPosition.X = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.Y
        _response.Measurings[1].MeasuredCartesianPosition.Y = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.Z
        _response.Measurings[1].MeasuredCartesianPosition.Z = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.Rx
        _response.Measurings[1].MeasuredCartesianPosition.Rx = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.Ry
        _response.Measurings[1].MeasuredCartesianPosition.Ry = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.Rz
        _response.Measurings[1].MeasuredCartesianPosition.Rz = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.Config
        _response.Measurings[1].MeasuredCartesianPosition.Config = ResponseData.GetArmConfig();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.TurnNumber
        _response.Measurings[1].MeasuredCartesianPosition.TurnNumber = ResponseData.GetTurnNumbers();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.E1
        _response.Measurings[1].MeasuredCartesianPosition.E1 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.J1
        _response.Measurings[1].MeasuredJointPosition.J1 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.J2
        _response.Measurings[1].MeasuredJointPosition.J2 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.J3
        _response.Measurings[1].MeasuredJointPosition.J3 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.J4
        _response.Measurings[1].MeasuredJointPosition.J4 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.J5
        _response.Measurings[1].MeasuredJointPosition.J5 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.J6
        _response.Measurings[1].MeasuredJointPosition.J6 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.E1
        _response.Measurings[1].MeasuredJointPosition.E1 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.X
        _response.Measurings[2].MeasuredCartesianPosition.X = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.Y
        _response.Measurings[2].MeasuredCartesianPosition.Y = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.Z
        _response.Measurings[2].MeasuredCartesianPosition.Z = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.Rx
        _response.Measurings[2].MeasuredCartesianPosition.Rx = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.Ry
        _response.Measurings[2].MeasuredCartesianPosition.Ry = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.Rz
        _response.Measurings[2].MeasuredCartesianPosition.Rz = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.Config
        _response.Measurings[2].MeasuredCartesianPosition.Config = ResponseData.GetArmConfig();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.TurnNumber
        _response.Measurings[2].MeasuredCartesianPosition.TurnNumber = ResponseData.GetTurnNumbers();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.E1
        _response.Measurings[2].MeasuredCartesianPosition.E1 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.J1
        _response.Measurings[2].MeasuredJointPosition.J1 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.J2
        _response.Measurings[2].MeasuredJointPosition.J2 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.J3
        _response.Measurings[2].MeasuredJointPosition.J3 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.J4
        _response.Measurings[2].MeasuredJointPosition.J4 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.J5
        _response.Measurings[2].MeasuredJointPosition.J5 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.J6
        _response.Measurings[2].MeasuredJointPosition.J6 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.E1
        _response.Measurings[2].MeasuredJointPosition.E1 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.E2
        _response.Measurings[1].MeasuredCartesianPosition.E2 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.E3
        _response.Measurings[1].MeasuredCartesianPosition.E3 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.E4
        _response.Measurings[1].MeasuredCartesianPosition.E4 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.E5
        _response.Measurings[1].MeasuredCartesianPosition.E5 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredCartesianPosition.E6
        _response.Measurings[1].MeasuredCartesianPosition.E6 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.E2
        _response.Measurings[1].MeasuredJointPosition.E2 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.E3
        _response.Measurings[1].MeasuredJointPosition.E3 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.E4
        _response.Measurings[1].MeasuredJointPosition.E4 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.E5
        _response.Measurings[1].MeasuredJointPosition.E5 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[1].MeasuredJointPosition.E6
        _response.Measurings[1].MeasuredJointPosition.E6 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.E2
        _response.Measurings[2].MeasuredCartesianPosition.E2 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.E3
        _response.Measurings[2].MeasuredCartesianPosition.E3 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.E4
        _response.Measurings[2].MeasuredCartesianPosition.E4 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.E5
        _response.Measurings[2].MeasuredCartesianPosition.E5 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredCartesianPosition.E6
        _response.Measurings[2].MeasuredCartesianPosition.E6 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.E2
        _response.Measurings[2].MeasuredJointPosition.E2 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.E3
        _response.Measurings[2].MeasuredJointPosition.E3 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.E4
        _response.Measurings[2].MeasuredJointPosition.E4 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.E5
        _response.Measurings[2].MeasuredJointPosition.E5 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Measurings[2].MeasuredJointPosition.E6
        _response.Measurings[2].MeasuredJointPosition.E6 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_MeasuringInputFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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
    // Create log entry for MeasuringID
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.MeasuringID = {1}", INT_TO_STRING(_response.MeasuringID));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for MeasuringID
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.MeasuringID = {1}", INT_TO_STRING(_response.MeasuringID));

    // Create log entry for Measurings[x]
    for (_idx = 1; _idx <= 2; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].ToolNo
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].ToolNo = {1}", INT_TO_STRING(_response.Measurings[_idx].ToolNo), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].FrameNo
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].FrameNo = {1}", INT_TO_STRING(_response.Measurings[_idx].FrameNo), INT_TO_STRING(_idx));
    }

    // Create log entry for Measurings[x]
    for (_idx = 1; _idx <= 2; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.X
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.X = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.X), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.Y
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.Y = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.Y), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.Z
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.Z = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.Z), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.Rx
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.Rx = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.Rx), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.Ry
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.Ry = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.Ry), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.Rz
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.Rz = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.Rz), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.Config
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.Config = {1}", ARM_CONFIG_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.Config), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.TurnNumber.J1Turns
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.TurnNumber.J1Turns = {1}", INT_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.TurnNumber.J1Turns), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.TurnNumber.J2Turns
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.TurnNumber.J2Turns = {1}", INT_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.TurnNumber.J2Turns), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.TurnNumber.J3Turns
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.TurnNumber.J3Turns = {1}", INT_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.TurnNumber.J3Turns), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.TurnNumber.J4Turns
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.TurnNumber.J4Turns = {1}", INT_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.TurnNumber.J4Turns), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.TurnNumber.J5Turns
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.TurnNumber.J5Turns = {1}", INT_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.TurnNumber.J5Turns), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.TurnNumber.J6Turns
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.TurnNumber.J6Turns = {1}", INT_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.TurnNumber.J6Turns), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.TurnNumber.E1Turns
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.TurnNumber.E1Turns = {1}", INT_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.TurnNumber.E1Turns), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.E1
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.E1 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.E1), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.J1
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.J1 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.J1), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.J2
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.J2 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.J2), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.J3
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.J3 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.J3), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.J4
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.J4 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.J4), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.J5
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.J5 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.J5), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.J6
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.J6 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.J6), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.E1
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.E1 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.E1), INT_TO_STRING(_idx));
    }

    // Create log entry for Measurings[x]
    for (_idx = 1; _idx <= 2; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.E2
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.E2 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.E2), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.E3
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.E3 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.E3), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.E4
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.E4 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.E4), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.E5
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.E5 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.E5), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredCartesianPosition.E6
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredCartesianPosition.E6 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredCartesianPosition.E6), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.E2
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.E2 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.E2), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.E3
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.E3 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.E3), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.E4
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.E4 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.E4), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.E5
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.E5 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.E5), INT_TO_STRING(_idx));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Measurings[x].MeasuredJointPosition.E6
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Measurings[{2}].MeasuredJointPosition.E6 = {1}", REAL_TO_STRING(_response.Measurings[_idx].MeasuredJointPosition.E6), INT_TO_STRING(_idx));
    }
}

DINT MC_MeasuringInputFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;

    CommandAborted = false;
    return Reset;
}

}  // namespace srci
