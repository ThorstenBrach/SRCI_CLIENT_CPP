// SRCI Robot Library - C++ client: MC_CreateSplineFB (ST source: POUs/Spline/MC_CreateSpline/MC_CreateSplineFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Spline/MC_CreateSpline/MC_CreateSplineFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/CombineHalfSints.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_UINT.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_ELBOW_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_SHOULDER_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ARM_CONFIG_WRIST_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SPLINE_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_CreateSplineFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_CreateSplineFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, UDINT(sizeof(CreateSplineSendData)), BYTE> Payload = ARRAY<1, UDINT(sizeof(CreateSplineSendData)), BYTE>();
    // Null Byte array
    ARRAY<1, UDINT(sizeof(CreateSplineSendData)), BYTE> Null = ARRAY<1, UDINT(sizeof(CreateSplineSendData)), BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, UDINT(sizeof(CreateSplineSendData)), BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(CreateSplineSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, UDINT(sizeof(CreateSplineSendData)), BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, UDINT(sizeof(CreateSplineSendData)), BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_CreateSplineFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.CreateSpline;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_CreateSplineFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(CreateSplineParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(CreateSplineParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_CreateSplineFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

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
    if (_pointCount == 0) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessage(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SplineData: no spline point defined");
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_CreateSplineFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // internal index for loops
    DINT _idx = 0;
    // set command parameter
    _command.CmdTyp = CmdType::CreateSpline;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.Mode = static_cast<UINT>(_parCmd.Mode);
    _command.SplineID = _parCmd.SplineID;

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
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Mode
        CreateCommandPayload.AddUint(_command.Mode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.SplineID
        CreateCommandPayload.AddSint(_command.SplineID);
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

void MC_CreateSplineFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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
    // Create log entry for SplineID
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SplineID = {1}", INT_TO_STRING(_command.SplineID));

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

BOOL MC_CreateSplineFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_CreateSplineFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

DINT MC_CreateSplineFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(CreateSplineOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // init parameter sequence
                    _command.ParSeq = 1;
                    // first spline point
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
                // the next spline point is sent when the last one is done
                if ((_response.State == CmdMessageState::DONE) && (_pointIndex < _pointCount)) {
                    _pointIndex = static_cast<DINT>(LINT(_pointIndex) + 1);
                    _rspHeader.State = CmdMessageState::EMPTY;
                    CommandData = this->CreateCommandPayload(AxesGroup);
                    _uniqueID = AxesGroup.Acyclic.ActiveCommandRegister.AddCmd(this);
                    SetTimeout(_timeoutCmd, &_timerCmd);
                    return OnExecRun;
                }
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

void MC_CreateSplineFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_CreateSplineFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(CreateSplineRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_CreateSplineFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for no parameter
    this->CreateLogMessage(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "This command has no parameter to parse...");
}

DINT MC_CreateSplineFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    return Reset;
}

}  // namespace srci
