// SRCI Robot Library - C++ client: MC_MoveLinearOffsetFB (ST source: POUs/AdvancedMove/MC_MoveLinearOffset/MC_MoveLinearOffsetFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/AdvancedMove/MC_MoveLinearOffset/MC_MoveLinearOffsetFB.hpp"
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
#include "srci/functions/Convert/TO_STRING/ORI_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/REFERENCE_TYPE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/TURN_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_MoveLinearOffsetFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_MoveLinearOffsetFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 161, BYTE> Payload = ARRAY<1, 161, BYTE>();
    // Null Byte array
    ARRAY<1, 161, BYTE> Null = ARRAY<1, 161, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 161, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(MoveLinearOffsetSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 161, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 161, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;

    // payload order differs from the structure layout -> always add the parameter
    CheckAddParameter = true;
    return CheckAddParameter;
}

BOOL MC_MoveLinearOffsetFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.MoveLinearOffset;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_MoveLinearOffsetFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(MoveLinearOffsetParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(MoveLinearOffsetParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_MoveLinearOffsetFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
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

    // Check ParCmd.ReferencePosition.X valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.X) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.X = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.X));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Y valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.Y) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Y = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.Y));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Z valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.Z) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Z = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.Z));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Rx valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.Rx) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Rx = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.Rx));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Ry valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.Ry) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Ry = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.Ry));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Rz valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.Rz) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Rz = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.Rz));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.E1 valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.E1) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.E1 = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.E1));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.E2 valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.E2) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.E2 = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.E2));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.E3 valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.E3) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.E3 = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.E3));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.E4 valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.E4) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.E4 = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.E4));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.E5 valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.E5) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.E5 = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.E5));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.E6 valid ?
    if (SysDepIsValidReal(ParCmd.ReferencePosition.E6) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.E6 = {1}", VALID_REAL_TO_STRING(ParCmd.ReferencePosition.E6));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Config.Shoulder valid ?
    if (((((ParCmd.ReferencePosition.Config.Shoulder != ArmConfigShoulder::USE_CONFIG) && (ParCmd.ReferencePosition.Config.Shoulder != ArmConfigShoulder::SAME)) && (ParCmd.ReferencePosition.Config.Shoulder != ArmConfigShoulder::FREE)) && (ParCmd.ReferencePosition.Config.Shoulder != ArmConfigShoulder::BACK)) && (ParCmd.ReferencePosition.Config.Shoulder != ArmConfigShoulder::FRONT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_SHOULDER_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Config.Shoulder = {1}", ARM_CONFIG_SHOULDER_TO_STRING(ParCmd.ReferencePosition.Config.Shoulder));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Config.Elbow valid ?
    if (((((ParCmd.ReferencePosition.Config.Elbow != ArmConfigElbow::USE_CONFIG) && (ParCmd.ReferencePosition.Config.Elbow != ArmConfigElbow::SAME)) && (ParCmd.ReferencePosition.Config.Elbow != ArmConfigElbow::FREE)) && (ParCmd.ReferencePosition.Config.Elbow != ArmConfigElbow::DOWN)) && (ParCmd.ReferencePosition.Config.Elbow != ArmConfigElbow::UP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_ELBOW_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Config.Elbow = {1}", ARM_CONFIG_ELBOW_TO_STRING(ParCmd.ReferencePosition.Config.Elbow));
        return CheckParameterValid;
    }

    // Check ParCmd.ReferencePosition.Config.Wrist valid ?
    if (((((ParCmd.ReferencePosition.Config.Wrist != ArmConfigWrist::USE_CONFIG) && (ParCmd.ReferencePosition.Config.Wrist != ArmConfigWrist::SAME)) && (ParCmd.ReferencePosition.Config.Wrist != ArmConfigWrist::FREE)) && (ParCmd.ReferencePosition.Config.Wrist != ArmConfigWrist::FLIP)) && (ParCmd.ReferencePosition.Config.Wrist != ArmConfigWrist::NON_FLIP)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONFIGMODE_WRIST_INVALID), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferencePosition.Config.Wrist = {1}", ARM_CONFIG_WRIST_TO_STRING(ParCmd.ReferencePosition.Config.Wrist));
        return CheckParameterValid;
    }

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

    // Check ParCmd.OriMode valid ?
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
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check ParCmd.EmitterID valid ?
        if ((ParCmd.EmitterID[_idx] < -127) || (ParCmd.EmitterID[_idx] > 127)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_EMITTERID_NOT_ALLOWED), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.EmitterID[{2}] = {1}", INT_TO_STRING(ParCmd.EmitterID[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }
    // trigger IDs and SequenceFlag (table 7-1, 5.5.12.4, e.g. table 6-496)
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_MoveLinearOffsetFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // internal index for loops
    DINT _idx = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::MoveLinearOffset;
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
    _command.EmitterID = _parCmd.EmitterID;
    _command.ListenerID = 0;
    _command.Reserve = 0;
    _command.VelocityRate = REAL_TO_PERCENT_UINT(_parCmd.VelocityRate, false);
    _command.AccelerationRate = REAL_TO_PERCENT_UINT(_parCmd.AccelerationRate, false);
    _command.DecelerationRate = REAL_TO_PERCENT_UINT(_parCmd.DecelerationRate, true);
    _command.JerkRate = REAL_TO_PERCENT_UINT(_parCmd.JerkRate, true);
    _command.ToolNo = _parCmd.ToolNo;
    _command.FrameNo = _parCmd.FrameNo;
    _command.BlendingMode = static_cast<USINT>(_parCmd.BlendingMode);
    _command.OriMode = static_cast<USINT>(_parCmd.OriMode);
    _command.BlendingParameter = _parCmd.BlendingParameter;
    _command.ReferencePosition = _parCmd.ReferencePosition;
    _command.Offset = _parCmd.Offset;
    _command.Manipulation = _parCmd.Manipulation;
    _command.Reserve2 = 0;
    _command.ConfigMode = ArmConfigParameterToBytes(_parCmd.ConfigMode);
    _command.ReferenceType = static_cast<USINT>(_parCmd.ReferenceType);
    _command.TurnMode = _parCmd.TurnMode;
    _command.MoveTime = convert<UINT>(_parCmd.MoveTime);

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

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
        CreateCommandPayload.AddUsint(_command.BlendingMode);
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
        // add command.ReferencePosition.X
        CreateCommandPayload.AddReal(_command.ReferencePosition.X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.Y
        CreateCommandPayload.AddReal(_command.ReferencePosition.Y);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.Z
        CreateCommandPayload.AddReal(_command.ReferencePosition.Z);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.Rx
        CreateCommandPayload.AddReal(_command.ReferencePosition.Rx);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.Ry
        CreateCommandPayload.AddReal(_command.ReferencePosition.Ry);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.Rz
        CreateCommandPayload.AddReal(_command.ReferencePosition.Rz);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.Config
        CreateCommandPayload.AddArmConfig(_command.ReferencePosition.Config);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.TurnNumber
        CreateCommandPayload.AddTurnNumber(_command.ReferencePosition.TurnNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.E1
        CreateCommandPayload.AddReal(_command.ReferencePosition.E1);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.X
        CreateCommandPayload.AddReal(_command.Offset.X);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Y
        CreateCommandPayload.AddReal(_command.Offset.Y);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Z
        CreateCommandPayload.AddReal(_command.Offset.Z);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Rx
        CreateCommandPayload.AddReal(_command.Offset.Rx);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Ry
        CreateCommandPayload.AddReal(_command.Offset.Ry);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Rz
        CreateCommandPayload.AddReal(_command.Offset.Rz);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.Config
        CreateCommandPayload.AddArmConfig(_command.Offset.Config);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.TurnNumber
        CreateCommandPayload.AddTurnNumber(_command.Offset.TurnNumber);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E1
        CreateCommandPayload.AddReal(_command.Offset.E1);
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
        // add command.Reserve2
        CreateCommandPayload.AddByte(_command.Reserve2);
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
        // add command.ReferenceType
        CreateCommandPayload.AddUsint(_command.ReferenceType);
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
        // add command.MoveTime
        CreateCommandPayload.AddUint(_command.MoveTime);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.E2
        CreateCommandPayload.AddReal(_command.ReferencePosition.E2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.E3
        CreateCommandPayload.AddReal(_command.ReferencePosition.E3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.E4
        CreateCommandPayload.AddReal(_command.ReferencePosition.E4);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.E5
        CreateCommandPayload.AddReal(_command.ReferencePosition.E5);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferencePosition.E6
        CreateCommandPayload.AddReal(_command.ReferencePosition.E6);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E2
        CreateCommandPayload.AddReal(_command.Offset.E2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E3
        CreateCommandPayload.AddReal(_command.Offset.E3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E4
        CreateCommandPayload.AddReal(_command.Offset.E4);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset.E5
        CreateCommandPayload.AddReal(_command.Offset.E5);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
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

void MC_MoveLinearOffsetFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.EmitterID[{2}] = {1}", INT_TO_STRING(_command.EmitterID[_idx]), INT_TO_STRING(_idx));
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
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.BlendingMode = {1}", BLENDING_MODE_TO_STRING(static_cast<BlendingMode>(_command.BlendingMode)));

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
    // Create log entry for ReferencePosition.X
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.X = {1}", REAL_TO_STRING(_command.ReferencePosition.X));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.Y
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.Y = {1}", REAL_TO_STRING(_command.ReferencePosition.Y));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.Z
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.Z = {1}", REAL_TO_STRING(_command.ReferencePosition.Z));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.Rx
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.Rx = {1}", REAL_TO_STRING(_command.ReferencePosition.Rx));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.Ry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.Ry = {1}", REAL_TO_STRING(_command.ReferencePosition.Ry));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.Rz
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.Rz = {1}", REAL_TO_STRING(_command.ReferencePosition.Rz));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.Config
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.Config = {1}", ARM_CONFIG_TO_STRING(_command.ReferencePosition.Config));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.Reserve
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.Reserve = {1}", INT_TO_STRING(0));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.TurnNumber[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.TurnNumber[0] = {1}", INT_TO_STRING(CombineHalfSints(_command.ReferencePosition.TurnNumber.J2Turns, _command.ReferencePosition.TurnNumber.J1Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.TurnNumber[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.TurnNumber[1] = {1}", INT_TO_STRING(CombineHalfSints(_command.ReferencePosition.TurnNumber.J4Turns, _command.ReferencePosition.TurnNumber.J3Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.TurnNumber[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.TurnNumber[2] = {1}", INT_TO_STRING(CombineHalfSints(_command.ReferencePosition.TurnNumber.J6Turns, _command.ReferencePosition.TurnNumber.J5Turns)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.TurnNumber[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.TurnNumber[3] = {1}", INT_TO_STRING(_command.ReferencePosition.TurnNumber.E1Turns));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.E1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.E1 = {1}", REAL_TO_STRING(_command.ReferencePosition.E1));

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
    // Create log entry for Offset.Reserve
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.Reserve = {1}", INT_TO_STRING(0));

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
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset.TurnNumber[3] = {1}", INT_TO_STRING(_command.Offset.TurnNumber.E1Turns));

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
    // Create log entry for ReferenceType
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferenceType = {1}", REFERENCE_TYPE_TO_STRING(static_cast<ReferenceType>(_command.ReferenceType)));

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
    // Create log entry for MoveTime
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.MoveTime = {1}", INT_TO_STRING(_command.MoveTime));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.E2
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.E2 = {1}", REAL_TO_STRING(_command.ReferencePosition.E2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.E3
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.E3 = {1}", REAL_TO_STRING(_command.ReferencePosition.E3));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.E4
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.E4 = {1}", REAL_TO_STRING(_command.ReferencePosition.E4));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.E5
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.E5 = {1}", REAL_TO_STRING(_command.ReferencePosition.E5));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferencePosition.E6
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferencePosition.E6 = {1}", REAL_TO_STRING(_command.ReferencePosition.E6));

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

BOOL MC_MoveLinearOffsetFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_MoveLinearOffsetFB");

    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    Priority = PriorityLevel::NORMAL;
    AbortingMode = ::srci::AbortingMode::BUFFER;
    SequenceFlag = ::srci::SequenceFlag::PRIMARY_SEQUENCE;
    return FB_init;
}

void MC_MoveLinearOffsetFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MoveLinearOffsetOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.Progress = PERCENT_UINT_TO_REAL(_response.Progress, true);
        // FollowID is the ID of the command in the ACR (spec 5.5.12.4), not the OriginID of the response
        OutCmd.FollowID = convert<DINT>(_uniqueID);
        OutCmd.RemainingDistance = _response.RemainingDistance;
    }
}

DINT MC_MoveLinearOffsetFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(MoveLinearOffsetOutCmd)));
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

void MC_MoveLinearOffsetFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_MoveLinearOffsetFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(MoveLinearOffsetRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.InvocationCounter
        _response.InvocationCounter = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Reserve
        _response.Reserve = ResponseData.GetSint();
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

void MC_MoveLinearOffsetFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Reserve = {1}", INT_TO_STRING(_response.Reserve));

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

DINT MC_MoveLinearOffsetFB::Reset() {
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
