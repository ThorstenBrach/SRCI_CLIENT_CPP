// SRCI Robot Library - C++ client: MC_CalculateCartesianPositionFB (ST source: POUs/Calculation/MC_CalculateCartesianPosition/MC_CalculateCartesianPositionFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Calculation/MC_CalculateCartesianPosition/MC_CalculateCartesianPositionFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/CombineHalfSints.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_ELBOW_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_CalculateCartesianPositionFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_CalculateCartesianPositionFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 68, BYTE> Payload = ARRAY<1, 68, BYTE>();
    // Null Byte array
    ARRAY<1, 68, BYTE> Null = ARRAY<1, 68, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 68, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(CalculateCartesianPositionSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 68, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 68, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_CalculateCartesianPositionFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.CalculateCartesianPosition;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_CalculateCartesianPositionFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(CalculateCartesianPositionParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(CalculateCartesianPositionParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_CalculateCartesianPositionFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.CartesianPosition.X valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.X = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.X));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Y valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Y = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Z valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Z = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Rx valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Ry valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Rz valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.E1 valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.E2 valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.E3 valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.E4 valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.E5 valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.E6 valid ?
    if (SysDepIsValidReal(ParCmd.CartesianPosition.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.CartesianPosition.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Config.Shoulder valid ?
    if (((((ParCmd.CartesianPosition.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.CartesianPosition.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.CartesianPosition.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.CartesianPosition.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.CartesianPosition.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.CartesianPosition.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Config.Elbow valid ?
    if (((((ParCmd.CartesianPosition.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.CartesianPosition.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.CartesianPosition.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.CartesianPosition.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.CartesianPosition.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.CartesianPosition.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.CartesianPosition.Config.Wrist valid ?
    if (((((ParCmd.CartesianPosition.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.CartesianPosition.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.CartesianPosition.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.CartesianPosition.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.CartesianPosition.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CartesianPosition.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.CartesianPosition.Config.Wrist));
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

    // Check ParCmd.TargetFrameNo valid ?
    if ((ParCmd.TargetFrameNo < 0) || (ParCmd.TargetFrameNo > 254)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.TargetFrameNo = {1}", INT_TO_STRING(ParCmd.TargetFrameNo));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_CalculateCartesianPositionFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::CalculateCartesianPosition;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.FrameNo = _parCmd.FrameNo;
    _command.TargetFrameNo = _parCmd.TargetFrameNo;
    _command.CartesianPosition = _parCmd.CartesianPosition;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.FrameNo
        CreateCommandPayload.AddUsint(_command.FrameNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.TargetFrameNo
        CreateCommandPayload.AddUsint(_command.TargetFrameNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.X
        CreateCommandPayload.AddReal(_command.CartesianPosition.X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.Y
        CreateCommandPayload.AddReal(_command.CartesianPosition.Y);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.Z
        CreateCommandPayload.AddReal(_command.CartesianPosition.Z);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.Rx
        CreateCommandPayload.AddReal(_command.CartesianPosition.Rx);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.Ry
        CreateCommandPayload.AddReal(_command.CartesianPosition.Ry);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.Rz
        CreateCommandPayload.AddReal(_command.CartesianPosition.Rz);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.Config
        CreateCommandPayload.AddArmConfig(_command.CartesianPosition.Config);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.TurnNumber
        CreateCommandPayload.AddTurnNumber(_command.CartesianPosition.TurnNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.E1
        CreateCommandPayload.AddReal(_command.CartesianPosition.E1);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.E2
        CreateCommandPayload.AddReal(_command.CartesianPosition.E2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.E3
        CreateCommandPayload.AddReal(_command.CartesianPosition.E3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.E4
        CreateCommandPayload.AddReal(_command.CartesianPosition.E4);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.E5
        CreateCommandPayload.AddReal(_command.CartesianPosition.E5);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CartesianPosition.E6
        CreateCommandPayload.AddReal(_command.CartesianPosition.E6);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_CalculateCartesianPositionFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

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
    // Create log entry for TargetFrameNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.TargetFrameNo = {1}", INT_TO_STRING(_command.TargetFrameNo));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.X
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.X = {1}", REAL_TO_STRING(_command.CartesianPosition.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.Y
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.Y = {1}", REAL_TO_STRING(_command.CartesianPosition.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.Z
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.Z = {1}", REAL_TO_STRING(_command.CartesianPosition.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.Rx
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.Rx = {1}", REAL_TO_STRING(_command.CartesianPosition.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.Ry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.Ry = {1}", REAL_TO_STRING(_command.CartesianPosition.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.Rz
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.Rz = {1}", REAL_TO_STRING(_command.CartesianPosition.Rz));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.Config
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.Config = {1}", ARM_CONFIG_TO_STRING(_command.CartesianPosition.Config));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.TurnNumber[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.TurnNumber[0] = {1}", INT_TO_STRING(CombineHalfSints(_command.CartesianPosition.TurnNumber.J2Turns, _command.CartesianPosition.TurnNumber.J1Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.TurnNumber[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.TurnNumber[1] = {1}", INT_TO_STRING(CombineHalfSints(_command.CartesianPosition.TurnNumber.J4Turns, _command.CartesianPosition.TurnNumber.J3Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.TurnNumber[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.TurnNumber[2] = {1}", INT_TO_STRING(CombineHalfSints(_command.CartesianPosition.TurnNumber.J6Turns, _command.CartesianPosition.TurnNumber.J5Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.TurnNumber[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.TurnNumber[3] = {1}", INT_TO_STRING(_command.CartesianPosition.TurnNumber.E1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.E1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.E1 = {1}", REAL_TO_STRING(_command.CartesianPosition.E1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.E2
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.E2 = {1}", REAL_TO_STRING(_command.CartesianPosition.E2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.E3
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.E3 = {1}", REAL_TO_STRING(_command.CartesianPosition.E3));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.E4
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.E4 = {1}", REAL_TO_STRING(_command.CartesianPosition.E4));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.E5
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.E5 = {1}", REAL_TO_STRING(_command.CartesianPosition.E5));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPosition.E6
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CartesianPosition.E6 = {1}", REAL_TO_STRING(_command.CartesianPosition.E6));
}

BOOL MC_CalculateCartesianPositionFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_CalculateCartesianPositionFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_CalculateCartesianPositionFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(CalculateCartesianPositionOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.TargetToolNoReturn = _response.TargetToolNoReturn;
        OutCmd.TargetFrameNoReturn = _response.TargetFrameNoReturn;
        OutCmd.CartesianPositionReturn = _response.CartesianPositionReturn;
    }
}

DINT MC_CalculateCartesianPositionFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(CalculateCartesianPositionOutCmd)));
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

void MC_CalculateCartesianPositionFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_CalculateCartesianPositionFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(CalculateCartesianPositionRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get TargetToolNoReturn
        _response.TargetToolNoReturn = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get TargetFrameNoReturn
        _response.TargetFrameNoReturn = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.X
        _response.CartesianPositionReturn.X = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.Y
        _response.CartesianPositionReturn.Y = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.Z
        _response.CartesianPositionReturn.Z = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.Rx
        _response.CartesianPositionReturn.Rx = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.Ry
        _response.CartesianPositionReturn.Ry = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.Rz
        _response.CartesianPositionReturn.Rz = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.Config
        _response.CartesianPositionReturn.Config = ResponseData.GetArmConfig();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.TurnNumber
        _response.CartesianPositionReturn.TurnNumber = ResponseData.GetTurnNumbers();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.E1
        _response.CartesianPositionReturn.E1 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.E2
        _response.CartesianPositionReturn.E2 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.E3
        _response.CartesianPositionReturn.E3 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.E4
        _response.CartesianPositionReturn.E4 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.E5
        _response.CartesianPositionReturn.E5 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get CartesianPositionReturn.E6
        _response.CartesianPositionReturn.E6 = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_CalculateCartesianPositionFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for TargetToolNoReturn
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.TargetToolNoReturn = {1}", INT_TO_STRING(_response.TargetToolNoReturn));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for TargetFrameNoReturn
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.TargetFrameNoReturn = {1}", INT_TO_STRING(_response.TargetFrameNoReturn));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.X
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.X = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.Y
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.Y = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.Z
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.Z = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.Rx
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.Rx = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.Ry
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.Ry = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.Rz
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.Rz = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.Rz));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.Config
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.Config = {1}", ARM_CONFIG_TO_STRING(_response.CartesianPositionReturn.Config));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.TurnNumber.J1Turns
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.TurnNumber.J1Turns = {1}", INT_TO_STRING(_response.CartesianPositionReturn.TurnNumber.J1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.TurnNumber.J2Turns
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.TurnNumber.J2Turns = {1}", INT_TO_STRING(_response.CartesianPositionReturn.TurnNumber.J2Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.TurnNumber.J3Turns
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.TurnNumber.J3Turns = {1}", INT_TO_STRING(_response.CartesianPositionReturn.TurnNumber.J3Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.TurnNumber.J4Turns
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.TurnNumber.J4Turns = {1}", INT_TO_STRING(_response.CartesianPositionReturn.TurnNumber.J4Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.TurnNumber.J5Turns
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.TurnNumber.J5Turns = {1}", INT_TO_STRING(_response.CartesianPositionReturn.TurnNumber.J5Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.TurnNumber.J6Turns
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.TurnNumber.J6Turns = {1}", INT_TO_STRING(_response.CartesianPositionReturn.TurnNumber.J6Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.TurnNumber.E1Turns
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.TurnNumber.E1Turns = {1}", INT_TO_STRING(_response.CartesianPositionReturn.TurnNumber.E1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.E1
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.E1 = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.E1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.E2
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.E2 = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.E2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.E3
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.E3 = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.E3));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.E4
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.E4 = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.E4));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.E5
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.E5 = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.E5));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CartesianPositionReturn.E6
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.CartesianPositionReturn.E6 = {1}", REAL_TO_STRING(_response.CartesianPositionReturn.E6));
}

DINT MC_CalculateCartesianPositionFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    return Reset;
}

}  // namespace srci
