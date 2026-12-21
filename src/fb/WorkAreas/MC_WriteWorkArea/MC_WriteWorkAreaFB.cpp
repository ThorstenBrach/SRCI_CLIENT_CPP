// SRCI Robot Library - C++ client: MC_WriteWorkAreaFB (ST source: POUs/WorkAreas/MC_WriteWorkArea/MC_WriteWorkAreaFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/WorkAreas/MC_WriteWorkArea/MC_WriteWorkAreaFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/fb/_internal/SystemData/AxesGroupSystemDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/AREA_TYPE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/DEFINITION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_DATE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_TIME_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/PROCESSING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/WORK_AREA_REACTION_MODE_TO_STRING.hpp"

namespace srci {

void MC_WriteWorkAreaFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_WriteWorkAreaFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 156, BYTE> Payload = ARRAY<1, 156, BYTE>();
    // Null Byte array
    ARRAY<1, 156, BYTE> Null = ARRAY<1, 156, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 156, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(WriteWorkAreaSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 156, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 156, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;

    // payload order differs from the structure layout -> always add the parameter
    CheckAddParameter = true;
    return CheckAddParameter;
}

BOOL MC_WriteWorkAreaFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.WriteWorkArea;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_WriteWorkAreaFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(WriteWorkAreaParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(WriteWorkAreaParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_WriteWorkAreaFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.WorkAreaNo valid ?
    if ((((ParCmd.WorkAreaNo < 0) || (ParCmd.WorkAreaNo > 254)) || (ParCmd.WorkAreaNo > AxesGroup.State.ConfigurationData.HighestWorkAreaIndex)) || (ParCmd.WorkAreaNo > AxesGroup.State.UnifiedWorkAreaIndex)) {
        // Parameter not valid
        CheckParameterValid = false;

        // Check LoadNo available on RC ?
        if (ParCmd.WorkAreaNo > AxesGroup.State.ConfigurationData.HighestWorkAreaIndex) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_WORKAREANO_UNAVAILABLE), true);
        } else {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_WORKAREANO_RANGE), true);
        }

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaNo = {1}", INT_TO_STRING(ParCmd.WorkAreaNo));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.AreaType valid ?
    if ((((ParCmd.WorkAreaData.AreaType != AreaType::AXES) && (ParCmd.WorkAreaData.AreaType != AreaType::BOX)) && (ParCmd.WorkAreaData.AreaType != AreaType::CYLINDER)) && (ParCmd.WorkAreaData.AreaType != AreaType::SPHERE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.AreaType = {1}", AREA_TYPE_TO_STRING(ParCmd.WorkAreaData.AreaType));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.AreaMode valid ?
    if ((ParCmd.WorkAreaData.AreaMode != false) && (ParCmd.WorkAreaData.AreaMode != true)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.AreaMode = {1}", BOOL_TO_STRING(ParCmd.WorkAreaData.AreaMode));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.ReactionMode valid ?
    if (((ParCmd.WorkAreaData.ReactionMode != WorkAreaReactionMode::NO_REACTION) && (ParCmd.WorkAreaData.ReactionMode != WorkAreaReactionMode::ABORT)) && (ParCmd.WorkAreaData.ReactionMode != WorkAreaReactionMode::INTERRUPT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.ReactionMode = {1}", WORK_AREA_REACTION_MODE_TO_STRING(ParCmd.WorkAreaData.ReactionMode));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.ActiveModification valid ?
    if ((ParCmd.WorkAreaData.ActiveModification != false) && (ParCmd.WorkAreaData.ActiveModification != true)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.ActiveModification = {1}", BOOL_TO_STRING(ParCmd.WorkAreaData.ActiveModification));
        return CheckParameterValid;
    }

    // DefinitionMode is not part of the work area data since spec V1.5.6 (not sent) - no check
    // Check ParCmd.WorkAreaData.FrameNo valid ?
    if ((ParCmd.WorkAreaData.FrameNo < 0) || (ParCmd.WorkAreaData.FrameNo > 254)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.FrameNo = {1}", INT_TO_STRING(ParCmd.WorkAreaData.FrameNo));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.ZeroPointX valid ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.ZeroPointX) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.ZeroPointX = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.ZeroPointX));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.ZeroPointY valid ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.ZeroPointY) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.ZeroPointY = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.ZeroPointY));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.ZeroPointZ valid ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.ZeroPointZ) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.ZeroPointZ = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.ZeroPointZ));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.X.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.X.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.X.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.X.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.X.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.X.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.X.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.X.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.Y.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.Y.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.Y.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.Y.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.Y.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.Y.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.Y.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.Y.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.Z.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.Z.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.Z.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.Z.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.Z.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.Z.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WorkAreaData.Z.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.Z.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.Radius ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.Radius) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Radius = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.Radius));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J1Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J1Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J1Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J1Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J1Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J1Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J1Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J1Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J2Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J2Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J2Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J2Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J2Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J2Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J2Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J2Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J3Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J3Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J3Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J3Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J3Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J3Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J3Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J3Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J4Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J4Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J4Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J4Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J4Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J4Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J4Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J4Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J5Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J5Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J5Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J5Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J5Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J5Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J5Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J5Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J6Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J6Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J6Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J6Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.J6Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.J6Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.J6Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.J6Limit.UpperLimit));
        return CheckParameterValid;
    }

    // limits of the external axes E1..E6 were not checked (J1..J6 are)
    // Check ParCmd.WorkAreaData.E1Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E1Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E1Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E1Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E1Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E1Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E1Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E1Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E2Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E2Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E2Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E2Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E2Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E2Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E2Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E2Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E3Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E3Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E3Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E3Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E3Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E3Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E3Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E3Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E4Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E4Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E4Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E4Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E4Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E4Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E4Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E4Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E5Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E5Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E5Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E5Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E5Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E5Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E5Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E5Limit.UpperLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E6Limit.LowerLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E6Limit.LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E6Limit.LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E6Limit.LowerLimit));
        return CheckParameterValid;
    }

    // Check ParCmd.WorkAreaData.E6Limit.UpperLimit ?
    if (SysDepIsValidReal(ParCmd.WorkAreaData.E6Limit.UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.E6Limit.UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.WorkAreaData.E6Limit.UpperLimit));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_WriteWorkAreaFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::WriteWorkArea;
    // ExecutionMode from ProcessingMode (and SequenceFlag), spec table 5-77
    switch (ProcessingMode) {
        case ::srci::ProcessingMode::BUFFERED:
        case ::srci::ProcessingMode::TRIGGER_BUFFERED: {
            _command.ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
            break;
        }
        case ::srci::ProcessingMode::ABORTING:
        case ::srci::ProcessingMode::TRIGGER_ABORTING: {
            _command.ExecMode = ExecutionMode::SEQUENCE_ABORT_OTHERS_PRIMARY;
            break;
        }
        case ::srci::ProcessingMode::PARALLEL:
        case ::srci::ProcessingMode::TRIGGER_ONCE: {
            _command.ExecMode = ExecutionMode::PARALLEL;
            break;
        }
        case ::srci::ProcessingMode::CONTINUOUS:
        case ::srci::ProcessingMode::TRIGGER_CONTINUOUS: {
            _command.ExecMode = ExecutionMode::CONTINUOUS;
            break;
        }
        case ::srci::ProcessingMode::TRIGGER_MULTIPLE: {
            _command.ExecMode = ExecutionMode::TRIGGER_MULTIPLE;
            break;
        }
        case ::srci::ProcessingMode::DEACTIVATE: {
            _command.ExecMode = ExecutionMode::STOP_PARALLEL_CONTINUOUS_TRIGGER;
            break;
        }
        default: {
            // undefined ProcessingMode -> error, not sent
            _command.ExecMode = ExecMode;
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_DEFINED), true);
            // Create log entry
            this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
            this->OnUpdateStateFlags(CmdMessageState::ERROR);
            break;
        }
    }
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;

    _command.WorkAreaData = _parCmd.WorkAreaData;
    _command.WorkAreaNo = _parCmd.WorkAreaNo;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaNo
        CreateCommandPayload.AddUint(static_cast<UINT>(_command.WorkAreaNo));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ToolData.Timestamp.IEC_DATE
        CreateCommandPayload.AddUint(_command.WorkAreaData.Timestamp.IEC_DATE);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ToolData.Timestamp.IEC_TIME
        CreateCommandPayload.AddTime(_command.WorkAreaData.Timestamp.IEC_TIME);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.AreaType
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.WorkAreaData.AreaType));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.AreaMode
        CreateCommandPayload.AddBool(_command.WorkAreaData.AreaMode);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.ReactionMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.WorkAreaData.ReactionMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.ActiveModification
        CreateCommandPayload.AddBool(_command.WorkAreaData.ActiveModification);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // WorkAreaData.DefinitionMode removed
    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.FrameNo
        CreateCommandPayload.AddUsint(_command.WorkAreaData.FrameNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.ZeroPointX
        CreateCommandPayload.AddReal(_command.WorkAreaData.ZeroPointX);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.ZeroPointY
        CreateCommandPayload.AddReal(_command.WorkAreaData.ZeroPointY);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.ZeroPointZ
        CreateCommandPayload.AddReal(_command.WorkAreaData.ZeroPointZ);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.X.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.X.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.X.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.X.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.Y.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.Y.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.Y.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.Y.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.Z.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.Z.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.Z.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.Z.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.Radius
        CreateCommandPayload.AddReal(_command.WorkAreaData.Radius);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J1Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J1Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J2Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J2Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J3Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J3Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J4Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J4Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J5Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J5Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J6Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J6Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E1Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E1Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J1Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J1Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J2Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J2Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J3Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J3Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J4Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J4Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J5Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J5Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.J6Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.J6Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E1Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E1Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E2Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E2Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E3Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E3Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E4Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E4Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E5Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E5Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E6Limit.LowerLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E6Limit.LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E2Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E2Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E3Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E3Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E4Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E4Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E5Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E5Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WorkAreaData.E6Limit.UpperLimit
        CreateCommandPayload.AddReal(_command.WorkAreaData.E6Limit.UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DataChanged
        CreateCommandPayload.AddBool(_command.DataChanged);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_WriteWorkAreaFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaNo = {1}", INT_TO_STRING(_command.WorkAreaNo));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.Timestamp.IEC_DATE
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.Timestamp.IEC_DATE = {1}", IEC_DATE_TO_STRING(_command.WorkAreaData.Timestamp.IEC_DATE));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.Timestamp.IEC_DATE
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.Timestamp.IEC_TIME = {1}", IEC_TIME_TO_STRING(_command.WorkAreaData.Timestamp.IEC_TIME));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.AreaType
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.AreaType = {1}", AREA_TYPE_TO_STRING(_command.WorkAreaData.AreaType));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.AreaMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.AreaMode = {1}", BOOL_TO_STRING(_command.WorkAreaData.AreaMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.ReactionMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.ReactionMode = {1}", WORK_AREA_REACTION_MODE_TO_STRING(_command.WorkAreaData.ReactionMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.ActiveModification
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.ActiveModification = {1}", BOOL_TO_STRING(_command.WorkAreaData.ActiveModification));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.DefinitionMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.DefinitionMode = {1}", DEFINITION_MODE_TO_STRING(_command.WorkAreaData.DefinitionMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.FrameNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.FrameNo = {1}", INT_TO_STRING(_command.WorkAreaData.FrameNo));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.ZeroPointX
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.ZeroPointX = {1}", REAL_TO_STRING(_command.WorkAreaData.ZeroPointX));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.ZeroPointY
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.ZeroPointY = {1}", REAL_TO_STRING(_command.WorkAreaData.ZeroPointY));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.ZeroPointZ
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.ZeroPointZ = {1}", REAL_TO_STRING(_command.WorkAreaData.ZeroPointZ));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.X.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.X.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.X.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.X.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.X.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.X.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.Y.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.Y.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.Y.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.Y.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.Y.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.Y.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.Z.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.Z.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.Z.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.Z.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.Z.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.Z.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.Radius
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.Radius = {1}", REAL_TO_STRING(_command.WorkAreaData.Radius));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J1Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J1Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J1Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J2Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J2Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J2Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J3Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J3Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J3Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J4Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J4Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J4Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J5Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J5Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J5Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J6Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J6Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J6Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E1Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E1Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E1Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J1Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J1Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J1Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J2Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J2Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J2Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J3Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J3Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J3Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J4Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J4Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J4Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J5Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J5Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J5Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.J6Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.J6Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.J6Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E1Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E1Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E1Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E2Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E2Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E2Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E3Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E3Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E3Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E4Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E4Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E4Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E5Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E5Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E5Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E6Limit.LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E6Limit.LowerLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E6Limit.LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E2Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E2Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E2Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E3Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E3Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E3Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E4Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E4Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E4Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E5Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E5Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E5Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WorkAreaData.E6Limit.UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WorkAreaData.E6Limit.UpperLimit = {1}", REAL_TO_STRING(_command.WorkAreaData.E6Limit.UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataChanged
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DataChanged = {1}", BOOL_TO_STRING(_command.DataChanged));
}

BOOL MC_WriteWorkAreaFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_WriteWorkAreaFB");

    ExecMode = ExecutionMode::PARALLEL;
    ProcessingMode = ::srci::ProcessingMode::PARALLEL;  // spec 6.2.23 parallel only (was BUFFERED)
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

DINT MC_WriteWorkAreaFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    // execution context of the command for the check in the base (spec 5.5.12)
    _ctxUsed = true;
    _ctxActualProcessingMode = ProcessingMode;
    _ctxActualSequenceFlag = SequenceFlag::NO_SEQUENCE;
    RobotLibraryBaseExecuteFB::OnExecRun(AxesGroup);

    switch (_stepCmd) {

        case 0: {
            if (_execute_R.Q && (!Error)) {
                // Check function is supported and parameter are valid ?
                if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(WriteWorkAreaOutCmd)));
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
            // ProcessingMode DEACTIVATE + new rising edge of Execute while the command runs
            // (continuous / triggered): the same command again with execution mode Stop, the RC ends it with DONE
            if (_executeRestart_R.Q && (ProcessingMode == ::srci::ProcessingMode::DEACTIVATE)) {
                // inc parameter sequence
                _command.ParSeq = static_cast<BYTE>(_command.ParSeq + 1);
                // update command data (execution mode Stop)
                CommandData = this->CreateCommandPayload(AxesGroup);
                // notify active command register
                AxesGroup.Acyclic.ActiveCommandRegister.set_NotifyParameterChanged(_uniqueID);
            }
            // Wait for responce received
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;
                // update state flags
                this->OnUpdateStateFlags(_response.State);
                // update state flags
                this->OnApplyOutCmd(_response.State);

                // Done, Aborted or Error ?
                if (_response.State >= CmdMessageState::DONE) {
                    // Update the WorAreas in user defined system datas
                    AxesGroup.SystemData.UpdateWorAreas(this, AxesGroup.State.SystemTime, _parCmd.WorkAreaNo, _parCmd.WorkAreaData);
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

void MC_WriteWorkAreaFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_WriteWorkAreaFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(WriteWorkAreaRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_WriteWorkAreaFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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

DINT MC_WriteWorkAreaFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    return Reset;
}

}  // namespace srci
