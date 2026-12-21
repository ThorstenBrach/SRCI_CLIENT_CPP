// SRCI Robot Library - C++ client: MC_DynamicSplineFB (ST source: POUs/Spline/MC_DynamicSpline/MC_DynamicSplineFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Spline/MC_DynamicSpline/MC_DynamicSplineFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/CombineHalfSints.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_UINT.hpp"
#include "srci/functions/Convert/TO_STRING/ABORTING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_ELBOW_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/BLENDING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SPLINE_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_DynamicSplineFB::operator()() {
    RobotLibraryBaseEnableFB::operator()();
}

BOOL MC_DynamicSplineFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, UDINT(sizeof(DynamicSplineSendData)), BYTE> Payload = ARRAY<1, UDINT(sizeof(DynamicSplineSendData)), BYTE>();
    // Null Byte array
    ARRAY<1, UDINT(sizeof(DynamicSplineSendData)), BYTE> Null = ARRAY<1, UDINT(sizeof(DynamicSplineSendData)), BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, UDINT(sizeof(DynamicSplineSendData)), BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(DynamicSplineSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, UDINT(sizeof(DynamicSplineSendData)), BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, UDINT(sizeof(DynamicSplineSendData)), BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_DynamicSplineFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.DynamicSpline;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseEnableFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_DynamicSplineFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(DynamicSplineParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(DynamicSplineParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_DynamicSplineFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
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

    // Check ParCmd.BlendingMode valid ?
    if (((((((ParCmd.BlendingMode != BlendingMode::EXACT_STOP) && (ParCmd.BlendingMode != BlendingMode::DEFINED_VELOCITY)) && (ParCmd.BlendingMode != BlendingMode::CORNER_DISTANCE)) && (ParCmd.BlendingMode != BlendingMode::MAX_CORNER_DEVIATION)) && (ParCmd.BlendingMode != BlendingMode::CORNER_DISTANCE_2R)) && (ParCmd.BlendingMode != BlendingMode::RAMP_OVERLAP)) && (ParCmd.BlendingMode != BlendingMode::CORNER_DISTANCE_1R)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.BlendingMode = {1}", BLENDING_MODE_TO_STRING(ParCmd.BlendingMode));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 1; ++_idx) {
        // Check ParCmd.BlendingParameter valid ?
        if (SysDepIsValidReal(ParCmd.BlendingParameter[_idx]) == false) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            // blending parameter error instead of the jerk error, log the blending parameter, leave the method
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.BlendingParameter[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.BlendingParameter[_idx]), INT_TO_STRING(_idx));
            return CheckParameterValid;
        }
    }

    // Check ParCmd.Mode valid ?
    if (((((ParCmd.Mode != SplineMode::DISCRETE_POINTS) && (ParCmd.Mode != SplineMode::BEZIER_SPLINE)) && (ParCmd.Mode != SplineMode::B_SPLINES)) && (ParCmd.Mode != SplineMode::CUBIC_HERMITE_SPLINE)) && (ParCmd.Mode != SplineMode::C_SPLINES)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Mode = {1}", SPLINE_MODE_TO_STRING(ParCmd.Mode));
        return CheckParameterValid;
    }

    {
        const LINT end_1 = RobotLibraryParameter::SPLINE_DATA_MAX;
        for (_idx = 1; _idx <= end_1; ++_idx) {
            // Check ParCmd.SplineData[x].Position.X valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.X) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.[{2}].Position.X = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.X), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Y valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.Y) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Y = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.Y), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Z valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.Z) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Z = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.Z));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Rx valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.Rx) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.Rx), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Ry valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.Ry) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.Ry), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Rz valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.Rz) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.Rz), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.E1 valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.E1) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.E1), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.E2 valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.E2) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.E2), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[_idx].Position.E3 valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.E3) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.E3), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.E4 valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.E4) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.E4), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.E5 valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.E5) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.E5), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.E6 valid ?
            if (SysDepIsValidReal(ParCmd.SplineData[_idx].Position.E6) == false) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].Position.E6), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Config.Shoulder valid ?
            if (((((ParCmd.SplineData[_idx].Position.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.SplineData[_idx].Position.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.SplineData[_idx].Position.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.SplineData[_idx].Position.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.SplineData[_idx].Position.Config.Shoulder != ArmConfigShoulder::FRONT)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.SplineData[_idx].Position.Config.Shoulder), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Config.Elbow valid ?
            if (((((ParCmd.SplineData[_idx].Position.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.SplineData[_idx].Position.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.SplineData[_idx].Position.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.SplineData[_idx].Position.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.SplineData[_idx].Position.Config.Elbow != ArmConfigElbow::UP)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.SplineData[_idx].Position.Config.Elbow), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].Position.Config.Wrist valid ?
            if (((((ParCmd.SplineData[_idx].Position.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.SplineData[_idx].Position.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.SplineData[_idx].Position.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.SplineData[_idx].Position.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.SplineData[_idx].Position.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].Position.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.SplineData[_idx].Position.Config.Wrist), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].VelocityRate valid ?
            // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
            // every value < 0 is the default
            if ((SysDepIsValidReal(ParCmd.SplineData[_idx].VelocityRate) == false) || (ParCmd.SplineData[_idx].VelocityRate > 100)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_VELOCITY_INVALID), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].VelocityRate = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].VelocityRate), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].AccelerationRate valid ?
            // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
            // every value < 0 is the default
            if ((SysDepIsValidReal(ParCmd.SplineData[_idx].AccelerationRate) == false) || (ParCmd.SplineData[_idx].AccelerationRate > 100)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_ACCELERATION_INVALID), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].AccelerationRate = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].AccelerationRate), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].DecelerationRate valid ?
            // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
            // every value < 0 is the default
            if ((SysDepIsValidReal(ParCmd.SplineData[_idx].DecelerationRate) == false) || (ParCmd.SplineData[_idx].DecelerationRate > 100)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_DECELERATION_INVALID), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].DecelerationRate = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].DecelerationRate), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].JerkRate valid ?
            // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
            // every value < 0 is the default
            if ((SysDepIsValidReal(ParCmd.SplineData[_idx].JerkRate) == false) || (ParCmd.SplineData[_idx].JerkRate > 100)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_JERK_INVALID), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].JerkRate = {1}", VALID_REAL_TO_STRING(ParCmd.SplineData[_idx].JerkRate), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].ToolNo valid ?
            if ((ParCmd.SplineData[_idx].ToolNo < 0) || (ParCmd.SplineData[_idx].ToolNo > 254)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].ToolNo = {1}", INT_TO_STRING(ParCmd.SplineData[_idx].ToolNo), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].FrameNo valid ?
            if ((ParCmd.SplineData[_idx].FrameNo < 0) || (ParCmd.SplineData[_idx].FrameNo > 254)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].FrameNo = {1}", INT_TO_STRING(ParCmd.SplineData[_idx].FrameNo), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }

            // Check ParCmd.SplineData[x].MoveTime valid ?
            // sent as UINT [ms]
            if ((ParCmd.SplineData[_idx].MoveTime < 0U) || (ParCmd.SplineData[_idx].MoveTime > 65535U)) {
                // Parameter not valid
                CheckParameterValid = false;
                // Set error
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
                // Create log entry
                this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData[{2}].MoveTime = {1}", TIME_TO_STRING(ParCmd.SplineData[_idx].MoveTime), INT_TO_STRING(_idx));
                break;
                return CheckParameterValid;
            }
        }
    }

    // Check ParCmd.StartPosition valid ?
    if ((ParCmd.StartPosition < 0) || (ParCmd.StartPosition > RobotLibraryParameter::SPLINE_DATA_MAX)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.StartPosition = {1}", INT_TO_STRING(ParCmd.StartPosition));
        return CheckParameterValid;
    }

    // number of spline points = highest index of a point that is not empty
    _pointCount = 0;
    {
        const LINT end_2 = RobotLibraryParameter::SPLINE_DATA_MAX;
        for (_idx = 1; _idx <= end_2; ++_idx) {
            if (SysDepMemCmp(adr(&ParCmd.SplineData[_idx]), adr(&_emptyPoint), UDINT(sizeof(SplineData))) != RobotLibraryConstants::OK) {
                _pointCount = _idx;
            }
        }
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_DynamicSplineFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // internal index for loops
    DINT _idx = 0;
    // set command parameter
    _command.CmdTyp = CmdType::DynamicSpline;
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
    _command.Mode = static_cast<UINT>(_parCmd.Mode);
    _command.BlendingMode = static_cast<USINT>(_parCmd.BlendingMode);
    _command.BlendingParameter = _parCmd.BlendingParameter;
    _command.MoveTime = convert<UINT>(_parCmd.MoveTime);
    _command.StartPosition = _parCmd.StartPosition;

    {
        const LINT end_1 = RobotLibraryParameter::SPLINE_DATA_MAX;
        for (_idx = 1; _idx <= end_1; ++_idx) {
            _command.SplineData[_idx].VelocityRate = REAL_TO_PERCENT_UINT(_parCmd.SplineData[_idx].VelocityRate, false);
            _command.SplineData[_idx].AccelerationRate = REAL_TO_PERCENT_UINT(_parCmd.SplineData[_idx].AccelerationRate, false);
            _command.SplineData[_idx].DecelerationRate = REAL_TO_PERCENT_UINT(_parCmd.SplineData[_idx].DecelerationRate, true);
            _command.SplineData[_idx].JerkRate = REAL_TO_PERCENT_UINT(_parCmd.SplineData[_idx].JerkRate, true);
            _command.SplineData[_idx].ToolNo = _parCmd.SplineData[_idx].ToolNo;
            _command.SplineData[_idx].FrameNo = _parCmd.SplineData[_idx].FrameNo;
            _command.SplineData[_idx].Position = _parCmd.SplineData[_idx].Position;
            _command.SplineData[_idx].MoveTime = convert<UINT>(_parCmd.SplineData[_idx].MoveTime);
        }
    }

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseEnableFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Mode
        CreateCommandPayload.AddUint(_command.Mode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.BlendingMode
        CreateCommandPayload.AddUsint(_command.BlendingMode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.BlendingParameter[0]
        CreateCommandPayload.AddReal(_command.BlendingParameter[0]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.BlendingParameter[1]
        CreateCommandPayload.AddReal(_command.BlendingParameter[1]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.MoveTime
        CreateCommandPayload.AddUint(_command.MoveTime);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.StartPosition
        CreateCommandPayload.AddInt(_command.StartPosition);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // one spline point per command
    {
        const LINT end_2 = _pointIndex;
        for (_idx = _pointIndex; _idx <= end_2; ++_idx) {
            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.VelocityRate
                CreateCommandPayload.AddUint(_command.SplineData[_idx].VelocityRate);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.AccelerationRate
                CreateCommandPayload.AddUint(_command.SplineData[_idx].AccelerationRate);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.DecelerationRate
                CreateCommandPayload.AddUint(_command.SplineData[_idx].DecelerationRate);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.JerkRate
                CreateCommandPayload.AddUint(_command.SplineData[_idx].JerkRate);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.ToolNo
                CreateCommandPayload.AddUsint(_command.SplineData[_idx].ToolNo);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.FrameNo
                CreateCommandPayload.AddUsint(_command.SplineData[_idx].FrameNo);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.X
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.X);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.Y
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.Y);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.Z
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.Z);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.Rx
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.Rx);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.Ry
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.Ry);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.Rz
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.Rz);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.Config
                CreateCommandPayload.AddArmConfig(_command.SplineData[_idx].Position.Config);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.TurnNumber
                CreateCommandPayload.AddTurnNumber(_command.SplineData[_idx].Position.TurnNumber);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.E1
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.E1);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].MoveTime
                CreateCommandPayload.AddUint(_command.SplineData[_idx].MoveTime);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.E2
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.E2);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.E3
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.E3);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.E4
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.E4);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.E5
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.E5);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }

            // Check parameter must be added ?
            if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
                // add command.SplineData[_idx].Position.E6
                CreateCommandPayload.AddReal(_command.SplineData[_idx].Position.E6);
                // inc parameter counter
                _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
            }
        }
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_DynamicSplineFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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
    // Create log entry for Mode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Mode = {1}", SPLINE_MODE_TO_STRING(static_cast<SplineMode>(_command.Mode)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for BlendingMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.BlendingMode = {1}", BLENDING_MODE_TO_STRING(static_cast<BlendingMode>(_command.BlendingMode)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for BlendingParameter[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.BlendingParameter[0] = {1}", REAL_TO_STRING(_command.BlendingParameter[0]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for BlendingParameter[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.BlendingParameter[1] = {1}", REAL_TO_STRING(_command.BlendingParameter[1]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for MoveTime
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.MoveTime = {1}", REAL_TO_STRING(_command.MoveTime));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for StartPosition
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.StartPosition = {1}", INT_TO_STRING(_command.StartPosition));

    // Create log entry for SplineData[x]
    {
        const LINT end_1 = RobotLibraryParameter::SPLINE_DATA_MAX;
        for (_idx = 1; _idx <= end_1; ++_idx) {
            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for VelocityRate
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].VelocityRate = {1}", INT_TO_STRING(_command.SplineData[_idx].VelocityRate), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for AccelerationRate
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].AccelerationRate = {1}", INT_TO_STRING(_command.SplineData[_idx].AccelerationRate), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for DecelerationRate
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].DecelerationRate = {1}", INT_TO_STRING(_command.SplineData[_idx].DecelerationRate), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for JerkRate
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].JerkRate = {1}", INT_TO_STRING(_command.SplineData[_idx].JerkRate), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for ToolNo
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].ToolNo = {1}", INT_TO_STRING(_command.SplineData[_idx].ToolNo), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for FrameNo
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].FrameNo = {1}", INT_TO_STRING(_command.SplineData[_idx].FrameNo), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.X
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.X = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.X), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.Y
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.Y = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.Y), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.Z
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.Z = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.Z), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.Rx
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.Rx = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.Rx), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.Ry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.Ry = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.Ry), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.Rz
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.Rz = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.Rz), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.Config
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.Config = {1}", ARM_CONFIG_TO_STRING(_command.SplineData[_idx].Position.Config), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.TurnNumber[0]
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.TurnNumber[0] = {1}", INT_TO_STRING(CombineHalfSints(_command.SplineData[_idx].Position.TurnNumber.J2Turns, _command.SplineData[_idx].Position.TurnNumber.J1Turns)), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.TurnNumber[1]
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.TurnNumber[1] = {1}", INT_TO_STRING(CombineHalfSints(_command.SplineData[_idx].Position.TurnNumber.J4Turns, _command.SplineData[_idx].Position.TurnNumber.J3Turns)), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.TurnNumber[2]
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.TurnNumber[2] = {1}", INT_TO_STRING(CombineHalfSints(_command.SplineData[_idx].Position.TurnNumber.J6Turns, _command.SplineData[_idx].Position.TurnNumber.J5Turns)), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.TurnNumber[3]
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.TurnNumber[3] = {1}", INT_TO_STRING(_command.SplineData[_idx].Position.TurnNumber.E1Turns), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.E1
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.E1 = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.E1), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for MoveTime
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].MoveTime = {1}", INT_TO_STRING(_command.SplineData[_idx].MoveTime), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.E2
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.E2 = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.E2), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.E3
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.E3 = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.E3), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.E4
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.E4 = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.E4), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.E5
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.E5 = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.E5), INT_TO_STRING(_idx));

            // Return if no parameter is remaining...
            if (ParameterCnt == 0) {
                return;
            }
            // dec remaining parameter(s)
            ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
            // Create log entry for Position.E6
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineData[{2}].Position.E6 = {1}", REAL_TO_STRING(_command.SplineData[_idx].Position.E6), INT_TO_STRING(_idx));
        }
    }
}

BOOL MC_DynamicSplineFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_DynamicSplineFB");

    ExecMode = ExecutionMode::CONTINUOUS;
    Priority = PriorityLevel::NORMAL;
    AbortingMode = ::srci::AbortingMode::BUFFER;
    SequenceFlag = ::srci::SequenceFlag::PRIMARY_SEQUENCE;
    return FB_init;
}

void MC_DynamicSplineFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(DynamicSplineOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.SegmentProgress = _response.SegmentProgress;
        OutCmd.RemainingDistance = _response.RemainingDistance;
        OutCmd.Buffered = _response.Buffered;
        OutCmd.Calculated = _response.Calculated;
        OutCmd.ActiveIndex = _response.ActiveIndex;
        OutCmd.TrajectoryCompleted = _response.TrajectoryCompleted;
    }
}

DINT MC_DynamicSplineFB::OnExecCancel(::srci::AxesGroup& AxesGroup) {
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

DINT MC_DynamicSplineFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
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

DINT MC_DynamicSplineFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    RobotLibraryBaseEnableFB::OnExecRun(AxesGroup);

    switch (_stepCmd) {

        case 0: {
            if (_enable_R.Q && (!Error)) {
                // reset the rising edge
                _enable_R();

                // Check function is supported and parameter are valid ?
                if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // Reset all internal flags
                    this->Reset();
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(DynamicSplineOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // init parameter sequence
                    _command.ParSeq = 1;
                    _pointIndex = 1;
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

void MC_DynamicSplineFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags

    // Update Enable flag
    // enable block, spline points are sent one by one
    Enabled = (State == CmdMessageState::ACTIVE) || (State == CmdMessageState::BUFFERED);
    Active = State == CmdMessageState::ACTIVE;
    // next spline point (the point after the last one is empty: end of the trajectory)
    if ((((_response.ParSeq == _command.ParSeq) && (_pointIndex <= _pointCount)) && (_pointIndex < RobotLibraryParameter::SPLINE_DATA_MAX)) && ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::BUFFERED))) {
        _pointIndex = static_cast<DINT>(LINT(_pointIndex) + 1);
        _parameterUpdateInternal = true;
    }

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

    // parameters acknowledged by the RC also while the function is ACTIVE
    // (response ParSeq = command ParSeq, ParSeq is 4 bit in the telegram)
    if ((State == CmdMessageState::ACTIVE) && (imod(_response.ParSeq, 16) == imod(_command.ParSeq, 16))) {
        ParameterAccepted = true;
    }
}

DINT MC_DynamicSplineFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseEnableFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(DynamicSplineRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Progress
        _response.SegmentProgress = static_cast<REAL>(ResponseData.GetUint());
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
        // Get Response.Buffered
        _response.Buffered = ResponseData.GetInt();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Calculated
        _response.Calculated = ResponseData.GetInt();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.ActiveIndex
        _response.ActiveIndex = ResponseData.GetSint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.TrajectoryCompleted
        _response.TrajectoryCompleted = ResponseData.GetBool();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_DynamicSplineFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SegmentProgress
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.SegmentProgress = {1}", REAL_TO_STRING(_response.SegmentProgress));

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
    // Create log entry for Buffered
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Buffered = {1}", INT_TO_STRING(_response.Buffered));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Calculated
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Calculated = {1}", INT_TO_STRING(_response.Calculated));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ActiveIndex
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ActiveIndex = {1}", INT_TO_STRING(_response.ActiveIndex));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for TrajectoryCompleted
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.TrajectoryCompleted = {1}", BOOL_TO_STRING(_response.TrajectoryCompleted));
}

DINT MC_DynamicSplineFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseEnableFB::Reset();

    Busy = false;
    CommandBuffered = false;
    ParameterAccepted = false;
    return Reset;
}

}  // namespace srci
