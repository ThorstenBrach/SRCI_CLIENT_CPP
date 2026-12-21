// SRCI Robot Library - C++ client: MC_CalculateFrameFB (ST source: POUs/Calculation/MC_CalculateFrame/MC_CalculateFrameFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Calculation/MC_CalculateFrame/MC_CalculateFrameFB.hpp"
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
#include "srci/functions/Convert/TO_STRING/FRAME_CALCULATION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_DATE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_TIME_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_CalculateFrameFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_CalculateFrameFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 72, BYTE> Payload = ARRAY<1, 72, BYTE>();
    // Null Byte array
    ARRAY<1, 72, BYTE> Null = ARRAY<1, 72, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 72, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(CalculateFrameSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 72, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 72, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_CalculateFrameFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.CalculateFrame;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_CalculateFrameFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(CalculateFrameParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(CalculateFrameParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_CalculateFrameFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.Mode valid ?
    if (((ParCmd.Mode != FrameCalculationMode::THREE_POINT_METHOD) && (ParCmd.Mode != FrameCalculationMode::FOUR_POINT_METHOD)) && (ParCmd.Mode != FrameCalculationMode::ONE_POINT_METHOD)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_FRAMECALCULATIONMODE_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Mode = {1}", FRAME_CALCULATION_MODE_TO_STRING(ParCmd.Mode));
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

    // Check ParCmd.Position_X.X valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.X = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.X));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Y valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Y = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Z valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Z = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Rx valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Ry valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Rz valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.E1 valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.E2 valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.E3 valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.E4 valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.E5 valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.E6 valid ?
    if (SysDepIsValidReal(ParCmd.Position_X.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_X.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Config.Shoulder valid ?
    if (((((ParCmd.Position_X.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.Position_X.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.Position_X.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.Position_X.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.Position_X.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.Position_X.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Config.Elbow valid ?
    if (((((ParCmd.Position_X.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.Position_X.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.Position_X.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.Position_X.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.Position_X.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.Position_X.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_X.Config.Wrist valid ?
    if (((((ParCmd.Position_X.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.Position_X.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.Position_X.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.Position_X.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.Position_X.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_X.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.Position_X.Config.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.X valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.X = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.X));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Y valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Y = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Z valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Z = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Rx valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Ry valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Rz valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.E1 valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.E2 valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.E3 valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.E4 valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.E5 valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.E6 valid ?
    if (SysDepIsValidReal(ParCmd.Position_XY.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.Position_XY.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Config.Shoulder valid ?
    if (((((ParCmd.Position_XY.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.Position_XY.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.Position_XY.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.Position_XY.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.Position_XY.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.Position_XY.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Config.Elbow valid ?
    if (((((ParCmd.Position_XY.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.Position_XY.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.Position_XY.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.Position_XY.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.Position_XY.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.Position_XY.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.Position_XY.Config.Wrist valid ?
    if (((((ParCmd.Position_XY.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.Position_XY.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.Position_XY.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.Position_XY.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.Position_XY.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Position_XY.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.Position_XY.Config.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.X valid ?
    if (SysDepIsValidReal(ParCmd.Origin.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.X = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.X));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Y valid ?
    if (SysDepIsValidReal(ParCmd.Origin.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Y = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Z valid ?
    if (SysDepIsValidReal(ParCmd.Origin.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Z = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Rx valid ?
    if (SysDepIsValidReal(ParCmd.Origin.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Ry valid ?
    if (SysDepIsValidReal(ParCmd.Origin.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Rz valid ?
    if (SysDepIsValidReal(ParCmd.Origin.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.E1 valid ?
    if (SysDepIsValidReal(ParCmd.Origin.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.E2 valid ?
    if (SysDepIsValidReal(ParCmd.Origin.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.E3 valid ?
    if (SysDepIsValidReal(ParCmd.Origin.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.E4 valid ?
    if (SysDepIsValidReal(ParCmd.Origin.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.E5 valid ?
    if (SysDepIsValidReal(ParCmd.Origin.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.E6 valid ?
    if (SysDepIsValidReal(ParCmd.Origin.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.Origin.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Config.Shoulder valid ?
    if (((((ParCmd.Origin.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.Origin.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.Origin.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.Origin.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.Origin.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.Origin.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Config.Elbow valid ?
    if (((((ParCmd.Origin.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.Origin.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.Origin.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.Origin.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.Origin.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.Origin.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.Origin.Config.Wrist valid ?
    if (((((ParCmd.Origin.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.Origin.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.Origin.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.Origin.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.Origin.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Origin.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.Origin.Config.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.X valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.X = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.X));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Y valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Y = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Z valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Z = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Rx valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Ry valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Rz valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.E1 valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.E2 valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.E3 valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.E4 valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.E5 valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.E6 valid ?
    if (SysDepIsValidReal(ParCmd.OriginShift.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.OriginShift.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Config.Shoulder valid ?
    if (((((ParCmd.OriginShift.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.OriginShift.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.OriginShift.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.OriginShift.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.OriginShift.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.OriginShift.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Config.Elbow valid ?
    if (((((ParCmd.OriginShift.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.OriginShift.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.OriginShift.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.OriginShift.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.OriginShift.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.OriginShift.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.OriginShift.Config.Wrist valid ?
    if (((((ParCmd.OriginShift.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.OriginShift.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.OriginShift.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.OriginShift.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.OriginShift.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OriginShift.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.OriginShift.Config.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferenceFrame valid ?
    if ((ParCmd.ReferenceFrame < 0) || (ParCmd.ReferenceFrame > 254)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferenceFrame = {1}", INT_TO_STRING(ParCmd.ReferenceFrame));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_CalculateFrameFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::CalculateFrame;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.FrameNo = _parCmd.FrameNo;
    _command.DataIndex = _dataIndex;
    _command.DataComplete = set_bit(_command.DataComplete, 0, _dataComplete);
    _command.Reserve = 0;
    _command.FrameNo = _parCmd.FrameNo;
    _command.ReferenceFrame = _parCmd.ReferenceFrame;
    _command.Mode = static_cast<SINT>(_parCmd.Mode);

    switch (_parCmd.Mode) {

        case FrameCalculationMode::THREE_POINT_METHOD: {
            switch (_dataIndex) {

                case 1: {
                    _command.Position = _parCmd.Origin;
                    break;
                }
                case 2: {
                    _command.Position = _parCmd.Position_X;
                    break;
                }
                case 3: {
                    _command.Position = _parCmd.Position_XY;
                    break;
                }
                default: {
                    break;
                }
            }
            break;
        }

        case FrameCalculationMode::FOUR_POINT_METHOD: {
            switch (_dataIndex) {

                case 1: {
                    _command.Position = _parCmd.Origin;
                    break;
                }
                case 2: {
                    _command.Position = _parCmd.Position_X;
                    break;
                }
                case 3: {
                    _command.Position = _parCmd.Position_XY;
                    break;
                }
                case 4: {
                    _command.Position = _parCmd.OriginShift;
                    break;
                }
                default: {
                    break;
                }
            }
            break;
        }

        case FrameCalculationMode::ONE_POINT_METHOD: {
            _command.Position = _parCmd.Origin;
            break;
        }
        default: {
            break;
        }
    }

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DataIndex
        CreateCommandPayload.AddUsint(_command.DataIndex);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DataComplete
        CreateCommandPayload.AddByte(_command.DataComplete);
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
        // add command.FrameNo
        CreateCommandPayload.AddUsint(_command.FrameNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferenceFrame
        CreateCommandPayload.AddUsint(_command.ReferenceFrame);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Mode
        CreateCommandPayload.AddSint(_command.Mode);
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

void MC_CalculateFrameFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataIndex
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DataIndex = {1}", INT_TO_STRING(_command.DataIndex));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataComplete
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DataComplete = {1}", INT_TO_STRING(_command.DataComplete));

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
    // Create log entry for FrameNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.FrameNo = {1}", INT_TO_STRING(_command.FrameNo));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferenceFrame
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferenceFrame = {1}", INT_TO_STRING(_command.ReferenceFrame));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Mode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Mode = {1}", FRAME_CALCULATION_MODE_TO_STRING(static_cast<FrameCalculationMode>(_command.Mode)));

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
    // Create log entry for Position.Config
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

BOOL MC_CalculateFrameFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_CalculateFrameFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_CalculateFrameFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(CalculateFrameOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.IEC_Date = _response.IEC_Date;
        OutCmd.IEC_TIME = _response.IEC_TIME;
        OutCmd.ReferenceFrame = _response.ReferenceFrame;
        OutCmd.Position = _response.Position;
    }
}

DINT MC_CalculateFrameFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(CalculateFrameOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // init parameter sequence
                    _command.ParSeq = 1;
                    // set timeout
                    SetTimeout(_timeoutCmd, &_timerCmd);
                    // inc step counter
                    _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                }
            }
            break;
        }

        case 1: {
            _dataIndex = static_cast<USINT>(_dataIndex + 1);

            switch (_parCmd.Mode) {
                case FrameCalculationMode::ONE_POINT_METHOD: {
                    _dataComplete = _dataIndex >= 1;
                    break;
                }
                case FrameCalculationMode::THREE_POINT_METHOD: {
                    _dataComplete = _dataIndex >= 3;
                    break;
                }
                case FrameCalculationMode::FOUR_POINT_METHOD: {
                    _dataComplete = _dataIndex >= 4;
                    break;
                }
                default: {
                    break;
                }
            }

            // create command data
            CommandData = this->CreateCommandPayload(AxesGroup);
            // Add command to active command register
            _uniqueID = AxesGroup.Acyclic.ActiveCommandRegister.AddCmd(this);
            // set timeout
            SetTimeout(_timeoutCmd, &_timerCmd);
            // inc step counter
            _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            break;
        }

        case 2: {
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;
                // update state flags
                this->OnUpdateStateFlags(_response.State);
                // update state flags
                this->OnApplyOutCmd(_response.State);

                // Done, Aborted or Error ?
                if (_response.State >= CmdMessageState::DONE) {
                    if (_dataComplete || (_response.State == CmdMessageState::ABORTED)) {
                        // set timeout
                        SetTimeout(_timeoutCmd, &_timerCmd);
                        // inc step counter
                        _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                    } else {
                        // set timeout
                        SetTimeout(_timeoutCmd, &_timerCmd);
                        // dec step counter
                        _stepCmd = static_cast<DINT>(LINT(_stepCmd) - 1);
                    }
                }
            }
            break;
        }

        case 3: {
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

void MC_CalculateFrameFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_CalculateFrameFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(CalculateFrameRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.IEC_Date
        _response.IEC_Date = ResponseData.GetIecDate();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.IEC_TIME
        _response.IEC_TIME = ResponseData.GetIecTime();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.ReferenceFrame
        _response.ReferenceFrame = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.Reserve
        _response.Reserve = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.Position.X
        _response.Position.X = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.Position.Y
        _response.Position.Y = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.Position.Z
        _response.Position.Z = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.Position.Rx
        _response.Position.Rx = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.Position.Ry
        _response.Position.Ry = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get response.Position.Rz
        _response.Position.Rz = ResponseData.GetReal();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_CalculateFrameFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for IEC_Date
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.IEC_Date = {1}", IEC_DATE_TO_STRING(_response.IEC_Date));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for IEC_TIME
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.IEC_TIME = {1}", IEC_TIME_TO_STRING(_response.IEC_TIME));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferenceFrame
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ReferenceFrame = {1}", INT_TO_STRING(_response.ReferenceFrame));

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
    // Create log entry for Position.X
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Position.X = {1}", REAL_TO_STRING(_response.Position.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Y
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Position.Y = {1}", REAL_TO_STRING(_response.Position.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Z
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Position.Z = {1}", REAL_TO_STRING(_response.Position.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Rx
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Position.Rx = {1}", REAL_TO_STRING(_response.Position.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Ry
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Position.Ry = {1}", REAL_TO_STRING(_response.Position.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Position.Rz
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Position.Rz = {1}", REAL_TO_STRING(_response.Position.Rz));
}

DINT MC_CalculateFrameFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    return Reset;
}

}  // namespace srci
