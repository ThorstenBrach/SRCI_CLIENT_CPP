// SRCI Robot Library - C++ client: MC_WriteSystemVariableFB (ST source: POUs/Write/MC_WriteSystemVariable/MC_WriteSystemVariableFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Write/MC_WriteSystemVariable/MC_WriteSystemVariableFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/DATA_TYPE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/PROCESSING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"

namespace srci {

void MC_WriteSystemVariableFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_WriteSystemVariableFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 76, BYTE> Payload = ARRAY<1, 76, BYTE>();
    // Null Byte array
    ARRAY<1, 76, BYTE> Null = ARRAY<1, 76, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 76, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(WriteSystemVariableSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 76, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 76, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_WriteSystemVariableFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.WriteSystemVariable;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_WriteSystemVariableFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(WriteSystemVariableParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(WriteSystemVariableParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_WriteSystemVariableFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // internal index for loops
    DINT _idx = 0;
    CheckParameterValid = true;

    // Check ParCmd.ProcessingMode defined ?
    // the values between CONTINUOUS and DEACTIVATE are not defined either
    if (((ProcessingMode < ::srci::ProcessingMode::BUFFERED) || (ProcessingMode > ::srci::ProcessingMode::TRIGGER_MULTIPLE)) || ((ProcessingMode > ::srci::ProcessingMode::CONTINUOUS) && (ProcessingMode < ::srci::ProcessingMode::DEACTIVATE))) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_DEFINED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }

    // Check ProcessingModea valid ?
    if ((((((((ProcessingMode != ::srci::ProcessingMode::BUFFERED) && (ProcessingMode != ::srci::ProcessingMode::ABORTING)) && (ProcessingMode != ::srci::ProcessingMode::PARALLEL)) && (ProcessingMode != ::srci::ProcessingMode::CONTINUOUS)) && (ProcessingMode != ::srci::ProcessingMode::DEACTIVATE)) && (ProcessingMode != ::srci::ProcessingMode::TRIGGER_ONCE)) && (ProcessingMode != ::srci::ProcessingMode::TRIGGER_CONTINUOUS)) && (ProcessingMode != ::srci::ProcessingMode::TRIGGER_MULTIPLE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }

    // Check SequenceFlag valid ?
    if (((SequenceFlag != ::srci::SequenceFlag::NO_SEQUENCE) && (SequenceFlag != ::srci::SequenceFlag::PRIMARY_SEQUENCE)) && (SequenceFlag != ::srci::SequenceFlag::SECONDARY_SEQUENCE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1}", SEQUENCE_FLAG_TO_STRING(SequenceFlag));
        return CheckParameterValid;
    }

    // Check ParCmd.RCParameter valid ?
    if ((ParCmd.RCParameter != false) && (ParCmd.RCParameter != true)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RCParameter = {1}", BOOL_TO_STRING(ParCmd.RCParameter));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check ParCmd.RCParameter[_idx] valid ?
        if ((ParCmd.ParameterID[_idx] < 0) && (ParCmd.ParameterID[_idx] > 4294967295U)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ParameterID[{2}] = {1}", INT_TO_STRING(ParCmd.ParameterID[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check ParCmd.SubParameterID[_idx] valid ?
        if ((ParCmd.SubParameterID[_idx] < 0) && (ParCmd.SubParameterID[_idx] > 4294967295U)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SubParameterID[{2}] = {1}", INT_TO_STRING(ParCmd.SubParameterID[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check ParCmd.DataType[_idx] valid ?
        if (((((((((((((ParCmd.DataType[_idx] != DataType::TYPE_BOOL) && (ParCmd.DataType[_idx] != DataType::TYPE_BYTE)) && (ParCmd.DataType[_idx] != DataType::TYPE_WORD)) && (ParCmd.DataType[_idx] != DataType::TYPE_DWORD)) && (ParCmd.DataType[_idx] != DataType::TYPE_SINT)) && (ParCmd.DataType[_idx] != DataType::TYPE_USINT)) && (ParCmd.DataType[_idx] != DataType::TYPE_INT)) && (ParCmd.DataType[_idx] != DataType::TYPE_UINT)) && (ParCmd.DataType[_idx] != DataType::TYPE_DINT)) && (ParCmd.DataType[_idx] != DataType::TYPE_UDINT)) && (ParCmd.DataType[_idx] != DataType::TYPE_REAL)) && (ParCmd.DataType[_idx] != DataType::TYPE_CHAR)) && (ParCmd.DataType[_idx] != DataType::TYPE_CHAR_ARRAY)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.DataType[{2}] = {1}", DATA_TYPE_TO_STRING(ParCmd.DataType[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check ParCmd.Data_0[_idx] valid ?
        if ((ParCmd.Data_0[_idx] < 0) && (ParCmd.Data_0[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_0[{2}] = {1}", INT_TO_STRING(ParCmd.Data_0[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }

        // Check ParCmd.Data_1[_idx] valid ?
        if ((ParCmd.Data_1[_idx] < 0) && (ParCmd.Data_1[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_1[{2}] = {1}", INT_TO_STRING(ParCmd.Data_1[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }

        // Check ParCmd.Data_2[_idx] valid ?
        if ((ParCmd.Data_2[_idx] < 0) && (ParCmd.Data_2[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_2[{2}] = {1}", INT_TO_STRING(ParCmd.Data_2[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }

        // Check ParCmd.Data_3[_idx] valid ?
        if ((ParCmd.Data_3[_idx] < 0) && (ParCmd.Data_3[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_3[{2}] = {1}", INT_TO_STRING(ParCmd.Data_3[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }

        // Check ParCmd.Data_4[_idx] valid ?
        if ((ParCmd.Data_4[_idx] < 0) && (ParCmd.Data_4[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_4[{2}] = {1}", INT_TO_STRING(ParCmd.Data_4[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }

        // Check ParCmd.Data_5[_idx] valid ?
        if ((ParCmd.Data_5[_idx] < 0) && (ParCmd.Data_5[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_5[{2}] = {1}", INT_TO_STRING(ParCmd.Data_5[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }

        // Check ParCmd.Data_6[_idx] valid ?
        if ((ParCmd.Data_6[_idx] < 0) && (ParCmd.Data_6[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_6[{2}] = {1}", INT_TO_STRING(ParCmd.Data_6[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }

        // Check ParCmd.Data_7[_idx] valid ?
        if ((ParCmd.Data_7[_idx] < 0) && (ParCmd.Data_7[_idx] > 65535)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Data_7[{2}] = {1}", INT_TO_STRING(ParCmd.Data_7[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    // Check ParCmd.ListenerID valid ?
    if ((ParCmd.ListenerID < 0) || (ParCmd.ListenerID > 127)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_LISTENERID_MUST_BE_POSITIVE), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ListenerID = {1}", INT_TO_STRING(ParCmd.ListenerID));
        return CheckParameterValid;
    }

    // trigger IDs and SequenceFlag (table 7-1, 5.5.12.4, e.g. table 6-496)
    if ((CheckParameterValid && (ProcessingMode >= ::srci::ProcessingMode::TRIGGER_BUFFERED)) && (ParCmd.ListenerID == 0)) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_LISTENERID_MUST_BE_GREATER_THAN_ZERO), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ListenerID = 0 with ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }
    if (((CheckParameterValid && (ProcessingMode != ::srci::ProcessingMode::DEACTIVATE)) && (!(ProcessingMode >= ::srci::ProcessingMode::TRIGGER_BUFFERED))) && (ParCmd.ListenerID > 0)) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_LISTENERID_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ListenerID <> 0 with ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }
    // not for DEACTIVATE (it is sent with the SequenceFlag of the command it ends)
    if ((CheckParameterValid && (ProcessingMode != ::srci::ProcessingMode::DEACTIVATE)) && (((((ProcessingMode == ::srci::ProcessingMode::BUFFERED) || (ProcessingMode == ::srci::ProcessingMode::ABORTING)) || (ProcessingMode == ::srci::ProcessingMode::TRIGGER_BUFFERED)) || (ProcessingMode == ::srci::ProcessingMode::TRIGGER_ABORTING)) == (SequenceFlag == ::srci::SequenceFlag::NO_SEQUENCE))) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_INVALID_IN_PROC_MODE), true);
        // Create log entry
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1} with ProcessingMode = {2}", SEQUENCE_FLAG_TO_STRING(SequenceFlag), PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_WriteSystemVariableFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // internal index for loops
    DINT _idx = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::WriteSystemVariable;
    // ExecutionMode from ProcessingMode (and SequenceFlag), spec table 5-77
    switch (ProcessingMode) {
        case ::srci::ProcessingMode::BUFFERED:
        case ::srci::ProcessingMode::TRIGGER_BUFFERED: {
            if (SequenceFlag == ::srci::SequenceFlag::SECONDARY_SEQUENCE) {
                _command.ExecMode = ExecutionMode::SEQUENCE_SECONDARY;
            } else {
                _command.ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
            }
            break;
        }
        case ::srci::ProcessingMode::ABORTING:
        case ::srci::ProcessingMode::TRIGGER_ABORTING: {
            if (SequenceFlag == ::srci::SequenceFlag::SECONDARY_SEQUENCE) {
                _command.ExecMode = ExecutionMode::SEQUENCE_ABORT_OTHERS_SECONDARY;
            } else {
                _command.ExecMode = ExecutionMode::SEQUENCE_ABORT_OTHERS_PRIMARY;
            }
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

    _command.EmitterID[0] = 0;
    _command.EmitterID[1] = 0;
    _command.EmitterID[2] = 0;
    _command.EmitterID[3] = 0;
    _command.ListenerID = _parCmd.ListenerID;
    _command.Reserve = 0;
    _command.ParameterID = _parCmd.ParameterID;
    _command.SubParameterID = _parCmd.SubParameterID;

    for (_idx = 0; _idx <= 7; ++_idx) {
        _command.DataType[_idx] = static_cast<USINT>(_parCmd.DataType[_idx]);
    }

    _command.Data_0 = _parCmd.Data_0;
    _command.Data_1 = _parCmd.Data_1;
    _command.Data_2 = _parCmd.Data_2;
    _command.Data_3 = _parCmd.Data_3;
    _command.Data_4 = _parCmd.Data_4;
    _command.Data_5 = _parCmd.Data_5;
    _command.Data_6 = _parCmd.Data_6;
    _command.Data_7 = _parCmd.Data_7;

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

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.ParameterID[_idx]
            CreateCommandPayload.AddUint(_command.ParameterID[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.SubParameterID[_idx]
            CreateCommandPayload.AddUsint(_command.SubParameterID[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 7; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.DataType[_idx]
            CreateCommandPayload.AddUsint(_command.DataType[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_0[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_0[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_1[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_1[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_2[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_2[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_3[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_3[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_4[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_4[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_5[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_5[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_6[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_6[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 3; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.Data_7[_idx]
            CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Data_7[_idx]));
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    _command.RCParameter = _parCmd.RCParameter;
    CreateCommandPayload.AddBool(_command.RCParameter);
    _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_WriteSystemVariableFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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

    // Create log entry for ParameterID[_idx]
    for (_idx = 0; _idx <= 7; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.ParameterID
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ParameterID[{2}] = {1}", INT_TO_STRING(_command.ParameterID[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for SubParameterID[_idx]
    for (_idx = 0; _idx <= 7; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.SubParameterID
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SubParameterID[{2}] = {1}", INT_TO_STRING(_command.SubParameterID[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for DataType[_idx]
    for (_idx = 0; _idx <= 7; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.DataType
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DataType[{2}] = {1}", DATA_TYPE_TO_STRING(static_cast<DataType>(_command.DataType[_idx])), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_0[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_0
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_0[{2}] = {1}", INT_TO_STRING(_command.Data_0[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_1[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_1
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_1[{2}] = {1}", INT_TO_STRING(_command.Data_1[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_2[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_2
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_2[{2}] = {1}", INT_TO_STRING(_command.Data_2[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_3[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_3
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_3[{2}] = {1}", INT_TO_STRING(_command.Data_3[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_4[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_4
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_4[{2}] = {1}", INT_TO_STRING(_command.Data_4[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_5[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_5
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_5[{2}] = {1}", INT_TO_STRING(_command.Data_5[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_6[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_6
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_6[{2}] = {1}", INT_TO_STRING(_command.Data_6[_idx]), INT_TO_STRING(_idx));
    }

    // Create log entry for Data_7[_idx]
    for (_idx = 0; _idx <= 3; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.Data_7
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Data_7[{2}] = {1}", INT_TO_STRING(_command.Data_7[_idx]), INT_TO_STRING(_idx));
    }
}

BOOL MC_WriteSystemVariableFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_WriteSystemVariableFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    ProcessingMode = ::srci::ProcessingMode::PARALLEL;
    SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    return FB_init;
}

void MC_WriteSystemVariableFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(WriteSystemVariableOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.InvocationCounter = _response.InvocationCounter;
        OutCmd.OriginID = _response.OriginID;
        OutCmd.RestartRequested = _response.RestartRequested;
    }
}

DINT MC_WriteSystemVariableFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    // execution context of the command for the check in the base (spec 5.5.12)
    _ctxUsed = true;
    _ctxActualProcessingMode = ProcessingMode;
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(WriteSystemVariableOutCmd)));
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

void MC_WriteSystemVariableFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags
    CommandAborted = false;
    CommandInterrupted = false;
    Done = false;

    // Update RestartRequested flag
    RestartRequested = _response.RestartRequested;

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

DINT MC_WriteSystemVariableFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(WriteSystemVariableRecvData)));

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
        // Get Response.RestartRequested
        _response.RestartRequested = ResponseData.GetBool();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_WriteSystemVariableFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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
    // Create log entry for RestartRequested
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RestartRequested = {1}", BOOL_TO_STRING(_response.RestartRequested));
}

DINT MC_WriteSystemVariableFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    RestartRequested = false;
    CommandBuffered = false;
    CommandAborted = false;
    CommandInterrupted = false;
    return Reset;
}

}  // namespace srci
