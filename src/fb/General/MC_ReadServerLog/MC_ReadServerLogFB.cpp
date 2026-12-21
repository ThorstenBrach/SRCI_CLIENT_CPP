// SRCI Robot Library - C++ client: MC_ReadServerLogFB (ST source: POUs/General/MC_ReadServerLog/MC_ReadServerLogFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/General/MC_ReadServerLog/MC_ReadServerLogFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"

namespace srci {

void MC_ReadServerLogFB::operator()() {
    RobotLibraryBaseExecuteFB::operator()();

    // store the received part of the log (LogFile is only reachable in the call of the block)
    this->StoreLogContent((*AxesGroup), LogFile);
}

BOOL MC_ReadServerLogFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 27, BYTE> Payload = ARRAY<1, 27, BYTE>();
    // Null Byte array
    ARRAY<1, 27, BYTE> Null = ARRAY<1, 27, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 27, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(ReadServerLogSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 27, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 27, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_ReadServerLogFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    // ReadServerLog is a mandatory function of the profile Core (spec table 6-119): the RC
    // reports no bit for it in RCSupportedFunctions
    CheckFunctionSupported = true;
    return CheckFunctionSupported;
}

BOOL MC_ReadServerLogFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // The parameters of the transfer are taken with the rising edge of Execute; during the transfer
    // only the block itself sends updates (next part of the log: Offset, end: Enable FALSE)
    if (_stepCmd == 0) {
        return CheckParameterChanged;
    }

    if (_parameterUpdateInternal) {
        // reset internal flag for send parameter update
        _parameterUpdateInternal = false;
        // inc parameter sequence
        _command.ParSeq = static_cast<BYTE>(_command.ParSeq + 1);
        // update command data
        CommandData = this->CreateCommandPayload(AxesGroup);  // ( Access via reference to rCommandFB in ACR )
        // notify active command register
        AxesGroup.Acyclic.ActiveCommandRegister.set_NotifyParameterChanged(_uniqueID);
    }
    return CheckParameterChanged;
}

BOOL MC_ReadServerLogFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;

    // Check ParCmd.ExportMode: only 0 (output LogFile), the export to a file is optional (table 6-119)
    if (ParCmd.ExportMode != 0) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_EXPORTMODE_NOT_EXIST), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExportMode = {1}", INT_TO_STRING(ParCmd.ExportMode));
        return CheckParameterValid;
    }

    // Check ParCmd.StartLine: the first line is 1 (log header)
    if (ParCmd.StartLine == 0U) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.StartLine = {1}", INT_TO_STRING(ParCmd.StartLine));
        return CheckParameterValid;
    }

    // Check ParCmd.ServerLogID: -1 (latest), 0 (oldest) or an ID
    if (ParCmd.ServerLogID < -1) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ServerLogID = {1}", INT_TO_STRING(ParCmd.ServerLogID));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_ReadServerLogFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // internal index for loops
    DINT _idx = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::ReadServerLog;
    // spec table 6-121: parallel only (default of ExecMode, FB_init)
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.Reserve = 0;
    // -1 (latest) -> 16#FFFF
    _command.ServerLogID = convert<UINT>(_parCmd.ServerLogID);
    _command.StartLine = _parCmd.StartLine;
    for (_idx = 0; _idx <= 9; ++_idx) {
        _command.ContextFilter[_idx] = _parCmd.ContextFilter[_idx];
    }

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseExecuteFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Enable
        CreateCommandPayload.AddBool(_command.Enable);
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
        // add command.ServerLogID
        CreateCommandPayload.AddUint(_command.ServerLogID);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.StartLine
        CreateCommandPayload.AddUdint(_command.StartLine);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Offset
        CreateCommandPayload.AddUdint(_command.Offset);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    for (_idx = 0; _idx <= 9; ++_idx) {
        // Check parameter must be added ?
        if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
            // add command.ContextFilter[x]
            CreateCommandPayload.AddUsint(_command.ContextFilter[_idx]);
            // inc parameter counter
            _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
        }
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_ReadServerLogFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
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
    // Create log entry for Command.Enable
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Enable = {1}", BOOL_TO_STRING(_command.Enable));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Command.Reserve
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Reserve = {1}", INT_TO_STRING(_command.Reserve));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Command.ServerLogID
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ServerLogID = {1}", INT_TO_STRING(_command.ServerLogID));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Command.StartLine
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.StartLine = {1}", INT_TO_STRING(_command.StartLine));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Command.Offset
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Offset = {1}", INT_TO_STRING(_command.Offset));

    for (_idx = 0; _idx <= 9; ++_idx) {
        // Return if no parameter is remaining...
        if (ParameterCnt == 0) {
            return;
        }
        // dec remaining parameter(s)
        ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
        // Create log entry for Command.ContextFilter
        this->CreateLogMessagePara2(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ContextFilter[{2}] = {1}", INT_TO_STRING(_command.ContextFilter[_idx]), INT_TO_STRING(_idx));
    }
}

BOOL MC_ReadServerLogFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ReadServerLogFB");

    // spec 6.2.6: processed with low priority because of its processing time
    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::LOW;
    return FB_init;
}

void MC_ReadServerLogFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadServerLogOutCmd)));
    }
    // the counters of the log come with every part (StoreLogContent), the received lines are counted there
}

DINT MC_ReadServerLogFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    RobotLibraryBaseExecuteFB::OnExecRun(AxesGroup);

    switch (_stepCmd) {

        case 0: {
            if ((_execute_R.Q || _restart) && (!Error)) {
                _restart = false;
                // Check function is supported and parameter are valid ?
                if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadServerLogOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // first element of LogFile, no open line
                    _line = 0;
                    _lines = 0;
                    _lineOpen = false;
                    _lineLen = 0;
                    _contentReceived = false;
                    _offsetHandled = false;
                    // transfer on, first request
                    _command.Enable = true;
                    _command.Offset = 1;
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
            // command again. SRCI SDK 1.1 keeps the read position of a running command, so the transfer
            // ends first (Enable FALSE) and the command is added again (new ACR entry).
            if (_executeRestart_R.Q && (!_restart)) {
                _restart = true;
                _command.Enable = false;
                _parameterUpdateInternal = true;
            }

            // Wait for responce received
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;

                switch (_response.State) {
                    case CmdMessageState::DONE: {
                        if (_restart) {
                            // the old transfer ended: start again (step 00)
                            this->Reset();
                            _restart = true;
                        } else {
                            this->OnUpdateStateFlags(_response.State);
                            // set timeout
                            SetTimeout(_timeoutCmd, &_timerCmd);
                            // inc step counter
                            _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                        }
                        break;
                    }

                    case CmdMessageState::ABORTED:
                    case CmdMessageState::ERROR: {
                        _restart = false;
                        this->OnUpdateStateFlags(_response.State);
                        // set timeout
                        SetTimeout(_timeoutCmd, &_timerCmd);
                        // inc step counter
                        _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                        break;
                    }
                    default: {
                        this->OnUpdateStateFlags(_response.State);
                        // a part of the log for the current request ? (responses to older requests are ignored)
                        if (((_command.Enable && (!_restart)) && (!_offsetHandled)) && (_response.Offset == _command.Offset)) {
                            _offsetHandled = true;
                            _contentReceived = true;
                        }
                        break;
                    }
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
    if ((!Execute) && (!_restart)) {
        this->Reset();
    }
    return OnExecRun;
}

void MC_ReadServerLogFB::OnUpdateStateFlags(CmdMessageState State) {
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
            CommandBuffered = true;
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

DINT MC_ReadServerLogFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // Byte 13: line flags
    BYTE _flags = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseExecuteFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(ReadServerLogRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.AvailableLogLines
        _response.AvailableLogLines = ResponseData.GetUdint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.AvailableFilteredLogLines
        _response.AvailableFilteredLogLines = ResponseData.GetUdint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.LogContentLength
        _response.LogContentLength = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.IsStartOfLine / IsEndOfLine / EndOfLogReached
        _flags = ResponseData.GetByte();
        _response.IsStartOfLine = bit(_flags, 0);
        _response.IsEndOfLine = bit(_flags, 1);
        _response.EndOfLogReached = bit(_flags, 2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.LogLine
        _response.LogLine = ResponseData.GetUdint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Offset
        _response.Offset = ResponseData.GetUdint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining() && (_response.LogContentLength > 0)) {
        // Get Response.LogContent (LogContentLength characters)
        _response.LogContent = ResponseData.GetString(static_cast<DINT>(MIN<LINT>(convert<DINT>(_response.LogContentLength), RobotLibraryConstants::SERVER_LOG_CONTENT_MAX)));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_ReadServerLogFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AvailableLogLines
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.AvailableLogLines = {1}", INT_TO_STRING(_response.AvailableLogLines));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for AvailableFilteredLogLines
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.AvailableFilteredLogLines = {1}", INT_TO_STRING(_response.AvailableFilteredLogLines));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LogContentLength
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.LogContentLength = {1}", INT_TO_STRING(_response.LogContentLength));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for IsStartOfLine
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.IsStartOfLine = {1}", BOOL_TO_STRING(_response.IsStartOfLine));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LogLine
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.LogLine = {1}", INT_TO_STRING(_response.LogLine));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Offset
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Offset = {1}", INT_TO_STRING(_response.Offset));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LogContent
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.LogContent = {1}", _response.LogContent);
}

DINT MC_ReadServerLogFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseExecuteFB::Reset();

    Done = false;
    Busy = false;
    CommandBuffered = false;
    _restart = false;
    _contentReceived = false;
    _offsetHandled = false;
    _command.Enable = false;
    return Reset;
}

void MC_ReadServerLogFB::StoreLogContent(::srci::AxesGroup& AxesGroup, ArrayRef<STRING<1023>> LogFile) {
    // LogFile is full
    BOOL Full = false;
    if (!_contentReceived) {
        return;
    }
    _contentReceived = false;

    OutCmd.AvailableLogLines = _response.AvailableLogLines;
    OutCmd.AvailableFilteredLogLines = _response.AvailableFilteredLogLines;

    // a part of a log line ? (a response without log line: the RC had not read the log yet)
    if ((_response.LogLine > 0U) && ((_response.LogContentLength > 0) || _response.IsEndOfLine)) {
        // a new line starts in the next element of LogFile
        if (_response.IsStartOfLine || (!_lineOpen)) {
            _line = static_cast<DINT>(LINT(DINT(LogFile.lower())) + LINT(_lines));
            _lines = static_cast<DINT>(LINT(_lines) + 1);
            SysDepMemSet(adr(&LogFile[_line]), 0, UDINT(sizeof(STRING<1023>)));
            _lineLen = 0;
            _lineOpen = true;
        }

        // append the part (a line longer than LOG_LINE_LEN is cut)
        _copyLen = static_cast<DINT>(MIN<LINT>(convert<DINT>(_response.LogContentLength), LINT(RobotLibraryParameter::LOG_LINE_LEN) - LINT(_lineLen)));
        if (_copyLen > 0) {
            SysDepMemCpy(adr(&LogFile[_line]) + _lineLen, adr(&_response.LogContent), convert<UDINT>(_copyLen));
            _lineLen = static_cast<DINT>(LINT(_lineLen) + LINT(_copyLen));
        } else if (_response.LogContentLength > 0) {
            this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::WARNING, 0, "Log line {1} longer than LOG_LINE_LEN, cut", INT_TO_STRING(_response.LogLine));
        }

        if (_response.IsEndOfLine) {
            _lineOpen = false;
            OutCmd.ReceivedLogLines = static_cast<UDINT>(LINT(OutCmd.ReceivedLogLines) + 1);
            OutCmd.LogLine = _response.LogLine;
            if (_response.AvailableFilteredLogLines > 0U) {
                OutCmd.Progress = MIN<REAL>(static_cast<REAL>(100.0F), static_cast<REAL>((convert<REAL>(OutCmd.ReceivedLogLines) * 100.0F) / convert<REAL>(_response.AvailableFilteredLogLines)));
            }
        }
    }

    OutCmd.EndOfLogReached = _response.EndOfLogReached;
    // no element of LogFile left for another line
    Full = (!_lineOpen) && ((LINT(DINT(LogFile.lower())) + LINT(_lines)) > LINT(DINT(LogFile.upper())));

    if (_response.EndOfLogReached || Full) {
        // end of the transfer: Enable FALSE, the RC answers with DONE
        _command.Enable = false;
    } else {
        // next part of the log
        _command.Offset = static_cast<UDINT>(LINT(_command.Offset) + 1);
        _offsetHandled = false;
    }
    _parameterUpdateInternal = true;
}

}  // namespace srci
