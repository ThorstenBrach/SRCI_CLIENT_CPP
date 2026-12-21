// SRCI Robot Library - C++ client: MC_ForceLimitFB (ST source: POUs/ForceControl/MC_ForceLimit/MC_ForceLimitFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/ForceControl/MC_ForceLimit/MC_ForceLimitFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/CONNECTION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/REFERENCE_TYPE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_ForceLimitFB::operator()() {
    RobotLibraryBaseEnableFB::operator()();
}

BOOL MC_ForceLimitFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 89, BYTE> Payload = ARRAY<1, 89, BYTE>();
    // Null Byte array
    ARRAY<1, 89, BYTE> Null = ARRAY<1, 89, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 89, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(ForceLimitSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 89, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 89, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_ForceLimitFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.ForceLimit;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseEnableFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_ForceLimitFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(ForceLimitParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(ForceLimitParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_ForceLimitFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.ReferenceType valid ?
    if ((ParCmd.ReferenceType != ReferenceType::TOOL) && (ParCmd.ReferenceType != ReferenceType::FRAME)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferenceType = {1}", REFERENCE_TYPE_TO_STRING(ParCmd.ReferenceType));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check ParCmd.SensorValue[_idx] valid ?
        if (SysDepIsValidReal(ParCmd.SensorValue[_idx]) == false) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SensorValue[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.SensorValue[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    // Check ParCmd.ToolNo valid ?
    // not limited by the PLC arrays (ToolNo available on the RC)
    if (((ParCmd.ToolNo < 0) || (ParCmd.ToolNo > 254)) || (ParCmd.ToolNo > AxesGroup.State.ConfigurationData.HighestToolIndex)) {
        // Parameter not valid
        CheckParameterValid = false;

        // Check ToolNo available on RC ?
        // outside -1..254 is a range error
        if ((ParCmd.ToolNo > AxesGroup.State.ConfigurationData.HighestToolIndex) && (ParCmd.ToolNo <= 254)) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TOOLNO_UNAVAILABLE), true);
        } else {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TOOLNO_RANGE), true);
        }

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ToolNo = {1}", INT_TO_STRING(ParCmd.ToolNo));
        return CheckParameterValid;
    }

    // Check ParCmd.FrameNo valid ?
    // not limited by the PLC arrays (FrameNo available on the RC)
    if (((ParCmd.FrameNo < 0) || (ParCmd.FrameNo > 254)) || (ParCmd.FrameNo > AxesGroup.State.ConfigurationData.HighestFrameIndex)) {
        // Parameter not valid
        CheckParameterValid = false;

        // Check FrameNo available on RC ?
        // outside -1..254 is a range error
        if ((ParCmd.FrameNo > AxesGroup.State.ConfigurationData.HighestFrameIndex) && (ParCmd.FrameNo <= 254)) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_FRAMENO_UNAVAILABLE), true);
        } else {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_FRAMENO_RANGE), true);
        }

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.FrameNo = {1}", INT_TO_STRING(ParCmd.FrameNo));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check ParCmd.ForceLimit[_idx] valid ?
        if (SysDepIsValidReal(ParCmd.ForceLimit[_idx]) == false) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ForceLimit[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.ForceLimit[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    // Check ParCmd.ConnectionMode valid ?
    if ((ParCmd.ConnectionMode != ConnectionMode::RC_CONNECTED) && (ParCmd.ConnectionMode != ConnectionMode::PLC_CONNECTED)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ConnectionMode = {1}", CONNECTION_MODE_TO_STRING(ParCmd.ConnectionMode));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check ParCmd.SensorFrame[_idx] valid ?
        if (SysDepIsValidReal(ParCmd.SensorFrame[_idx]) == false) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SensorFrame[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.SensorFrame[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    // Check ParCmd.CalibrationData valid ?
    if ((ParCmd.CalibrationData < 0) || (ParCmd.CalibrationData > 255)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CalibrationData = {1}", INT_TO_STRING(ParCmd.CalibrationData));
        return CheckParameterValid;
    }

    // Check ParCmd.FixedSensor
    // -> no plausibility check for boolean
    // Check ParCmd.EmitterID valid ?
    if ((ParCmd.EmitterID < -127) || (ParCmd.EmitterID > 127)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_EMITTERID_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EmitterID = {1}", INT_TO_STRING(ParCmd.EmitterID));
        return CheckParameterValid;
    }
    // trigger IDs and SequenceFlag (table 7-1, 5.5.12.4, e.g. table 6-496)
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_ForceLimitFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // internal index for loops
    DINT _idx = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::ForceLimit;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.EmitterID[0] = _parCmd.EmitterID;
    _command.ListenerID = 0;
    _command.Reserve = 0;
    _command.ToolNo = _parCmd.ToolNo;
    _command.FrameNo = _parCmd.FrameNo;
    _command.ConnectionMode = convert<USINT>(to_int(_parCmd.ConnectionMode));
    _command.FixedSensor = set_bit(_command.FixedSensor, 0, _parCmd.FixedSensor);
    _command.SensorFrame = _parCmd.SensorFrame;
    _command.CalibrationData = _parCmd.CalibrationData;
    _command.ReferenceType = _parCmd.ReferenceType;
    _command.SensorValue = _parCmd.SensorValue;
    _command.ForceLimit = _parCmd.ForceLimit;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseEnableFB::CreateCommandPayload(AxesGroup);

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

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ToolNo
        CreateCommandPayload.AddUsint(_command.ToolNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.FrameNo
        CreateCommandPayload.AddUsint(_command.FrameNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ConnectionMode
        CreateCommandPayload.AddUsint(_command.ConnectionMode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.FixedSensor
        CreateCommandPayload.AddByte(_command.FixedSensor);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.SensorFrame[x]
            CreateCommandPayload.AddReal(_command.SensorFrame[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CalibrationData
        CreateCommandPayload.AddUsint(_command.CalibrationData);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferenceType
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.ReferenceType));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.SensorValue[x]
            CreateCommandPayload.AddReal(_command.SensorValue[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.ForceLimit[x]
            CreateCommandPayload.AddReal(_command.ForceLimit[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_ForceLimitFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EmitterID[{1}] = {2}", INT_TO_STRING(_idx), INT_TO_STRING(_command.EmitterID[_idx]));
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

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ToolNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ToolNo = {1}", INT_TO_STRING(_command.ToolNo));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for FrameNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.FrameNo = {1}", INT_TO_STRING(_command.FrameNo));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ConnectionMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ConnectionMode = {1}", CONNECTION_MODE_TO_STRING(static_cast<ConnectionMode>(convert<SINT>(_command.ConnectionMode))));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for FixedSensor
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.FixedSensor = {1}", INT_TO_STRING(_command.FixedSensor));

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for ForceLimit[0]
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensorFrame[{1}] = {2}", INT_TO_STRING(_idx), REAL_TO_STRING(_command.SensorFrame[_idx]));
    }

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CalibrationData
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CalibrationData = {1}", INT_TO_STRING(_command.CalibrationData));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferenceType
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferenceType = {1}", REFERENCE_TYPE_TO_STRING(_command.ReferenceType));

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for ForceLimit[0]
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensorValue[{1}] = {2}", INT_TO_STRING(_idx), REAL_TO_STRING(_command.SensorValue[_idx]));
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for ForceLimit[0]
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ForceLimit[{1}] = {2}", INT_TO_STRING(_idx), REAL_TO_STRING(_command.ForceLimit[_idx]));
    }
}

BOOL MC_ForceLimitFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ForceLimitFB");

    ExecMode = ExecutionMode::CONTINUOUS;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_ForceLimitFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ForceLimitOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.ForceStatus.ForceControlEnabled = bit(_response.ForceStatus, 0);
        OutCmd.ForceStatus.ForceLimitEnabled = bit(_response.ForceStatus, 1);
        OutCmd.ForceStatus.ApplyingForce = bit(_response.ForceStatus, 2);
        OutCmd.ForceStatus.MaxDeviationReached = bit(_response.ForceStatus, 3);
        OutCmd.ForceStatus.SpecifiedForceTorqueReached = bit(_response.ForceStatus, 4);
        OutCmd.ForceStatus.SpecifiedForceLimitReached = bit(_response.ForceStatus, 5);
        OutCmd.ForceStatus.Bit06 = bit(_response.ForceStatus, 6);
        OutCmd.ForceStatus.Bit07 = bit(_response.ForceStatus, 7);
        // FollowID is the ID of the command in the ACR (spec 5.5.12.4), not the OriginID of the response
        OutCmd.FollowID = convert<DINT>(_uniqueID);
    }
}

DINT MC_ForceLimitFB::OnExecCancel(::srci::AxesGroup& AxesGroup) {
    DINT OnExecCancel = 0;
    // internal return value
    DINT _retVal = 0;
    OnExecCancel = RobotLibraryConstants::RUNNING;

    switch (_stepCancel) {

        case 0: {
            Busy = true;

            // Create log entry
            this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Execution of {1} cancelled", MyType());

            // try to remove cmd
            _retVal = AxesGroup.Acyclic.ActiveCommandRegister.RemoveCmd(_uniqueID);

            // check result of removement
            if (_retVal == RobotLibraryConstants::OK) {
                // Reset step counter
                _stepCancel = 0;
                // finished okay
                OnExecCancel = RobotLibraryConstants::OK;

                // Create log entry
                this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "{1} successfully removed from ACR", MyType());
            } else {
                // set timeout
                SetTimeout(_timeoutCancel, &_timerCancel);
                // inc step counter
                _stepCancel = static_cast<DINT>(LINT(_stepCancel) + 1);

                // Create log entry
                this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "{1} was not removed from ACR because execution was already in progress", MyType());
            }
            break;
        }

        case 1: {
            OnExecCancel = this->OnExecErrorClear(AxesGroup);

            if (OnExecCancel == RobotLibraryConstants::OK) {
                // Reset busy flag
                Busy = false;
                // Reset step counter
                _stepCancel = 0;
                // finished okay
                OnExecCancel = RobotLibraryConstants::OK;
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
    if (OnExecCancel != RobotLibraryConstants::RUNNING) {
        // Reset FB variables
        this->Reset();
        // Reset step counter
        _stepCancel = 0;
    }
    return OnExecCancel;
}

DINT MC_ForceLimitFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
    DINT OnExecErrorClear = 0;
    OnExecErrorClear = RobotLibraryConstants::RUNNING;

    switch (_stepClearError) {

        case 0: {
            Busy = true;
            // trigger parameter update to disable FB
            _parameterUpdateInternal = true;
            // call Check Parameter changed method to trigger the parameter update to disable the function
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
        // Reset
        this->Reset();
        // reset step counter
        _stepClearError = 0;
    }
    return OnExecErrorClear;
}

DINT MC_ForceLimitFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    RobotLibraryBaseEnableFB::OnExecRun(AxesGroup);

    switch (_stepCmd) {

        case 0: {
            if (_enable_R.Q && (!Error)) {
                // reset the rising edge
                _enable_R();
                // reset the falling edge
                _enable_F();

                // Check function is supported and parameter are valid ?
                if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ForceLimitOutCmd)));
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
            }

            // do not abort directly, so that the ParSeq update can be send
            if (_enable_F.Q) {
                // Set Busy flag
                Busy = true;
                // trigger parameter update to disable FB
                _parameterUpdateInternal = true;
                // reset the falling edge
                _enable_F();
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            }
            break;
        }

        // Wait for response received or timeout or not Initialized
        case 2: {
            if ((_responseReceived || (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK)) || ((!AxesGroup.State.Initialized) && (!AxesGroup.State.Synchronized))) {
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
    if (_enable_R.Q || _enable_F.Q) {
        this->Reset();
    }
    return OnExecRun;
}

void MC_ForceLimitFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags
    Valid = false;

    // Update enable flag
    Enabled = bit(_response.ForceStatus, 1);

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
            Valid = true;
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
            Error = true;
            Busy = false;
            // error response without payload
            Enabled = false;
            break;
        }
        default: {
            break;
        }
    }

    // parameters acknowledged by the RC also while the function is ACTIVE
    // (response ParSeq = command ParSeq, ParSeq is 4 bit in the telegram)
    if ((State == CmdMessageState::ACTIVE) && (imod(_response.ParSeq, 16) == imod(_command.ParSeq, 16))) {
        ParameterAccepted = true;
    }
}

DINT MC_ForceLimitFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseEnableFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(ForceLimitRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // ForceStatus is the last value (byte 8, spec table 6-750), it was read twice
    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.InvocationCounter
        _response.InvocationCounter = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Reserved
        _response.Reserved = ResponseData.GetSint();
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

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.ForceStatus
        _response.ForceStatus = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_ForceLimitFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Reserve = {1}", INT_TO_STRING(_response.Reserved));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for OriginID
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.OriginID = {1}", INT_TO_STRING(_response.OriginID));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ForceStatus
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ForceStatus = {1}", INT_TO_STRING(_response.ForceStatus));
}

DINT MC_ForceLimitFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseEnableFB::Reset();

    Valid = false;
    Busy = false;
    CommandBuffered = false;
    ParameterAccepted = false;
    return Reset;
}

}  // namespace srci
