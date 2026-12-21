// SRCI Robot Library - C++ client: RobotLibraryBaseFB (ST source: POUs/_internal/BaseFBs/RobotLibraryBaseFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"
#include "srci/fb/_internal/LogFBs/AxesGroupMessageLogFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/EXECUTION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/MESSAGE_CODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/WORD_TO_STRING_HEX.hpp"

namespace srci {

void RobotLibraryBaseFB::operator()() {
    // the AxesGroup input must not change while a command of this block is running
    if (((_uniqueID != 0U) && _axesGroupStored) && (!Error)) {
        if (static_cast<const void*>(_axesGroupAdr) != static_cast<const void*>(adr(&(*AxesGroup)))) {
            _axesGroupAdr->Acyclic.ActiveCommandRegister.RemoveCmd(_uniqueID);
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_AXESGROUP_CHANGED), true);
            // Create log entry (the command keeps running on the RC of the first axes group)
            this->CreateLogMessagePara1(AxesGroup->State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "AxesGroup of {1} changed while the command was running", MyType());
            this->OnUpdateStateFlags(CmdMessageState::ERROR);
        }
    }
    if (_uniqueID == 0U) {
        _axesGroupStored = false;
    } else if (!_axesGroupStored) {
        _axesGroupAdr = ptr_cast<::srci::AxesGroup>(adr(&(*AxesGroup)));
        _axesGroupStored = true;
    }

    this->OnCall((*AxesGroup));
    this->OnExecRun((*AxesGroup));
    // no response of the RC within _timeoutCmd after the command was added
    // -> error (before: _timerCmd was started but never evaluated, the FB stayed Busy)
    if (((_uniqueID != 0U) && (_rspHeader.State == CmdMessageState::EMPTY)) && (!Error)) {
        if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
            AxesGroup->Acyclic.ActiveCommandRegister.RemoveCmd(_uniqueID);
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), true);
            // Create log entry
            this->CreateLogMessage(AxesGroup->State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "No response of the RC within the command timeout");
            this->OnUpdateStateFlags(CmdMessageState::ERROR);
        }
    }
    this->CheckParameterChanged((*AxesGroup));

    if (AxesGroup->State.OnlineChange_R.Q) {
        this->OnOnlineChange((*AxesGroup));
    }
    // Error follows ErrorID in the same cycle, and with Error the other state outputs
    // are reset (Busy/Active/Done/CommandAborted exclusive, spec table 5-45)
    Error = HasError();

    if (Error) {
        this->OnUpdateStateFlags(CmdMessageState::ERROR);
    }
}

DINT RobotLibraryBaseFB::CallBack(const AxesGroupAcyclicAcrEntryRspBuffer& RspData, const SystemTime& Timestamp) {
    DINT CallBack = 0;
    // a response for a command the block has already left (Reset after Done / Error, e.g. an
    // error of the client) is ignored; before, a late response (also 16#8617 of the reset of the register)
    // set ErrorID of a block that was idle again
    if (_uniqueID == 0U) {
        return CallBack;
    }

    // Create log entry
    this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Callback reveiced in FB {1} <{2}>", MyType(), Name);

    ResponseData.Reset();
    ResponseData.Payload = RspData.Payload;
    ResponseData.PayloadLen = RspData.PayloadLen;
    this->ParseResponsePayload(ResponseData, Timestamp);

    // set flag for response received
    _responseReceived = true;
    // Error follows ErrorID in the same cycle, and with Error the other state outputs
    // are reset (Busy/Active/Done/CommandAborted exclusive, spec table 5-45)
    Error = HasError();

    if (Error) {
        this->OnUpdateStateFlags(CmdMessageState::ERROR);
    }
    return CallBack;
}

BOOL RobotLibraryBaseFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    Error = true;
    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_FUNCTION_NOT_SUPPORTED);
    ErrorAddTxt = CONCAT(this->_myType, " ");
    ErrorAddTxt = CONCAT(ErrorAddTxt, this->Name);

    // Create log entry
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Execution canceled, because function <{1}> is not supported by the robot controller", _myType);
    return CheckFunctionSupported;
}

BOOL RobotLibraryBaseFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    if (CheckParameterChanged) {
        AxesGroup.Acyclic.ActiveCommandRegister.set_NotifyParameterChanged(_uniqueID);
    }
    return CheckParameterChanged;
}

BOOL RobotLibraryBaseFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;
    return CheckParameterValid;
}

RobotLibraryCommandDataFB RobotLibraryBaseFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Reset all variables
    CreateCommandPayload.Reset();
    // Add CmdType
    CreateCommandPayload.AddUint(static_cast<UINT>(_cmdHeader.CmdTyp));
    // Add Reserve_ExecMode
    CreateCommandPayload.AddHalfBytes(0, static_cast<BYTE>(_cmdHeader.ExecMode));
    // Add ParSeq_Priority
    CreateCommandPayload.AddHalfBytes(_cmdHeader.ParSeq, static_cast<BYTE>(_cmdHeader.Priority));

    // undefined ExecutionMode (spec table 5-75) -> error, not sent
    switch (_cmdHeader.ExecMode) {
        case ExecutionMode::SEQUENCE_PRIMARY:
        case ExecutionMode::SEQUENCE_ABORT_OTHERS_PRIMARY:
        case ExecutionMode::PARALLEL:
        case ExecutionMode::CONTINUOUS:
        case ExecutionMode::TRIGGER_MULTIPLE:
        case ExecutionMode::SEQUENCE_SECONDARY:
        case ExecutionMode::SEQUENCE_ABORT_OTHERS_SECONDARY:
        case ExecutionMode::STOP_PARALLEL_CONTINUOUS_TRIGGER: {
            break;
        }
        default: {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PARAM_EXECUTION_MODE), true);
            // Create log entry
            this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid ExecutionMode = {1}", EXECUTION_MODE_TO_STRING(_cmdHeader.ExecMode));
            this->OnUpdateStateFlags(CmdMessageState::ERROR);
            break;
        }
    }
    return CreateCommandPayload;
}

void RobotLibraryBaseFB::OnApplyOutCmd(CmdMessageState State) {
}

void RobotLibraryBaseFB::OnCall(::srci::AxesGroup& AxesGroup) {
    // map numeric value to enum, so that the corresponding message text is directly shown by the tooltip
    ErrorIdEnum = static_cast<RobotLibraryErrorIdEnum>(ErrorID);
    WarningIdEnum = static_cast<RobotLibraryWarningIdEnum>(WarningID);
    InfoIdEnum = static_cast<RobotLibraryInfoIdEnum>(InfoID);

    Error = HasError();

    InternalLogger = &AxesGroup.MessageLog;
    ExternalLogger = AxesGroup.MessageLog.ExternalLogger;
    LogLevel = AxesGroup.MessageLog.LogLevel;

    // building rising edges for error, warning, info number detected
    _error_R.CLK = ErrorID != LINT(RobotLibraryConstants::OK);
    _error_R();
    _warning_R.CLK = WarningID != LINT(RobotLibraryConstants::OK);
    _warning_R();
    _info_R.CLK = InfoID != LINT(RobotLibraryConstants::OK);
    _info_R();

    // the user defined command name belongs into the message text (spec 5.5.11,
    // table 5-47 "[Robot] [Client] [MoveLinAbs] [MoveToP1] [text]")
    _messageSource = MyType();

    if (Name != "") {
        _messageSource = CONCAT(MyType(), CONCAT(" [", CONCAT(Name, "]")));
    }

    // every message of the command - also the client-side ones (e.g. parameter errors,
    // before: only with the severity of the last response of the RC) - goes into the message
    // buffer, with ACR entry and command type
    // was <
    if (_error_R.Q && (LogLevel <= Severity::ERROR)) {
        _alarmMessage.Severity = Severity::ERROR;
        if ((ErrorID == _rspHeader.AlarmMessageCode) && (_rspHeader.AlarmMessageSeverity > Severity::ERROR)) {
            _alarmMessage.Severity = _rspHeader.AlarmMessageSeverity;  // e.g. fatal error of the RC
        }
        _alarmMessage.Timestamp = AxesGroup.State.SystemTime;
        _alarmMessage.MessageType = MessageType::CMD;
        _alarmMessage.MessageCode = static_cast<DWORD>(ErrorID);
        _alarmMessage.AcrID = convert<UINT>(_uniqueID);
        _alarmMessage.CmdType = static_cast<UINT>(_cmdHeader.CmdTyp);
        _alarmMessage.MessageText = CONCAT(_messageSource, CONCAT(" : ", MESSAGE_CODE_TO_STRING(static_cast<DWORD>(ErrorID))));
        AxesGroup.MessageLog.AddMessageLog(_alarmMessage);
    }
    // was <
    if (_warning_R.Q && (LogLevel <= Severity::WARNING)) {
        _alarmMessage.Severity = Severity::WARNING;
        if ((WarningID == _rspHeader.AlarmMessageCode) && (_rspHeader.AlarmMessageSeverity > Severity::WARNING)) {
            _alarmMessage.Severity = _rspHeader.AlarmMessageSeverity;  // e.g. fatal error of the RC
        }
        _alarmMessage.Timestamp = AxesGroup.State.SystemTime;
        _alarmMessage.MessageType = MessageType::CMD;
        _alarmMessage.MessageCode = static_cast<DWORD>(WarningID);
        _alarmMessage.AcrID = convert<UINT>(_uniqueID);
        _alarmMessage.CmdType = static_cast<UINT>(_cmdHeader.CmdTyp);
        _alarmMessage.MessageText = CONCAT(_messageSource, CONCAT(" : ", MESSAGE_CODE_TO_STRING(static_cast<DWORD>(WarningID))));
        AxesGroup.MessageLog.AddMessageLog(_alarmMessage);
    }
    // was <
    if (_info_R.Q && (LogLevel <= Severity::INFO)) {
        _alarmMessage.Severity = Severity::INFO;
        if ((InfoID == _rspHeader.AlarmMessageCode) && (_rspHeader.AlarmMessageSeverity > Severity::INFO)) {
            _alarmMessage.Severity = _rspHeader.AlarmMessageSeverity;  // e.g. fatal error of the RC
        }
        _alarmMessage.Timestamp = AxesGroup.State.SystemTime;
        _alarmMessage.MessageType = MessageType::CMD;
        _alarmMessage.MessageCode = static_cast<DWORD>(InfoID);
        _alarmMessage.AcrID = convert<UINT>(_uniqueID);
        _alarmMessage.CmdType = static_cast<UINT>(_cmdHeader.CmdTyp);
        _alarmMessage.MessageText = CONCAT(_messageSource, CONCAT(" : ", MESSAGE_CODE_TO_STRING(static_cast<DWORD>(InfoID))));
        AxesGroup.MessageLog.AddMessageLog(_alarmMessage);
    }

    if (_error_R.Q) {
        // Create log entry
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Error with ID: 16#{1} in FB {2} received ", WORD_TO_STRING_HEX(ErrorID), MyType());
    }

    if (_warning_R.Q) {
        // Create log entry
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Warning with ID: 16#{1} in FB {2} received ", WORD_TO_STRING_HEX(WarningID), MyType());
    }

    if (_info_R.Q) {
        // Create log entry
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Info with ID: 16#{1} in FB {2} received ", WORD_TO_STRING_HEX(InfoID), MyType());
    }
}

DINT RobotLibraryBaseFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    return OnExecRun;
}

DINT RobotLibraryBaseFB::OnOnlineChange(::srci::AxesGroup& AxesGroup) {
    DINT OnOnlineChange = 0;
    // update pointer to command FB
    AxesGroup.Acyclic.ActiveCommandRegister.OnOnlineChange(_uniqueID, this);
    return OnOnlineChange;
}

void RobotLibraryBaseFB::OnUpdateStateFlags(CmdMessageState State) {
}

DINT RobotLibraryBaseFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // reset message IDs
    // InfoID/WarningID/ErrorID are held until the falling edge of Execute/Enable
    // (Reset), a response without message must not clear them (spec 5.5.10)
    // get State
    _rspHeader.State = static_cast<CmdMessageState>(ResponseData.GetHalfeByte1(false));
    // get ParSeq
    _rspHeader.ParSeq = static_cast<USINT>(ResponseData.GetHalfeByte2(true));
    // get AlarmMessageSeverity
    _rspHeader.AlarmMessageSeverity = static_cast<Severity>(ResponseData.GetSint());
    // get AlarmMessageCode
    _rspHeader.AlarmMessageCode = ResponseData.GetUint();

    // Update InfoID / WarningID / ErrorID
    switch (_rspHeader.AlarmMessageSeverity) {

        // Informative message
        case Severity::INFO: {
            this->SetInfo(static_cast<WORD>(_rspHeader.AlarmMessageCode), true);
            break;
        }
        // Warning message
        case Severity::WARNING: {
            this->SetWarning(static_cast<WORD>(_rspHeader.AlarmMessageCode), true);
            break;
        }
        // Error message
        case Severity::ERROR: {
            this->SetError(static_cast<WORD>(_rspHeader.AlarmMessageCode), true);
            break;
        }
        // Fataö error message
        case Severity::FATAL_ERROR: {
            this->SetError(static_cast<WORD>(_rspHeader.AlarmMessageCode), true);
            break;
        }
        default: {
            break;
        }
    }

    // state ERROR without error code (or with severity INFO/WARNING) -> 16#8613
    if ((_rspHeader.State == CmdMessageState::ERROR) && (ErrorID == LINT(RobotLibraryConstants::OK))) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_ROBOT_ERROR_NO_ID), true);
        // Create log entry
        this->CreateLogMessage(Timestamp, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Response of the RC with state ERROR but without error code");
    }
    ParseResponsePayload = ResponseData.PayloadPtr;
    return ParseResponsePayload;
}

DINT RobotLibraryBaseFB::Reset() {
    DINT Reset = 0;
    _parameterUpdateInternal = false;
    _responseReceived = false;

    _uniqueID = 0;
    _rspHeader.State = CmdMessageState::EMPTY;  // no response yet
    _stepCmd = 0;
    Error = false;
    ErrorID = 0;
    WarningID = 0;
    InfoID = 0;

    Reset = RobotLibraryConstants::OK;
    return Reset;
}

void RobotLibraryBaseFB::SetError(WORD ErrorID, BOOL Overwrite) {
    if ((!HasError()) || Overwrite) {
        this->ErrorID = ErrorID;
    }
}

void RobotLibraryBaseFB::SetInfo(WORD InfoID, BOOL Overwrite) {
    if ((!HasInfo()) || Overwrite) {
        this->InfoID = InfoID;
    }
}

void RobotLibraryBaseFB::SetWarning(WORD WarningID, BOOL Overwrite) {
    if ((!HasWarning()) || Overwrite) {
        this->WarningID = WarningID;
    }
}

BOOL RobotLibraryBaseFB::HasError() {
    BOOL HasError = false;
    HasError = ErrorID != to_int(RobotLibraryErrorIdEnum::NO_ERROR);
    return HasError;
}

BOOL RobotLibraryBaseFB::HasInfo() {
    BOOL HasInfo = false;
    HasInfo = InfoID != to_int(RobotLibraryInfoIdEnum::NO_INFO);
    return HasInfo;
}

BOOL RobotLibraryBaseFB::HasWarning() {
    BOOL HasWarning = false;
    HasWarning = WarningID != to_int(RobotLibraryWarningIdEnum::NO_WARNING);
    return HasWarning;
}

}  // namespace srci
