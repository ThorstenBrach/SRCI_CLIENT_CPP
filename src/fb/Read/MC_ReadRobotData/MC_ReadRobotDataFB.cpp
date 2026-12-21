// SRCI Robot Library - C++ client: MC_ReadRobotDataFB (ST source: POUs/Read/MC_ReadRobotData/MC_ReadRobotDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Read/MC_ReadRobotData/MC_ReadRobotDataFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisExternalUnit.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisExternalUsed.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisJointUnit.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisJointUsed.hpp"
#include "srci/functions/Convert/Misc/BytesToRCSupportedFunctions.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"

namespace srci {

void MC_ReadRobotDataFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_ReadRobotDataFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 5, BYTE> Payload = ARRAY<1, 5, BYTE>();
    // Null Byte array
    ARRAY<1, 5, BYTE> Null = ARRAY<1, 5, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 5, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(ReadRobotDataSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 5, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 5, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_ReadRobotDataFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = true;  // Function is mandatory
    return CheckFunctionSupported;

    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotData;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_ReadRobotDataFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(ReadRobotDataParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(ReadRobotDataParCmd))) != RobotLibraryConstants::OK;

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

RobotLibraryCommandDataFB MC_ReadRobotDataFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::ReadRobotData;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_ReadRobotDataFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));
}

BOOL MC_ReadRobotDataFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ReadRobotDataFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_ReadRobotDataFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadRobotDataOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.RCManufacturer = _response.RCManufacturer;
        OutCmd.RCOrderID = _response.RCOrderID;
        OutCmd.RCSerialNumber = _response.RCSerialNumber;
        OutCmd.RASerialNumber = _response.RASerialNumber;
        OutCmd.RCFirmwareVersion = _response.RCFirmwareVersion;
        OutCmd.RCInterpreterVersion = _response.RCInterpreterVersion;
        OutCmd.RCInterpreterVersionNumber = _response.RCInterpreterVersionNumber;
        OutCmd.AxisJointUsed = ByteToAxisJointUsed(_response.AxisJointUsed);
        OutCmd.AxisExternalUsed = ByteToAxisExternalUsed(_response.AxisExternalUsed);
        OutCmd.AxisJointUnit = ByteToAxisJointUnit(_response.AxisJointUnit);
        OutCmd.AxisExternalUnit = ByteToAxisExternalUnit(_response.AxisExternalUnit);
        OutCmd.RCSupportedFunctions = BytesToRCSupportedFunctions(_response.RCSupportedFunctions);
        OutCmd.RobotID = _response.RobotID;
        OutCmd.InterpreterCycleTime = _response.InterpreterCycleTime;

        // must be always true, because this command is part of the interface initialization
        OutCmd.RCSupportedFunctions.ExchangeConfiguration = true;
        OutCmd.RCSupportedFunctions.ReadRobotData = true;
        OutCmd.RCSupportedFunctions.ReadMessages = true;
    }
}

DINT MC_ReadRobotDataFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadRobotDataOutCmd)));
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

void MC_ReadRobotDataFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_ReadRobotDataFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(ReadRobotDataRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RCManufacturer
        ResponseData.GetDataBlock(adr(&_response.RCManufacturer), UDINT(sizeof(STRING<20>)), true);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RCOrderID
        ResponseData.GetDataBlock(adr(&_response.RCOrderID), UDINT(sizeof(STRING<20>)), true);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RCSerialNumber
        ResponseData.GetDataBlock(adr(&_response.RCSerialNumber), UDINT(sizeof(STRING<16>)), true);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RASerialNumber
        ResponseData.GetDataBlock(adr(&_response.RASerialNumber), UDINT(sizeof(STRING<16>)), true);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RCFirmwareVersion
        ResponseData.GetDataBlock(adr(&_response.RCFirmwareVersion), UDINT(sizeof(STRING<12>)), true);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RCInterpreterVersion
        // ResponseData.GetDataBlock(pData := ADR(_response.RCInterpreterVersion), SIZEOF(_response.RCInterpreterVersion), IsString := TRUE );
        // This adaption was made because of Stäubli - check with other robot brands...
        // Get _response.RCInterpreterVersion
        // the three numbers, the text is made of them
        _response.RCInterpreterVersionNumber.MajorVersion = convert<USINT>(ResponseData.GetByte());
        _response.RCInterpreterVersionNumber.MinorVersion = convert<USINT>(ResponseData.GetByte());
        _response.RCInterpreterVersionNumber.PatchVersion = convert<USINT>(ResponseData.GetByte());
        _response.RCInterpreterVersion = CONCAT(INT_TO_STRING(_response.RCInterpreterVersionNumber.MajorVersion), ".");
        _response.RCInterpreterVersion = CONCAT(_response.RCInterpreterVersion, INT_TO_STRING(_response.RCInterpreterVersionNumber.MinorVersion));
        _response.RCInterpreterVersion = CONCAT(_response.RCInterpreterVersion, ".");
        _response.RCInterpreterVersion = CONCAT(_response.RCInterpreterVersion, INT_TO_STRING(_response.RCInterpreterVersionNumber.PatchVersion));

        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.Reserve
        _response.Reserve = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.AxisJointUsed
        _response.AxisJointUsed = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.AxisExternalUsed
        _response.AxisExternalUsed = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.AxisJointUnit
        _response.AxisJointUnit = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.AxisExternalUnit
        _response.AxisExternalUnit = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RCSupportedFunctions
        ResponseData.GetDataBlock(adr(&_response.RCSupportedFunctions), UDINT(sizeof(ARRAY<0, 18, BYTE>)), false);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.Reserve2
        _response.Reserve2 = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.RobotID
        ResponseData.GetDataBlock(adr(&_response.RobotID), UDINT(sizeof(STRING<16>)), true);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get _response.InterpreterCycleTime
        _response.InterpreterCycleTime = ResponseData.GetUint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_ReadRobotDataFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // internal index for loops
    DINT _idx = 0;
    // temporary string
    STRING<80> _tmpStr = STRING<80>();
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RCManufacturer
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RCManufacturer = {1}", _response.RCManufacturer);

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RCOrderID
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RCOrderID = {1}", _response.RCOrderID);

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RCSerialNumber
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RCSerialNumber = {1}", _response.RCSerialNumber);

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RASerialNumber
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RASerialNumber = {1}", _response.RASerialNumber);

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RCFirmwareVersion
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RCFirmwareVersion = {1}", _response.RCFirmwareVersion);

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RCInterpreterVersion
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RCInterpreterVersion = {1}", _response.RCInterpreterVersion);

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
    // Create log entry for AxisJointUsed
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.AxisJointUsed = {1}", BYTE_TO_STRING_BIN(_response.AxisJointUsed));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AxisExternalUsed
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.AxisExternalUsed = {1}", BYTE_TO_STRING_BIN(_response.AxisExternalUsed));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AxisJointUnit
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.AxisJointUnit = {1}", INT_TO_STRING(_response.AxisJointUnit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AxisExternalUnit
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.AxisExternalUnit = {1}", INT_TO_STRING(_response.AxisExternalUnit));

    for (_idx = 0; _idx <= 18; ++_idx) {
        _tmpStr = "2#";
        _tmpStr = CONCAT(_tmpStr, BYTE_TO_STRING_BIN(_response.RCSupportedFunctions[_idx]));

        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for RCSupportedFunctions
        this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RCSupportedFunctions[{2}] = {1}", _tmpStr, INT_TO_STRING(_idx));
    }

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve2
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Reserve2 = {1}", INT_TO_STRING(_response.Reserve2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RobotID
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RobotID = {1}", _response.RobotID);

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for InterpreterCycleTime
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.InterpreterCycleTime = {1}", INT_TO_STRING(_response.InterpreterCycleTime));
}

DINT MC_ReadRobotDataFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    return Reset;
}

}  // namespace srci
