// SRCI Robot Library - C++ client: MC_CollisionDetectionFB (ST source: POUs/Additional/MC_CollisionDetection/MC_CollisionDetectionFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_CollisionDetection/MC_CollisionDetectionFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_INT.hpp"
#include "srci/functions/Convert/TO_STRING/COLLISION_REACTION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/PROCESSING_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SEQUENCE_FLAG_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/THRESHOLD_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/VALID_REAL_TO_STRING.hpp"

namespace srci {

void MC_CollisionDetectionFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();
}

BOOL MC_CollisionDetectionFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 53, BYTE> Payload = ARRAY<1, 53, BYTE>();
    // Null Byte array
    ARRAY<1, 53, BYTE> Null = ARRAY<1, 53, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 53, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(CollisionDetectionSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 53, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 53, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_CollisionDetectionFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.CollisionDetection;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseExecuteFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_CollisionDetectionFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(CollisionDetectionParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(CollisionDetectionParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_CollisionDetectionFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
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

    // Check ProcessingMode valid ?
    if (((ProcessingMode != ::srci::ProcessingMode::BUFFERED) && (ProcessingMode != ::srci::ProcessingMode::ABORTING)) && (ProcessingMode != ::srci::ProcessingMode::PARALLEL)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ProcessingMode = {1}", PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }

    // Check SequenceFlag valid ?
    // default with Parallel
    if (((SequenceFlag != ::srci::SequenceFlag::NO_SEQUENCE) && (SequenceFlag != ::srci::SequenceFlag::PRIMARY_SEQUENCE)) && (SequenceFlag != ::srci::SequenceFlag::SECONDARY_SEQUENCE)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_NOT_ALLOWED), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1}", SEQUENCE_FLAG_TO_STRING(SequenceFlag));
        return CheckParameterValid;
    }

    // Check ParCmd.ReactionMode valid ?
    if ((ParCmd.ReactionMode < CollisionReactionMode::STANDING_STILL) || (ParCmd.ReactionMode > CollisionReactionMode::REVERSED_MOVEMENT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReactionMode = {1}", COLLISION_REACTION_MODE_TO_STRING(ParCmd.ReactionMode));
        return CheckParameterValid;
    }

    // Check ParCmd.ThresholdMode valid ?
    if ((ParCmd.ThresholdMode != ThresholdMode::AUTOMATIC) && (ParCmd.ThresholdMode != ThresholdMode::MANUAL)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ThresholdMode = {1}", THRESHOLD_MODE_TO_STRING(ParCmd.ThresholdMode));
        return CheckParameterValid;
    }

    // Check ParCmd.Sensitivity valid ?
    // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
    if (((SysDepIsValidReal(ParCmd.Sensitivity) == false) || (ParCmd.Sensitivity < 0)) || (ParCmd.Sensitivity > 200)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.Sensitivity = {1}", VALID_REAL_TO_STRING(ParCmd.Sensitivity));
        return CheckParameterValid;
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check ParCmd.SensitivityAxis valid ?
        // OR_ELSE - ST evaluates OR completely, a comparison with NaN raises an FPU exception
        if (((SysDepIsValidReal(ParCmd.SensitivityAxis[_idx]) == false) || (ParCmd.SensitivityAxis[_idx] < 0)) || (ParCmd.SensitivityAxis[_idx] > 200)) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SensitivityAxis[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.SensitivityAxis[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check ParCmd.LimitAxis valid ?
        if (SysDepIsValidReal(ParCmd.LimitAxis[_idx]) == false) {
            // Parameter not valid
            CheckParameterValid = false;
            // Set error
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
            // Create log entry
            this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LimitAxis[{2}] = {1}", VALID_REAL_TO_STRING(ParCmd.LimitAxis[_idx]), INT_TO_STRING(_idx));
            break;
            return CheckParameterValid;
        }
    }

    // Check ParCmd.UnitLimitAxis valid ?
    if (((ParCmd.UnitLimitAxis != to_int(UnitLimitAxis::PERCENTAGE)) && (ParCmd.UnitLimitAxis != to_int(UnitLimitAxis::NEWTONMETER))) && (ParCmd.UnitLimitAxis != to_int(UnitLimitAxis::MILLIAMPERE))) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.UnitLimitAxis = {1}", THRESHOLD_MODE_TO_STRING(static_cast<ThresholdMode>(ParCmd.UnitLimitAxis)));
        return CheckParameterValid;
    }

    // trigger IDs and SequenceFlag (table 7-1, 5.5.12.4, e.g. table 6-496)
    // not for DEACTIVATE (it is sent with the SequenceFlag of the command it ends)
    if ((CheckParameterValid && (ProcessingMode != ::srci::ProcessingMode::DEACTIVATE)) && (((((ProcessingMode == ::srci::ProcessingMode::BUFFERED) || (ProcessingMode == ::srci::ProcessingMode::ABORTING)) || (ProcessingMode == ::srci::ProcessingMode::TRIGGER_BUFFERED)) || (ProcessingMode == ::srci::ProcessingMode::TRIGGER_ABORTING)) == (SequenceFlag == ::srci::SequenceFlag::NO_SEQUENCE))) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SEQFLAG_INVALID_IN_PROC_MODE), true);
        // Create log entry
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter SequenceFlag = {1} with ProcessingMode = {2}", SEQUENCE_FLAG_TO_STRING(SequenceFlag), PROCESSING_MODE_TO_STRING(ProcessingMode));
        return CheckParameterValid;
    }
    // ParCmd.ProcessingMode / ParCmd.SequenceFlag are not used (the inputs are sent) - no check
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_CollisionDetectionFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // internal index for loops
    DINT _idx = 0;
    // set command parameter
    _command.CmdTyp = CmdType::CollisionDetection;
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

    _command.ActivateMonitoring = _parCmd.ActivateMonitoring;
    _command.UnitLimitAxis = _parCmd.UnitLimitAxis;
    _command.ThresholdMode = _parCmd.ThresholdMode;
    _command.ReactionMode = _parCmd.ReactionMode;
    _command.Sensitivity = REAL_TO_PERCENT_INT(_parCmd.Sensitivity, true);
    _command.SensitivityAxis[0] = REAL_TO_PERCENT_INT(_parCmd.SensitivityAxis[0], true);
    _command.SensitivityAxis[1] = REAL_TO_PERCENT_INT(_parCmd.SensitivityAxis[1], true);
    _command.SensitivityAxis[2] = REAL_TO_PERCENT_INT(_parCmd.SensitivityAxis[2], true);
    _command.SensitivityAxis[3] = REAL_TO_PERCENT_INT(_parCmd.SensitivityAxis[3], true);
    _command.SensitivityAxis[4] = REAL_TO_PERCENT_INT(_parCmd.SensitivityAxis[4], true);
    _command.SensitivityAxis[5] = REAL_TO_PERCENT_INT(_parCmd.SensitivityAxis[5], true);
    _command.SensitivityAxis[6] = REAL_TO_PERCENT_INT(_parCmd.SensitivityAxis[6], true);
    _command.LimitAxis[0] = _parCmd.LimitAxis[0];
    _command.LimitAxis[1] = _parCmd.LimitAxis[1];
    _command.LimitAxis[2] = _parCmd.LimitAxis[2];
    _command.LimitAxis[3] = _parCmd.LimitAxis[3];
    _command.LimitAxis[4] = _parCmd.LimitAxis[4];
    _command.LimitAxis[5] = _parCmd.LimitAxis[5];
    _command.LimitAxis[6] = _parCmd.LimitAxis[6];

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ActivateMonitoring
        CreateCommandPayload.AddBool(_command.ActivateMonitoring);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.UnitLimitAxis
        CreateCommandPayload.AddUsint(_command.UnitLimitAxis);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ThresholdMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.ThresholdMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ReactionMode
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.ReactionMode));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Sensitivity
        CreateCommandPayload.AddInt(_command.Sensitivity);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.SensitivityAxis[x]
            CreateCommandPayload.AddInt(_command.SensitivityAxis[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    for (_idx = 0; _idx <= 6; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.LimitAxis[x]
            CreateCommandPayload.AddReal(_command.LimitAxis[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_CollisionDetectionFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ActivateMonitoring
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ActivateMonitoring = {1}", BOOL_TO_STRING(_command.ActivateMonitoring));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for UnitLimitAxis
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.UnitLimitAxis = {1}", INT_TO_STRING(_command.UnitLimitAxis));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ThresholdMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ThresholdMode = {1}", THRESHOLD_MODE_TO_STRING(_command.ThresholdMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ReactionMode
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ReactionMode = {1}", COLLISION_REACTION_MODE_TO_STRING(_command.ReactionMode));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Sensitivity
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Sensitivity = {1}", INT_TO_STRING(_command.Sensitivity));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SensitivityAxis[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensitivityAxis[1] = {1}", INT_TO_STRING(_command.SensitivityAxis[1]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SensitivityAxis[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensitivityAxis[2] = {1}", INT_TO_STRING(_command.SensitivityAxis[2]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SensitivityAxis[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensitivityAxis[3] = {1}", INT_TO_STRING(_command.SensitivityAxis[3]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SensitivityAxis[4]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensitivityAxis[4] = {1}", INT_TO_STRING(_command.SensitivityAxis[4]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SensitivityAxis[5]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensitivityAxis[5] = {1}", INT_TO_STRING(_command.SensitivityAxis[5]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SensitivityAxis[6]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SensitivityAxis[6] = {1}", INT_TO_STRING(_command.SensitivityAxis[6]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitAxis[1]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitAxis[1] = {1}", REAL_TO_STRING(_command.LimitAxis[1]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitAxis[2]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitAxis[2] = {1}", REAL_TO_STRING(_command.LimitAxis[2]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitAxis[3]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitAxis[3] = {1}", REAL_TO_STRING(_command.LimitAxis[3]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitAxis[4]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitAxis[4] = {1}", REAL_TO_STRING(_command.LimitAxis[4]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitAxis[5]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitAxis[5] = {1}", REAL_TO_STRING(_command.LimitAxis[5]));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LimitAxis[6]
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LimitAxis[6] = {1}", REAL_TO_STRING(_command.LimitAxis[6]));
}

BOOL MC_CollisionDetectionFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_CollisionDetectionFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    ProcessingMode = ::srci::ProcessingMode::PARALLEL;
    SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    return FB_init;
}

DINT MC_CollisionDetectionFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(CollisionDetectionOutCmd)));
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

void MC_CollisionDetectionFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags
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

DINT MC_CollisionDetectionFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(CollisionDetectionRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_CollisionDetectionFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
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

DINT MC_CollisionDetectionFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    CommandAborted = false;
    CommandInterrupted = false;
    return Reset;
}

}  // namespace srci
