// SRCI Robot Library - C++ client: MC_SoftSwitchTcpFB (ST source: POUs/Additional/MC_SoftSwitchTcp/MC_SoftSwitchTcpFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_SoftSwitchTcp/MC_SoftSwitchTcpFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_INT.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_UINT.hpp"
#include "srci/functions/Convert/TO_STRING/ABORTING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/LIMIT_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/REFERENCE_TYPE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/RESISTANT_FORCE_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_SoftSwitchTcpFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_SoftSwitchTcpFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 48, BYTE> Payload = ARRAY<1, 48, BYTE>();
    // Null Byte array
    ARRAY<1, 48, BYTE> Null = ARRAY<1, 48, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 48, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(SoftSwitchTcpSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 48, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 48, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_SoftSwitchTcpFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.SoftSwitchTCP;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_SoftSwitchTcpFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(SoftSwitchTcpParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(SoftSwitchTcpParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_SoftSwitchTcpFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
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

    // Check ParCmd.ReferenceNo valid ?
    if ((ParCmd.ReferenceNo < 0) || (ParCmd.ReferenceNo > 254)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReferenceNo = {1}", INT_TO_STRING(ParCmd.ReferenceNo));
        return CheckParameterValid;
    }

    // Check ParCmd.CompliantAxes valid ?
    if ((ParCmd.CompliantAxes < 0) || (ParCmd.CompliantAxes > 63)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.CompliantAxes = {1}", BYTE_TO_STRING_BIN(ParCmd.CompliantAxes));
        return CheckParameterValid;
    }

    // Check ParCmd.LimitMode valid ?
    if ((ParCmd.LimitMode != LimitMode::NO_LIMIT_DEFINED) && (ParCmd.LimitMode != LimitMode::LIMIT_DEFINED)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitMode = {1}", LIMIT_MODE_TO_STRING(ParCmd.LimitMode));
        return CheckParameterValid;
    }

    // Check ParCmd.ResistanceForceMode valid ?
    if ((ParCmd.ResistanceForceMode != ResistanceForceMode::RESISTANCE_FORCE_TCP) && (ParCmd.ResistanceForceMode != ResistanceForceMode::RESISTANCE_FORCE_AXIS)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ResistanceForceMode = {1}", RESISTANT_FORCE_MODE_TO_STRING(ParCmd.ResistanceForceMode));
        return CheckParameterValid;
    }

    // Check ParCmd.ResistanceForceTCP valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    if (((SysDepIsValidReal(ParCmd.ResistanceForceTCP) == false) || (ParCmd.ResistanceForceTCP < 0)) || (ParCmd.ResistanceForceTCP > 200)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ResistanceForceTCP = {1}", VALID_REAL_TO_STRING(ParCmd.ResistanceForceTCP));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check ParCmd.ResistanceForceAxis[x] valid ?
        // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
        if (((SysDepIsValidReal(ParCmd.ResistanceForceAxis[_idx]) == false) || (ParCmd.ResistanceForceAxis[_idx] < 0)) || (ParCmd.ResistanceForceAxis[_idx] > 200)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ResistanceForceAxis[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.ResistanceForceAxis[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    for (_idx = 0; _idx <= 5; ++_idx) {
        // Check ParCmd.VectorData[x] valid ?
        if (SysDepIsValidReal(ParCmd.VectorData[_idx]) == false) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.VectorData[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.VectorData[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_SoftSwitchTcpFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::SoftSwitchTCP;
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

    _command.LimitMode = _parCmd.LimitMode;
    _command.CompliantAxes = _parCmd.CompliantAxes;
    _command.ReferenceType = _parCmd.ReferenceType;
    _command.ReferenceNo = _parCmd.ReferenceNo;
    _command.ResistanceForceTCP = REAL_TO_PERCENT_INT(_parCmd.ResistanceForceTCP, true);
    _command.ResistanceForceMode = _parCmd.ResistanceForceMode;
    _command.ResistanceForceAxis[0] = REAL_TO_PERCENT_UINT(_parCmd.ResistanceForceAxis[0], true);
    _command.ResistanceForceAxis[1] = REAL_TO_PERCENT_UINT(_parCmd.ResistanceForceAxis[1], true);
    _command.ResistanceForceAxis[2] = REAL_TO_PERCENT_UINT(_parCmd.ResistanceForceAxis[2], true);
    _command.ResistanceForceAxis[3] = REAL_TO_PERCENT_UINT(_parCmd.ResistanceForceAxis[3], true);
    _command.ResistanceForceAxis[4] = REAL_TO_PERCENT_UINT(_parCmd.ResistanceForceAxis[4], true);
    _command.ResistanceForceAxis[5] = REAL_TO_PERCENT_UINT(_parCmd.ResistanceForceAxis[5], true);
    _command.VectorData = _parCmd.VectorData;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LimitMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.LimitMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CompliantAxes
        CreateCommandPayload.AddByte(_command.CompliantAxes);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferenceType
        CreateCommandPayload.AddBool(bit(_command.ReferenceType, 0));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReferenceNo
        CreateCommandPayload.AddUsint(_command.ReferenceNo);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceTCP
        CreateCommandPayload.AddInt(_command.ResistanceForceTCP);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceAxis[0]
        CreateCommandPayload.AddUint(_command.ResistanceForceAxis[0]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceAxis[1]
        CreateCommandPayload.AddUint(_command.ResistanceForceAxis[1]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceAxis[2]
        CreateCommandPayload.AddUint(_command.ResistanceForceAxis[2]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceAxis[3]
        CreateCommandPayload.AddUint(_command.ResistanceForceAxis[3]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceAxis[4]
        CreateCommandPayload.AddUint(_command.ResistanceForceAxis[4]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceAxis[5]
        CreateCommandPayload.AddUint(_command.ResistanceForceAxis[5]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VectorData[0]
        CreateCommandPayload.AddReal(_command.VectorData[0]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VectorData[1]
        CreateCommandPayload.AddReal(_command.VectorData[1]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VectorData[2]
        CreateCommandPayload.AddReal(_command.VectorData[2]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VectorData[3]
        CreateCommandPayload.AddReal(_command.VectorData[3]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VectorData[4]
        CreateCommandPayload.AddReal(_command.VectorData[4]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.VectorData[5]
        CreateCommandPayload.AddReal(_command.VectorData[5]);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ResistanceForceMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.ResistanceForceMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_SoftSwitchTcpFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitMode = {1}", LIMIT_MODE_TO_STRING(_command.LimitMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CompliantAxes
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CompliantAxes = {1}", INT_TO_STRING(_command.CompliantAxes));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferenceType
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferenceType = {1}", BYTE_TO_STRING_BIN(static_cast<BYTE>(_command.ReferenceType)));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReferenceNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReferenceNo = {1}", INT_TO_STRING(_command.ReferenceNo));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceTCP
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceTCP = {1}", INT_TO_STRING(_command.ResistanceForceTCP));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceAxis[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceAxis[0] = {1}", INT_TO_STRING(_command.ResistanceForceAxis[0]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceAxis[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceAxis[1] = {1}", INT_TO_STRING(_command.ResistanceForceAxis[1]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceAxis[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceAxis[2] = {1}", INT_TO_STRING(_command.ResistanceForceAxis[2]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceAxis[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceAxis[3] = {1}", INT_TO_STRING(_command.ResistanceForceAxis[3]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceAxis[4]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceAxis[4] = {1}", INT_TO_STRING(_command.ResistanceForceAxis[4]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceAxis[5]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceAxis[5] = {1}", INT_TO_STRING(_command.ResistanceForceAxis[5]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for VectorData[0]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VectorData[0] = {1}", REAL_TO_STRING(_command.VectorData[0]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for VectorData[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VectorData[1] = {1}", REAL_TO_STRING(_command.VectorData[1]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for VectorData[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VectorData[2] = {1}", REAL_TO_STRING(_command.VectorData[2]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for VectorData[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VectorData[3] = {1}", REAL_TO_STRING(_command.VectorData[3]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for VectorData[4]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VectorData[4] = {1}", REAL_TO_STRING(_command.VectorData[4]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for VectorData[5]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.VectorData[5] = {1}", REAL_TO_STRING(_command.VectorData[5]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ResistanceForceMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ResistanceForceMode = {1}", INT_TO_STRING(to_int(_command.ResistanceForceMode)));
}

BOOL MC_SoftSwitchTcpFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_SoftSwitchTcpFB");

    ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    Priority = PriorityLevel::NORMAL;
    AbortingMode = ::srci::AbortingMode::BUFFER;
    SequenceFlag = ::srci::SequenceFlag::PRIMARY_SEQUENCE;
    return FB_init;
}

void MC_SoftSwitchTcpFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(SoftSwitchTcpOutCmd)));
    }

    // SoftMovement also while the command is active (was only DONE)
    if (((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::INTERRUPTED)) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.SoftMovement = _response.SoftMovement;
    }
}

DINT MC_SoftSwitchTcpFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(SoftSwitchTcpOutCmd)));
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

void MC_SoftSwitchTcpFB::OnUpdateStateFlags(CmdMessageState State) {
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

DINT MC_SoftSwitchTcpFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(SoftSwitchTcpRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.SoftMovement
        _response.SoftMovement = ResponseData.GetBool();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_SoftSwitchTcpFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SoftMovement
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.SoftMovement = {1}", BOOL_TO_STRING(_response.SoftMovement));
}

DINT MC_SoftSwitchTcpFB::Reset() {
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
