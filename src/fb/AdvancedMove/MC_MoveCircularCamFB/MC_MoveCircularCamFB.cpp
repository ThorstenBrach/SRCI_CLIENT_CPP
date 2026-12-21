// SRCI Robot Library - C++ client: MC_MoveCircularCamFB (ST source: POUs/AdvancedMove/MC_MoveCircularCamFB/MC_MoveCircularCamFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/AdvancedMove/MC_MoveCircularCamFB/MC_MoveCircularCamFB.hpp"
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
#include "srci/functions/Convert/TO_STRING/BLENDING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/CIRC_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/CIRC_PLANE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/ORI_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/PATH_CHOICE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/TURN_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_MoveCircularCamFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_MoveCircularCamFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 175, BYTE> Payload = ARRAY<1, 175, BYTE>();
    // Null Byte array
    ARRAY<1, 175, BYTE> Null = ARRAY<1, 175, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 175, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(MoveCircularCamSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 175, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 175, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;

    // payload order differs from the structure layout -> always add the parameter
    CheckAddParameter = true;
    return CheckAddParameter;
}

BOOL MC_MoveCircularCamFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.MoveCircularCam;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_MoveCircularCamFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(MoveCircularCamParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(MoveCircularCamParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_MoveCircularCamFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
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

    // Check ParCmd.CircMode valid ?
    if ((((ParCmd.CircMode != CircMode::BORDER) && (ParCmd.CircMode != CircMode::CENTER)) && (ParCmd.CircMode != CircMode::CENTER_WITH_ANGLE)) && (ParCmd.CircMode != CircMode::RADIUS)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CircMode = {1}", CIRC_MODE_TO_STRING(ParCmd.CircMode));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.X valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.X = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.X));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Y valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Y = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Z valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Z = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Rx valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Ry valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Rz valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.E1 valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.E2 valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.E3 valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.E4 valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.E5 valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.E6 valid ?
    if (SysDepIsValidReal(ParCmd.AuxPoint.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.AuxPoint.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Config.Shoulder valid ?
    if (((((ParCmd.AuxPoint.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.AuxPoint.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.AuxPoint.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.AuxPoint.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.AuxPoint.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.AuxPoint.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Config.Elbow valid ?
    if (((((ParCmd.AuxPoint.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.AuxPoint.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.AuxPoint.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.AuxPoint.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.AuxPoint.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.AuxPoint.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.AuxPoint.Config.Wrist valid ?
    if (((((ParCmd.AuxPoint.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.AuxPoint.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.AuxPoint.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.AuxPoint.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.AuxPoint.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.AuxPoint.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.AuxPoint.Config.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.CircPlane valid ?
    if (((ParCmd.CircPlane != CircPlane::XZ_PLANE) && (ParCmd.CircPlane != CircPlane::YZ_PLANE)) && (ParCmd.CircPlane != CircPlane::XY_PLANE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CircPlane = {1}", CIRC_PLANE_TO_STRING(ParCmd.CircPlane));
        return CheckParameterValid;
    }

    // Check ParCmd.Tolerance valid ?
    if (SysDepIsValidReal(ParCmd.Tolerance) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Tolerance = {1}", VALID_REAL_TO_STRING(ParCmd.Tolerance));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.X valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.X = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.X));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Y valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Y = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Z valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Z = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Rx valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Ry valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Rz valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.E1 valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.E2 valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.E3 valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.E4 valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.E5 valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.E6 valid ?
    if (SysDepIsValidReal(ParCmd.EndPoint.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.EndPoint.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Config.Shoulder valid ?
    if (((((ParCmd.EndPoint.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.EndPoint.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.EndPoint.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.EndPoint.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.EndPoint.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.EndPoint.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Config.Elbow valid ?
    if (((((ParCmd.EndPoint.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.EndPoint.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.EndPoint.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.EndPoint.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.EndPoint.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.EndPoint.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.EndPoint.Config.Wrist valid ?
    if (((((ParCmd.EndPoint.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.EndPoint.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.EndPoint.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.EndPoint.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.EndPoint.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EndPoint.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.EndPoint.Config.Wrist));
        return CheckParameterValid;
    }

    // Check ParCmd.Angle valid ?
    if (SysDepIsValidReal(ParCmd.Angle) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Angle = {1}", VALID_REAL_TO_STRING(ParCmd.Angle));
        return CheckParameterValid;
    }

    // Check ParCmd.PathChoice valid ?
    if ((ParCmd.PathChoice != PathChoice::CLOCKWISE) && (ParCmd.PathChoice != PathChoice::COUNTERCLOCKWISE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.PathChoice = {1}", PATH_CHOICE_TO_STRING(ParCmd.PathChoice));
        return CheckParameterValid;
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

    // Check ParCmd.MoveTime valid ?
    // sent as UINT [ms]
    if ((ParCmd.MoveTime < 0U) || (ParCmd.MoveTime > 65535U)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.MoveTime = {1}", TIME_TO_STRING(ParCmd.MoveTime));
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

    // Check ParCmd.OutputBitmask valid ?
    if ((ParCmd.OutputBitmask < 0) || (ParCmd.OutputBitmask > 255)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.OutputBitmask = {1}", BYTE_TO_STRING_BIN(ParCmd.OutputBitmask));
        return CheckParameterValid;
    }

    // Check ParCmd.Value valid ?
    if ((ParCmd.Value < 0) || (ParCmd.Value > 255)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Value = {1}", BYTE_TO_STRING_BIN(ParCmd.Value));
        return CheckParameterValid;
    }

    // Check ParCmd.RelativePosition
    // -> no plausibility check for boolean
    // Check ParCmd.Value valid ?
    if ((ParCmd.TriggerDelay < 0) || (ParCmd.TriggerDelay > 65535)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.TriggerDelay = {1}", INT_TO_STRING(ParCmd.TriggerDelay));
        return CheckParameterValid;
    }

    // Check ParCmd.TriggerDistance valid ?
    if (SysDepIsValidReal(ParCmd.TriggerDistance) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_JERK_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.TriggerDistance = {1}", VALID_REAL_TO_STRING(ParCmd.TriggerDistance));
        return CheckParameterValid;
    }
    // Check ParCmd.Manipulation
    // -> no plausibility check for boolean
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_MoveCircularCamFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::MoveCircularCam;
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
    _command.BlendingMode = _parCmd.BlendingMode;
    _command.OriMode = _parCmd.OriMode;
    _command.BlendingParameter = _parCmd.BlendingParameter;
    _command.AuxPoint = _parCmd.AuxPoint;
    _command.EndPoint = _parCmd.EndPoint;
    _command.TriggerDelay = _parCmd.TriggerDelay;
    _command.TriggerDistance = _parCmd.TriggerDistance;
    _command.CircMode = _parCmd.CircMode;
    _command.CircPlane = _parCmd.CircPlane;
    _command.Tolerance = _parCmd.Tolerance;
    _command.Angle = _parCmd.Angle;
    _command.PathChoice = bit(_parCmd.PathChoice, 0);
    _command.Index = _parCmd.Index;
    _command.RelativePosition = _parCmd.RelativePosition;
    _command.OutputBitmask = _parCmd.OutputBitmask;
    _command.Value = _parCmd.Value;
    _command.Manipulation = _parCmd.Manipulation;
    _command.ConfigMode = ArmConfigParameterToBytes(_parCmd.ConfigMode);
    _command.TurnMode = _parCmd.TurnMode;
    _command.Reserve = 0;
    _command.MoveTime = convert<UINT>(_parCmd.MoveTime);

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
        // add command.mFrameNo
        CreateCommandPayload.AddUsint(_command.FrameNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.BlendingMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.BlendingMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.OriMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.OriMode));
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
        // add command.AuxPoint.X
        CreateCommandPayload.AddReal(_command.AuxPoint.X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.Y
        CreateCommandPayload.AddReal(_command.AuxPoint.Y);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.Z
        CreateCommandPayload.AddReal(_command.AuxPoint.Z);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.Rx
        CreateCommandPayload.AddReal(_command.AuxPoint.Rx);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.Ry
        CreateCommandPayload.AddReal(_command.AuxPoint.Ry);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.Rz
        CreateCommandPayload.AddReal(_command.AuxPoint.Rz);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.Config
        CreateCommandPayload.AddArmConfig(_command.AuxPoint.Config);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.TurnNumber
        CreateCommandPayload.AddTurnNumber(_command.AuxPoint.TurnNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.E1
        CreateCommandPayload.AddReal(_command.AuxPoint.E1);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.X
        CreateCommandPayload.AddReal(_command.EndPoint.X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.Y
        CreateCommandPayload.AddReal(_command.EndPoint.Y);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.Z
        CreateCommandPayload.AddReal(_command.EndPoint.Z);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.Rx
        CreateCommandPayload.AddReal(_command.EndPoint.Rx);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.Ry
        CreateCommandPayload.AddReal(_command.EndPoint.Ry);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.Rz
        CreateCommandPayload.AddReal(_command.EndPoint.Rz);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.Config
        CreateCommandPayload.AddArmConfig(_command.EndPoint.Config);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.TurnNumber
        CreateCommandPayload.AddTurnNumber(_command.EndPoint.TurnNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.E1
        CreateCommandPayload.AddReal(_command.EndPoint.E1);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.TriggerDelay
        CreateCommandPayload.AddUint(_command.TriggerDelay);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.TriggerDistance
        CreateCommandPayload.AddReal(_command.TriggerDistance);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CircMode
        CreateCommandPayload.AddSint(static_cast<SINT>(_command.CircMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CircPlane
        CreateCommandPayload.AddSint(static_cast<SINT>(_command.CircPlane));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Tolerance
        CreateCommandPayload.AddReal(_command.Tolerance);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Angle
        CreateCommandPayload.AddReal(_command.Angle);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.PathChoice
        CreateCommandPayload.AddBool(_command.PathChoice);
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
        // add command.RelativePosition
        CreateCommandPayload.AddBool(_command.RelativePosition);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.OutputBitmask
        CreateCommandPayload.AddByte(_command.OutputBitmask);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Value
        CreateCommandPayload.AddByte(_command.Value);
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
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.TurnMode));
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
    CreateCommandPayload.AddUint(_command.MoveTime);
    _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.E2
        CreateCommandPayload.AddReal(_command.AuxPoint.E2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.E3
        CreateCommandPayload.AddReal(_command.AuxPoint.E3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.E4
        CreateCommandPayload.AddReal(_command.AuxPoint.E4);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.E5
        CreateCommandPayload.AddReal(_command.AuxPoint.E5);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.AuxPoint.E6
        CreateCommandPayload.AddReal(_command.AuxPoint.E6);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.E2
        CreateCommandPayload.AddReal(_command.EndPoint.E2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.E3
        CreateCommandPayload.AddReal(_command.EndPoint.E3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.E4
        CreateCommandPayload.AddReal(_command.EndPoint.E4);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.E5
        CreateCommandPayload.AddReal(_command.EndPoint.E5);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.EndPoint.E6
        CreateCommandPayload.AddReal(_command.EndPoint.E6);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_MoveCircularCamFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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
    // Create log entry for BlendingMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.BlendingMode = {1}", BLENDING_MODE_TO_STRING(_command.BlendingMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for OriMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.OriMode = {1}", ORI_MODE_TO_STRING(_command.OriMode));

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
    // Create log entry for AuxPoint.X
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.X = {1}", REAL_TO_STRING(_command.AuxPoint.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.Y
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.Y = {1}", REAL_TO_STRING(_command.AuxPoint.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.Z
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.Z = {1}", REAL_TO_STRING(_command.AuxPoint.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.Rx
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.Rx = {1}", REAL_TO_STRING(_command.AuxPoint.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.Ry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.Ry = {1}", REAL_TO_STRING(_command.AuxPoint.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.Rz
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.Rz = {1}", REAL_TO_STRING(_command.AuxPoint.Rz));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.Config
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.Config = {1}", ARM_CONFIG_TO_STRING(_command.AuxPoint.Config));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.Reserve
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.Config = {1}", INT_TO_STRING(_command.Reserve));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.TurnNumber[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.TurnNumber[0] = {1}", INT_TO_STRING(CombineHalfSints(_command.AuxPoint.TurnNumber.J2Turns, _command.AuxPoint.TurnNumber.J1Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.TurnNumber[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.TurnNumber[1] = {1}", INT_TO_STRING(CombineHalfSints(_command.AuxPoint.TurnNumber.J4Turns, _command.AuxPoint.TurnNumber.J3Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.TurnNumber[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.TurnNumber[2] = {1}", INT_TO_STRING(CombineHalfSints(_command.AuxPoint.TurnNumber.J6Turns, _command.AuxPoint.TurnNumber.J5Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.TurnNumber[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.TurnNumber[3] = {1}", INT_TO_STRING(_command.AuxPoint.TurnNumber.E1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.E1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.E1 = {1}", REAL_TO_STRING(_command.AuxPoint.E1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.X
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.X = {1}", REAL_TO_STRING(_command.EndPoint.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.Y
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.Y = {1}", REAL_TO_STRING(_command.EndPoint.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.Z
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.Z = {1}", REAL_TO_STRING(_command.EndPoint.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.Rx
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.Rx = {1}", REAL_TO_STRING(_command.EndPoint.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.Ry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.Ry = {1}", REAL_TO_STRING(_command.EndPoint.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.Rz
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.Rz = {1}", REAL_TO_STRING(_command.EndPoint.Rz));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.Config
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.Config = {1}", ARM_CONFIG_TO_STRING(_command.EndPoint.Config));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.Reserve
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.Config = {1}", INT_TO_STRING(_command.Reserve));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.TurnNumber[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.TurnNumber[0] = {1}", INT_TO_STRING(CombineHalfSints(_command.EndPoint.TurnNumber.J2Turns, _command.EndPoint.TurnNumber.J1Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.TurnNumber[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.EndPoint[1] = {1}", INT_TO_STRING(CombineHalfSints(_command.EndPoint.TurnNumber.J4Turns, _command.EndPoint.TurnNumber.J3Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.TurnNumber[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.TurnNumber[2] = {1}", INT_TO_STRING(CombineHalfSints(_command.EndPoint.TurnNumber.J6Turns, _command.EndPoint.TurnNumber.J5Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.TurnNumber[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.TurnNumber[3] = {1}", INT_TO_STRING(_command.EndPoint.TurnNumber.E1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.E1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.E1 = {1}", REAL_TO_STRING(_command.EndPoint.E1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for TriggerDelay
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.TriggerDelay = {1}", INT_TO_STRING(_command.TriggerDelay));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for TriggerDistance
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.TriggerDistance = {1}", REAL_TO_STRING(_command.TriggerDistance));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CircMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CircMode = {1}", CIRC_MODE_TO_STRING(_command.CircMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CircPlane
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CircPlane = {1}", CIRC_PLANE_TO_STRING(_command.CircPlane));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Tolerance
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Tolerance = {1}", REAL_TO_STRING(_command.Tolerance));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Angle
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Angle = {1}", REAL_TO_STRING(_command.Angle));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for PathChoice
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.PathChoice = {1}", BOOL_TO_STRING(_command.PathChoice));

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
    // Create log entry for RelativePosition
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.RelativePosition = {1}", BOOL_TO_STRING(_command.RelativePosition));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for OutputBitmask
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.OutputBitmask = {1}", BYTE_TO_STRING_BIN(_command.OutputBitmask));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Value
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Value = {1}", INT_TO_STRING(_command.Value));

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
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.TurnMode = {1}", TURN_MODE_TO_STRING(_command.TurnMode));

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
    // Create log entry for MoveTime
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.MoveTime = {1}", INT_TO_STRING(_command.MoveTime));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.E2
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.E2 = {1}", REAL_TO_STRING(_command.AuxPoint.E2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.E3
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.E3 = {1}", REAL_TO_STRING(_command.AuxPoint.E3));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.E4
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.E4 = {1}", REAL_TO_STRING(_command.AuxPoint.E4));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.E5
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.E5 = {1}", REAL_TO_STRING(_command.AuxPoint.E5));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AuxPoint.E6
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.AuxPoint.E6 = {1}", REAL_TO_STRING(_command.AuxPoint.E6));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.E2
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.E2 = {1}", REAL_TO_STRING(_command.EndPoint.E2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.E3
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.E3 = {1}", REAL_TO_STRING(_command.EndPoint.E3));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.E4
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.E4 = {1}", REAL_TO_STRING(_command.EndPoint.E4));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.E5
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.E5 = {1}", REAL_TO_STRING(_command.EndPoint.E5));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for EndPoint.E6
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EndPoint.E6 = {1}", REAL_TO_STRING(_command.EndPoint.E6));
}

BOOL MC_MoveCircularCamFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_MoveCircularCamFB");

    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    Priority = PriorityLevel::NORMAL;
    AbortingMode = ::srci::AbortingMode::BUFFER;
    SequenceFlag = ::srci::SequenceFlag::PRIMARY_SEQUENCE;
    return FB_init;
}

void MC_MoveCircularCamFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MoveCircularCamOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.Progress = PERCENT_UINT_TO_REAL(_response.Progress, true);
        OutCmd.RemainingDistance = _response.RemainingDistance;
    }
}

DINT MC_MoveCircularCamFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MoveCircularCamOutCmd)));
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

void MC_MoveCircularCamFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_MoveCircularCamFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(MoveCircularCamRecvData)));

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

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_MoveCircularCamFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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
}

DINT MC_MoveCircularCamFB::Reset() {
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
