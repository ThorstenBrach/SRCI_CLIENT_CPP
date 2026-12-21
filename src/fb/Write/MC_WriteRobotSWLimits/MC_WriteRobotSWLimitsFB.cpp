// SRCI Robot Library - C++ client: MC_WriteRobotSWLimitsFB (ST source: POUs/Write/MC_WriteRobotSWLimits/MC_WriteRobotSWLimitsFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Write/MC_WriteRobotSWLimits/MC_WriteRobotSWLimitsFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/fb/_internal/SystemData/AxesGroupSystemDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_DATE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_TIME_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_WriteRobotSWLimitsFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_WriteRobotSWLimitsFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 108, BYTE> Payload = ARRAY<1, 108, BYTE>();
    // Null Byte array
    ARRAY<1, 108, BYTE> Null = ARRAY<1, 108, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 108, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(WriteRobotSWLimitsSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 108, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 108, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;

    // payload order differs from the structure layout -> always add the parameter
    CheckAddParameter = true;
    return CheckAddParameter;
}

BOOL MC_WriteRobotSWLimitsFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotSWLimits;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_WriteRobotSWLimitsFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(WriteRobotSWLimitsParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(WriteRobotSWLimitsParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_WriteRobotSWLimitsFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.LimitValues.J1LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J1LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J1LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J1LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J1UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J1UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J1UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J1UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J2LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J2LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J2LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J2LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J2UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J2UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J2UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J2UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J3LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J3LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J3LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J3LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J3UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J3UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J3UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J3UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J4LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J4LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J4LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J4LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J4UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J4UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J4UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J4UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J5LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J5LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J5LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J5LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J5UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J5UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J5UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J5UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J6LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J6LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J6LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J6LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.J6UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.J6UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.J6UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.J6UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E1LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E1LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E1LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E1LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E1UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E1UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E1UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E1UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E2LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E2LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E2LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E2LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E2UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E2UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E2UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E2UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E3LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E3LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E3LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E3LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E3UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E3UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E3UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E3UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E4LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E4LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E4LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E4LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E4UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E4UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E4UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E4UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E5LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E5LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E5LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E5LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E5UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E5UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E5UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E5UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E6LowerLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E6LowerLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E6LowerLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E6LowerLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.LimitValues.E6UpperLimit ?
    if (SysDepIsValidReal(ParCmd.LimitValues.E6UpperLimit) == false) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitValues.E6UpperLimit = {1}", VALID_REAL_TO_STRING(ParCmd.LimitValues.E6UpperLimit));

        return CheckParameterValid;
    }

    // Check ParCmd.ResetToFactoryDefaults ?
    if ((ParCmd.ResetToFactoryDefaults != false) && (ParCmd.ResetToFactoryDefaults != true)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ResetToFactoryDefaults = {1}", BOOL_TO_STRING(ParCmd.ResetToFactoryDefaults));

        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_WriteRobotSWLimitsFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::WriteRobotSWLimits;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;

    _command.LimitValues = _parCmd.LimitValues;
    _command.ResetToFactoryDefaults = _parCmd.ResetToFactoryDefaults;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.Timestamp.IEC_DATE
        CreateCommandPayload.AddUint(_command.LimitValues.Timestamp.IEC_DATE);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.Timestamp.IEC_TIME
        CreateCommandPayload.AddTime(_command.LimitValues.Timestamp.IEC_TIME);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J1LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J1LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J2LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J2LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J3LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J3LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J41LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J4LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J5LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J5LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J6LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J6LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E1LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E1LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J1UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J1UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J2UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J2UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J3UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J3UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J4UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J4UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J5UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J5UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.J6UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.J6UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E1UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E1UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E2LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E2LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E3LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E3LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E4LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E4LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E5LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E5LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E6LowerLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E6LowerLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E2UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E2UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E3UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E3UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E4UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E4UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E5UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E5UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitValues.E6UpperLimit
        CreateCommandPayload.AddReal(_command.LimitValues.E6UpperLimit);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // ResetToFactoryDefaults (byte 106, spec table 6-209) was not sent
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        CreateCommandPayload.AddBool(_command.ResetToFactoryDefaults);
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_WriteRobotSWLimitsFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.Timestamp.IEC_DATE
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.Timestamp.IEC_DATE = {1}", IEC_DATE_TO_STRING(_command.LimitValues.Timestamp.IEC_DATE));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.Timestamp.IEC_TIME
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.Timestamp.IEC_TIME = {1}", IEC_TIME_TO_STRING(_command.LimitValues.Timestamp.IEC_TIME));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J1LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J1LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.J1LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J2LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J2LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.J2LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J3LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J3LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.J3LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J4LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J4LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.J4LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J5LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J5LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.J5LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J6LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J6LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.J6LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E1LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E1LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.E1LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J1UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J1UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.J1UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J2UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J2UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.J2UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J3UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J3UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.J3UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J4UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J4UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.J4UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J5UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J5UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.J5UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.J6UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.J6UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.J6UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E1UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E1UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.E1UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E2LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E2LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.E2LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E3LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E3LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.E3LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E4LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E4LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.E4LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E5LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E5LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.E5LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E6LowerLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E6LowerLimit = {1}", REAL_TO_STRING(_command.LimitValues.E6LowerLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E2UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E2UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.E2UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E3UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E3UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.E3UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E4UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E4UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.E4UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E5UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E5UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.E5UpperLimit));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitValues.E6UpperLimit
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitValues.E6UpperLimit = {1}", REAL_TO_STRING(_command.LimitValues.E6UpperLimit));
}

BOOL MC_WriteRobotSWLimitsFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_WriteRobotSWLimitsFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_WriteRobotSWLimitsFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(WriteRobotSWLimitsOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.RestartRequested = _response.RestartRequested;
    }
}

DINT MC_WriteRobotSWLimitsFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(WriteRobotSWLimitsOutCmd)));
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
                    // Update the SWLimits in user defined system datas
                    AxesGroup.SystemData.UpdateSWLimits(_parCmd.LimitValues);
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

void MC_WriteRobotSWLimitsFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_WriteRobotSWLimitsFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(WriteRobotSWLimitsRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.RestartRequested
        _response.RestartRequested = ResponseData.GetBool();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_WriteRobotSWLimitsFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RestartRequested
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RestartRequested = {1}", BOOL_TO_STRING(_response.RestartRequested));
}

DINT MC_WriteRobotSWLimitsFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    return Reset;
}

}  // namespace srci
