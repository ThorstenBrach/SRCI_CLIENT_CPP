// SRCI Robot Library - C++ client: MC_MoveSuperImposedDynamicFB (ST source: POUs/SuperImposing/MC_MoveSuperImposedDynamic/MC_MoveSuperImposedDynamicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/SuperImposing/MC_MoveSuperImposedDynamic/MC_MoveSuperImposedDynamicFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/CombineHalfSints.hpp"
#include "srci/functions/Convert/Misc/PERCENT_UINT_TO_REAL.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_UINT.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_ELBOW_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/INTERPOLATION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/REFERENCE_TYPE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_MoveSuperImposedDynamicFB::operator()() {
    RobotLibraryBaseFB::operator()();
}

BOOL MC_MoveSuperImposedDynamicFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 82, BYTE> Payload = ARRAY<1, 82, BYTE>();
    // Null Byte array
    ARRAY<1, 82, BYTE> Null = ARRAY<1, 82, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 82, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(MoveSuperImposedDynamicSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 82, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 82, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;

    // payload order differs from the structure layout -> always add the parameter
    CheckAddParameter = true;
    return CheckAddParameter;
}

BOOL MC_MoveSuperImposedDynamicFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.MoveSuperImposedDynamic;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_MoveSuperImposedDynamicFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(MoveSuperImposedDynamicParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(MoveSuperImposedDynamicParCmd))) != RobotLibraryConstants::OK;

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
        // Reset parameter accepted flag
        ParameterAccepted = false;
    }
    return CheckParameterChanged;
}

BOOL MC_MoveSuperImposedDynamicFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.Offset.X valid ?
    if (SysDepIsValidReal(ParCmd.Offset.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.X = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.X));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Y valid ?
    if (SysDepIsValidReal(ParCmd.Offset.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Y = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Z valid ?
    if (SysDepIsValidReal(ParCmd.Offset.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Z = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Rx valid ?
    if (SysDepIsValidReal(ParCmd.Offset.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Ry valid ?
    if (SysDepIsValidReal(ParCmd.Offset.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Rz valid ?
    if (SysDepIsValidReal(ParCmd.Offset.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.E1 valid ?
    if (SysDepIsValidReal(ParCmd.Offset.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.E2 valid ?
    if (SysDepIsValidReal(ParCmd.Offset.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.E3 valid ?
    if (SysDepIsValidReal(ParCmd.Offset.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.E4 valid ?
    if (SysDepIsValidReal(ParCmd.Offset.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.E5 valid ?
    if (SysDepIsValidReal(ParCmd.Offset.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.E6 valid ?
    if (SysDepIsValidReal(ParCmd.Offset.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.Offset.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Config.Shoulder valid ?
    if (((((ParCmd.Offset.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.Offset.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.Offset.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.Offset.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.Offset.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.Offset.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Config.Elbow valid ?
    if (((((ParCmd.Offset.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.Offset.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.Offset.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.Offset.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.Offset.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.Offset.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.Offset.Config.Wrist valid ?
    if (((((ParCmd.Offset.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.Offset.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.Offset.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.Offset.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.Offset.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Offset.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.Offset.Config.Wrist));
        return CheckParameterValid;
    }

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

    // Check ParCmd.VelocityDiffRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.VelocityDiffRate) == false) || (ParCmd.VelocityDiffRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.VelocityDiffRate = {1}", VALID_REAL_TO_STRING(ParCmd.VelocityDiffRate));
        return CheckParameterValid;
    }

    // Check ParCmd.AccelerationDiffRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.AccelerationDiffRate) == false) || (ParCmd.AccelerationDiffRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_ACCELERATION_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AccelerationDiffRate = {1}", VALID_REAL_TO_STRING(ParCmd.AccelerationDiffRate));
        return CheckParameterValid;
    }

    // Check ParCmd.DecelerationDiffRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.DecelerationDiffRate) == false) || (ParCmd.DecelerationDiffRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_DECELERATION_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.DecelerationDiffRate = {1}", VALID_REAL_TO_STRING(ParCmd.DecelerationDiffRate));
        return CheckParameterValid;
    }

    // Check ParCmd.JerkDiffRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.JerkDiffRate) == false) || (ParCmd.JerkDiffRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_JERK_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.JerkDiffRate = {1}", VALID_REAL_TO_STRING(ParCmd.JerkDiffRate));
        return CheckParameterValid;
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

    // Check ParCmd.InterpolationMode valid ?
    if ((ParCmd.InterpolationMode != InterpolationMode::Linear_interpolation) && (ParCmd.InterpolationMode != InterpolationMode::Direct_interpolation)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.InterpolationMode = {1}", INTERPOLATION_MODE_TO_STRING(ParCmd.InterpolationMode));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_MoveSuperImposedDynamicFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::MoveSuperImposedDynamic;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.VelocityDiffRate = REAL_TO_PERCENT_UINT(_parCmd.VelocityDiffRate, false);
    _command.AccelerationDiffRate = REAL_TO_PERCENT_UINT(_parCmd.AccelerationDiffRate, false);
    _command.DecelerationDiffRate = REAL_TO_PERCENT_UINT(_parCmd.DecelerationDiffRate, true);
    _command.JerkDiffRate = REAL_TO_PERCENT_UINT(_parCmd.JerkDiffRate, true);
    _command.ToolNo = _parCmd.ToolNo;
    _command.FrameNo = _parCmd.FrameNo;
    _command.Reserve_X = 0.0F;
    _command.Offset = _parCmd.Offset;
    _command.ReferenceType = static_cast<USINT>(_parCmd.ReferenceType);
    _command.InterpolationMode = static_cast<USINT>(_parCmd.InterpolationMode);

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VelocityDiffRate
        CreateCommandPayload.AddUint(_command.VelocityDiffRate);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AccelerationDiffRate
        CreateCommandPayload.AddUint(_command.AccelerationDiffRate);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DecelerationDiffRate
        CreateCommandPayload.AddUint(_command.DecelerationDiffRate);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.JerkDiffRate
        CreateCommandPayload.AddUint(_command.JerkDiffRate);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ToolNo
        CreateCommandPayload.AddUsint(_command.ToolNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.FrameNo
        CreateCommandPayload.AddUsint(_command.FrameNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Reserve_X
        CreateCommandPayload.AddReal(_command.Reserve_X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.X
        CreateCommandPayload.AddReal(_command.Offset.X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Y
        CreateCommandPayload.AddReal(_command.Offset.Y);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Z
        CreateCommandPayload.AddReal(_command.Offset.Z);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Rx
        CreateCommandPayload.AddReal(_command.Offset.Rx);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Ry
        CreateCommandPayload.AddReal(_command.Offset.Ry);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Rz
        CreateCommandPayload.AddReal(_command.Offset.Rz);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Config
        CreateCommandPayload.AddArmConfig(_command.Offset.Config);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.TurnNumber
        CreateCommandPayload.AddTurnNumber(_command.Offset.TurnNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E1
        CreateCommandPayload.AddReal(_command.Offset.E1);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferenceType
        CreateCommandPayload.AddUsint(_command.ReferenceType);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.InterpolationMode
        CreateCommandPayload.AddUsint(_command.InterpolationMode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E2
        CreateCommandPayload.AddReal(_command.Offset.E2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E3
        CreateCommandPayload.AddReal(_command.Offset.E3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E4
        CreateCommandPayload.AddReal(_command.Offset.E4);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E5
        CreateCommandPayload.AddReal(_command.Offset.E5);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E6
        CreateCommandPayload.AddReal(_command.Offset.E6);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_MoveSuperImposedDynamicFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // internal index for loops
    DINT _idx = 0;
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for VelocityDiffRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VelocityDiffRate = {1}", INT_TO_STRING(_command.VelocityDiffRate));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AccelerationDiffRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AccelerationDiffRate = {1}", INT_TO_STRING(_command.AccelerationDiffRate));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DecelerationDiffRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DecelerationDiffRate = {1}", INT_TO_STRING(_command.DecelerationDiffRate));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for JerkDiffRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.JerkDiffRate = {1}", INT_TO_STRING(_command.JerkDiffRate));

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
    // Create log entry for Reserve_X
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Reserve_X = {1}", REAL_TO_STRING(_command.Reserve_X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.X
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.X = {1}", REAL_TO_STRING(_command.Offset.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.Y
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.Y = {1}", REAL_TO_STRING(_command.Offset.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.Z
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.Z = {1}", REAL_TO_STRING(_command.Offset.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.Rx
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.Rx = {1}", REAL_TO_STRING(_command.Offset.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.Ry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.Ry = {1}", REAL_TO_STRING(_command.Offset.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.Rz
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.Rz = {1}", REAL_TO_STRING(_command.Offset.Rz));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.Config
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.Config = {1}", ARM_CONFIG_TO_STRING(_command.Offset.Config));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.TurnNumber[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.TurnNumber[0] = {1}", INT_TO_STRING(CombineHalfSints(_command.Offset.TurnNumber.J2Turns, _command.Offset.TurnNumber.J1Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.TurnNumber[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.TurnNumber[1] = {1}", INT_TO_STRING(CombineHalfSints(_command.Offset.TurnNumber.J4Turns, _command.Offset.TurnNumber.J3Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.TurnNumber[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.TurnNumber[2] = {1}", INT_TO_STRING(CombineHalfSints(_command.Offset.TurnNumber.J6Turns, _command.Offset.TurnNumber.J5Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.TurnNumber[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.TurnNumber[3] = {1}", INT_TO_STRING(_command.Offset.TurnNumber.E1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.E1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.E1 = {1}", REAL_TO_STRING(_command.Offset.E1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferenceType
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferenceType = {1}", REFERENCE_TYPE_TO_STRING(static_cast<ReferenceType>(_command.ReferenceType)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for InterpolationMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.InterpolationMode = {1}", INTERPOLATION_MODE_TO_STRING(static_cast<InterpolationMode>(_command.InterpolationMode)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.E2
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.E2 = {1}", REAL_TO_STRING(_command.Offset.E2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.E3
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.E3 = {1}", REAL_TO_STRING(_command.Offset.E3));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.E4
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.E4 = {1}", REAL_TO_STRING(_command.Offset.E4));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.E5
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.E5 = {1}", REAL_TO_STRING(_command.Offset.E5));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset.E6
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.E6 = {1}", REAL_TO_STRING(_command.Offset.E6));
}

BOOL MC_MoveSuperImposedDynamicFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_MoveSuperImposedDynamicFB");

    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_MoveSuperImposedDynamicFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MoveSuperImposedDynamicOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.OffsetReached = _response.OffsetReached;
        OutCmd.Progress = PERCENT_UINT_TO_REAL(_response.Progress, true);
        OutCmd.RemainingDistance = _response.RemainingDistance;
    }
}

DINT MC_MoveSuperImposedDynamicFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    RobotLibraryBaseFB::OnExecRun(AxesGroup);

    // building rising and falling edges
    _enable_R.CLK = Enable;
    _enable_R();
    _enable_F.CLK = Enable;
    _enable_F();

    switch (_stepCmd) {

        case 0: {
            if (_enable_R.Q && (!Error)) {
                // reset the rising edge
                _enable_R();
                // reset the falling edge
                _enable_F();

                // commands not enabled (RobotTask not initialized) -> error like the Execute/Enable blocks
                if (!AxesGroup.State.CMDsEnabled) {
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_COMMANDS_NOT_ENABLED), true);
                    // Create log entry
                    this->CreateLogMessage(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Commands not enabled (RobotTask not initialized)");
                    Error = true;
                } else if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MoveSuperImposedDynamicOutCmd)));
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
            // The payload has no Enable field: parameter update with execution mode Stop (abort request),
            // the RC answers ABORTED / DONE (step 03)
            if (_enable_F.Q) {
                // function is no longer enabled
                Enabled = false;
                // execution mode Stop for the parameter update
                ExecMode = ExecutionMode::STOP_PARALLEL_CONTINUOUS_TRIGGER;
                // trigger parameter update to end the function
                _parameterUpdateInternal = true;
                // reset the falling edge
                _enable_F();
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // wait for the end of the function
                _stepCmd = 3;
            } else if (_responseReceived) {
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
            if (!Enable) {
                this->Reset();
            }
            break;
        }

        // wait for the end of the function on the RC (ABORTED / DONE / ERROR) or timeout
        case 3: {
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;
                // Error: keep it until the next enable
                if (_response.State == CmdMessageState::ERROR) {
                    this->OnUpdateStateFlags(_response.State);
                    // execution mode for the next enable
                    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
                } else if (_response.State >= CmdMessageState::DONE) {
                    this->Reset();
                    // execution mode for the next enable
                    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
                }
            } else if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                this->Reset();
                // execution mode for the next enable
                ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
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

void MC_MoveSuperImposedDynamicFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags
    Active = false;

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
            Active = true;
            Enabled = true;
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
            break;
        }
        default: {
            break;
        }
    }
}

DINT MC_MoveSuperImposedDynamicFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(MoveSuperImposedDynamicRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Progress
        _response.Progress = ResponseData.GetUint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.RemainingDistance
        _response.RemainingDistance = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.OffsetReached
        _response.OffsetReached = ResponseData.GetBool();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_MoveSuperImposedDynamicFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Progress
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Progress = {1}", INT_TO_STRING(_response.Progress));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RemainingDistance
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RemainingDistance = {1}", REAL_TO_STRING(_response.RemainingDistance));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for OffsetReached
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.OffsetReached = {1}", BOOL_TO_STRING(_response.OffsetReached));
}

DINT MC_MoveSuperImposedDynamicFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseFB::Reset();

    Busy = false;
    CommandBuffered = false;
    Active = false;
    ParameterAccepted = false;
    return Reset;
}

}  // namespace srci
