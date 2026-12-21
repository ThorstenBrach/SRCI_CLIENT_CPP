// SRCI Robot Library - C++ client: MC_SearchHardStopFB (ST source: POUs/SearchHardstop/MC_SearchHardStop/MC_SearchHardStopFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/SearchHardstop/MC_SearchHardStop/MC_SearchHardStopFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/ArmConfigParameterToBytes.hpp"
#include "srci/functions/Convert/Misc/CombineHalfSints.hpp"
#include "srci/functions/Convert/Misc/PERCENT_UINT_TO_REAL.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_UINT.hpp"
#include "srci/functions/Convert/TO_STRING/ABORTING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_ELBOW_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/DETECTION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ORI_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/TURN_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_SearchHardStopFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_SearchHardStopFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 107, BYTE> Payload = ARRAY<1, 107, BYTE>();
    // Null Byte array
    ARRAY<1, 107, BYTE> Null = ARRAY<1, 107, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 107, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(SearchHardStopSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 107, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 107, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;

    // payload order differs from the structure layout -> always add the parameter
    CheckAddParameter = true;
    return CheckAddParameter;
}

BOOL MC_SearchHardStopFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.SearchHardstop;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_SearchHardStopFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(SearchHardStopParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(SearchHardStopParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_SearchHardStopFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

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

    // Check SequenceFlag valid ?
    if ((SequenceFlag != ::srci::SequenceFlag::PRIMARY_SEQUENCE) && (SequenceFlag != ::srci::SequenceFlag::SECONDARY_SEQUENCE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1}", SEQUENCE_FLAG_TO_STRING(SequenceFlag));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.X valid ?
    if (SysDepIsValidReal(ParCmd.Position.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.X = {1}", VALID_REAL_TO_STRING(ParCmd.Position.X));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Y valid ?
    if (SysDepIsValidReal(ParCmd.Position.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Y = {1}", VALID_REAL_TO_STRING(ParCmd.Position.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Z valid ?
    if (SysDepIsValidReal(ParCmd.Position.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Z = {1}", VALID_REAL_TO_STRING(ParCmd.Position.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Rx valid ?
    if (SysDepIsValidReal(ParCmd.Position.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.Position.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Ry valid ?
    if (SysDepIsValidReal(ParCmd.Position.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.Position.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Rz valid ?
    if (SysDepIsValidReal(ParCmd.Position.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.Position.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.E1 valid ?
    if (SysDepIsValidReal(ParCmd.Position.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.Position.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.E2 valid ?
    if (SysDepIsValidReal(ParCmd.Position.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.Position.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.E3 valid ?
    if (SysDepIsValidReal(ParCmd.Position.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.Position.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.E4 valid ?
    if (SysDepIsValidReal(ParCmd.Position.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.Position.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.E5 valid ?
    if (SysDepIsValidReal(ParCmd.Position.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.Position.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.E6 valid ?
    if (SysDepIsValidReal(ParCmd.Position.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.Position.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Config.Shoulder valid ?
    if (((((ParCmd.Position.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.Position.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.Position.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.Position.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.Position.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.Position.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Config.Elbow valid ?
    if (((((ParCmd.Position.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.Position.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.Position.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.Position.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.Position.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.Position.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.Position.Config.Wrist valid ?
    if (((((ParCmd.Position.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.Position.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.Position.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.Position.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.Position.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.Position.Config.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.DetectionMode valid ?
    if ((((ParCmd.DetectionMode != DetectionMode::TORQUE) && (ParCmd.DetectionMode != DetectionMode::FORCE)) && (ParCmd.DetectionMode != DetectionMode::ELECTRICAL_CURRENT)) && (ParCmd.DetectionMode != DetectionMode::FOLLOWING_ERROR)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.DetectionMode = {1}", DETECTION_MODE_TO_STRING(ParCmd.DetectionMode));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check ParCmd.DetectionVector[x] valid ?
        if (SysDepIsValidReal(ParCmd.DetectionVector[_idx]) == false) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.DetectionVector[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.DetectionVector[_idx]), INT_TO_STRING(_idx));
            return CheckParameterValid;
        }
    }

    // Check ParCmd.VelocityRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.VelocityRate) == false) || (ParCmd.VelocityRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_VELOCITY_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.VelocityRate = {1}", VALID_REAL_TO_STRING(ParCmd.VelocityRate));
        return CheckParameterValid;
    }

    // Check ParCmd.AccelerationRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.AccelerationRate) == false) || (ParCmd.AccelerationRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_ACCELERATION_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AccelerationRate = {1}", VALID_REAL_TO_STRING(ParCmd.AccelerationRate));
        return CheckParameterValid;
    }

    // Check ParCmd.DecelerationRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.DecelerationRate) == false) || (ParCmd.DecelerationRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_DECELERATION_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.DecelerationRate = {1}", VALID_REAL_TO_STRING(ParCmd.DecelerationRate));
        return CheckParameterValid;
    }

    // Check ParCmd.JerkRate valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    // every value < 0 is the default
    if ((SysDepIsValidReal(ParCmd.JerkRate) == false) || (ParCmd.JerkRate > 100)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_JERK_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.JerkRate = {1}", VALID_REAL_TO_STRING(ParCmd.JerkRate));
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

    // Check ParCmd.BlendingMode valid ?
    if ((((ParCmd.OriMode != OriMode::LINEAR_INTERPOLATED) && (ParCmd.OriMode != OriMode::JOINT_INTERPOLATED)) && (ParCmd.OriMode != OriMode::FIX)) && (ParCmd.OriMode != OriMode::PATH)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriMode = {1}", ORI_MODE_TO_STRING(ParCmd.OriMode));
        return CheckParameterValid;
    }

    // Check ParCmd.ConfigMode.Shoulder valid ?
    if (((((ParCmd.ConfigMode.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.ConfigMode.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.ConfigMode.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.ConfigMode.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.ConfigMode.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        // an undefined ConfigMode has its own ErrorID (table 7-1)
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ConfigMode.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.ConfigMode.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.ConfigMode.Elbow valid ?
    if (((((ParCmd.ConfigMode.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.ConfigMode.Elbow != ArmConfigElbow::SAME)) && (ParCmd.ConfigMode.Elbow != ArmConfigElbow::FREE)) && (ParCmd.ConfigMode.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.ConfigMode.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        // an undefined ConfigMode has its own ErrorID (table 7-1)
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ConfigMode.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.ConfigMode.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.ConfigMode.Wrist valid ?
    if (((((ParCmd.ConfigMode.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.ConfigMode.Wrist != ArmConfigWrist::SAME)) && (ParCmd.ConfigMode.Wrist != ArmConfigWrist::FREE)) && (ParCmd.ConfigMode.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.ConfigMode.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        // an undefined ConfigMode has its own ErrorID (table 7-1)
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ConfigMode.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.ConfigMode.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.TurnMode valid ?
    if (((ParCmd.TurnMode != TurnMode::USE_TURN_NUMBER) && (ParCmd.TurnMode != TurnMode::SAME)) && (ParCmd.TurnMode != TurnMode::FREE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.TurnMode = {1}", TURN_MODE_TO_STRING(ParCmd.TurnMode));
        return CheckParameterValid;
    }
    // Check ParCmd.Manipulation
    // -> no plausibility check for boolean
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_SearchHardStopFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::SearchHardstop;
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
    _command.VelocityRate = REAL_TO_PERCENT_UINT(_parCmd.VelocityRate, false);
    _command.AccelerationRate = REAL_TO_PERCENT_UINT(_parCmd.AccelerationRate, false);
    _command.DecelerationRate = REAL_TO_PERCENT_UINT(_parCmd.DecelerationRate, true);
    _command.JerkRate = REAL_TO_PERCENT_UINT(_parCmd.JerkRate, true);
    _command.ToolNo = _parCmd.ToolNo;
    _command.FrameNo = _parCmd.FrameNo;
    _command.Position = _parCmd.Position;
    _command.OriMode = static_cast<USINT>(_parCmd.OriMode);
    _command.DetectionMode = static_cast<USINT>(_parCmd.DetectionMode);
    _command.Manipulation = _parCmd.Manipulation;
    _command.Reserve = 0;
    _command.DetectionVector = _parCmd.DetectionVector;
    _command.ConfigMode = ArmConfigParameterToBytes(_parCmd.ConfigMode);
    _command.TurnMode = static_cast<USINT>(_parCmd.TurnMode);

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VelocityRate
        CreateCommandPayload.AddUint(_command.VelocityRate);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AccelerationRate
        CreateCommandPayload.AddUint(_command.AccelerationRate);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DecelerationRate
        CreateCommandPayload.AddUint(_command.DecelerationRate);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.JerkRate
        CreateCommandPayload.AddUint(_command.JerkRate);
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
        // add command.Position.X
        CreateCommandPayload.AddReal(_command.Position.X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.Y
        CreateCommandPayload.AddReal(_command.Position.Y);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.Z
        CreateCommandPayload.AddReal(_command.Position.Z);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.Rx
        CreateCommandPayload.AddReal(_command.Position.Rx);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.Ry
        CreateCommandPayload.AddReal(_command.Position.Ry);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.Rz
        CreateCommandPayload.AddReal(_command.Position.Rz);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.Config
        CreateCommandPayload.AddArmConfig(_command.Position.Config);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.TurnNumber
        CreateCommandPayload.AddTurnNumber(_command.Position.TurnNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.E1
        CreateCommandPayload.AddReal(_command.Position.E1);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.OriMode
        CreateCommandPayload.AddUsint(_command.OriMode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DetectionMode
        CreateCommandPayload.AddUsint(_command.DetectionMode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Manipulation
        CreateCommandPayload.AddBool(_command.Manipulation);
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
        // add command.DetectionVector[0]
        CreateCommandPayload.AddReal(_command.DetectionVector[0]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DetectionVector[1]
        CreateCommandPayload.AddReal(_command.DetectionVector[1]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DetectionVector[2]
        CreateCommandPayload.AddReal(_command.DetectionVector[2]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DetectionVector[3]
        CreateCommandPayload.AddReal(_command.DetectionVector[3]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DetectionVector[4]
        CreateCommandPayload.AddReal(_command.DetectionVector[4]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DetectionVector[5]
        CreateCommandPayload.AddReal(_command.DetectionVector[5]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ConfigMode[0]
        CreateCommandPayload.AddByte(_command.ConfigMode[0]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ConfigMode[1]
        CreateCommandPayload.AddByte(_command.ConfigMode[1]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.TurnMode
        CreateCommandPayload.AddUsint(_command.TurnMode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.E2
        CreateCommandPayload.AddReal(_command.Position.E2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.E3
        CreateCommandPayload.AddReal(_command.Position.E3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.E4
        CreateCommandPayload.AddReal(_command.Position.E4);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.E5
        CreateCommandPayload.AddReal(_command.Position.E5);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Position.E6
        CreateCommandPayload.AddReal(_command.Position.E6);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_SearchHardStopFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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
    // Create log entry for VelocityRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VelocityRate = {1}", INT_TO_STRING(_command.VelocityRate));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AccelerationRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AccelerationRate = {1}", INT_TO_STRING(_command.AccelerationRate));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DecelerationRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DecelerationRate = {1}", INT_TO_STRING(_command.DecelerationRate));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for JerkRate
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.JerkRate = {1}", INT_TO_STRING(_command.JerkRate));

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
    // Create log entry for Position.X
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.X = {1}", REAL_TO_STRING(_command.Position.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Y
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.Y = {1}", REAL_TO_STRING(_command.Position.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Z
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.Z = {1}", REAL_TO_STRING(_command.Position.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Rx
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.Rx = {1}", REAL_TO_STRING(_command.Position.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Ry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.Ry = {1}", REAL_TO_STRING(_command.Position.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Rz
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.Rz = {1}", REAL_TO_STRING(_command.Position.Rz));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Config
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.Config = {1}", ARM_CONFIG_TO_STRING(_command.Position.Config));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.TurnNumber[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.TurnNumber[0] = {1}", INT_TO_STRING(CombineHalfSints(_command.Position.TurnNumber.J2Turns, _command.Position.TurnNumber.J1Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.TurnNumber[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.TurnNumber[1] = {1}", INT_TO_STRING(CombineHalfSints(_command.Position.TurnNumber.J4Turns, _command.Position.TurnNumber.J3Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.TurnNumber[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.TurnNumber[2] = {1}", INT_TO_STRING(CombineHalfSints(_command.Position.TurnNumber.J6Turns, _command.Position.TurnNumber.J5Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.TurnNumber[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.TurnNumber[3] = {1}", INT_TO_STRING(_command.Position.TurnNumber.E1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.E1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.E1 = {1}", REAL_TO_STRING(_command.Position.E1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for OriMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.OriMode = {1}", ORI_MODE_TO_STRING(static_cast<OriMode>(_command.OriMode)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DetectionMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DetectionMode = {1}", DETECTION_MODE_TO_STRING(static_cast<DetectionMode>(_command.DetectionMode)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Manipulation
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Manipulation = {1}", BOOL_TO_STRING(_command.Manipulation));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Reserve = {1}", INT_TO_STRING(_command.Reserve));

    // Create log entry for DetectionVector[x]
    for (_idx = 0; _idx <= 5; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.DetectionVector
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DetectionVector[{2}] = {1}", REAL_TO_STRING(_command.DetectionVector[_idx]), INT_TO_STRING(_idx));
    }

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ConfigMode[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ConfigMode[0] = {1}", BYTE_TO_STRING_BIN(_command.ConfigMode[0]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ConfigMode[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ConfigMode[1] = {1}", BYTE_TO_STRING_BIN(_command.ConfigMode[1]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for TurnMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.TurnMode = {1}", TURN_MODE_TO_STRING(static_cast<TurnMode>(_command.TurnMode)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.E2
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.E2 = {1}", REAL_TO_STRING(_command.Position.E2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.E3
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.E3 = {1}", REAL_TO_STRING(_command.Position.E3));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.E4
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.E4 = {1}", REAL_TO_STRING(_command.Position.E4));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.E5
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.E5 = {1}", REAL_TO_STRING(_command.Position.E5));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.E6
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Position.E6 = {1}", REAL_TO_STRING(_command.Position.E6));
}

BOOL MC_SearchHardStopFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_SearchHardStopFB");

    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    Priority = PriorityLevel::NORMAL;
    AbortingMode = ::srci::AbortingMode::BUFFER;
    SequenceFlag = ::srci::SequenceFlag::PRIMARY_SEQUENCE;
    return FB_init;
}

void MC_SearchHardStopFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(SearchHardStopOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.InClamping = _response.InClamping;
        OutCmd.Progress = PERCENT_UINT_TO_REAL(_response.Progress, true);
        OutCmd.RemainingDistance = _response.RemainingDistance;
    }
}

DINT MC_SearchHardStopFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(SearchHardStopOutCmd)));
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

void MC_SearchHardStopFB::OnUpdateStateFlags(CmdMessageState State) {
    // reset Active flag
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

DINT MC_SearchHardStopFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(SearchHardStopRecvData)));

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
        // Get Response.InClamping
        _response.InClamping = ResponseData.GetBool();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_SearchHardStopFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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
    // Create log entry for InClamping
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.InClamping = {1}", BOOL_TO_STRING(_response.InClamping));
}

DINT MC_SearchHardStopFB::Reset() {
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
