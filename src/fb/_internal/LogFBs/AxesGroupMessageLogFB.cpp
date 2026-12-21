// SRCI Robot Library - C++ client: AxesGroupMessageLogFB (ST source: POUs/_internal/LogFBs/AxesGroupMessageLogFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/LogFBs/AxesGroupMessageLogFB.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

void AxesGroupMessageLogFB::operator()() {
}

void AxesGroupMessageLogFB::AddMessageLog(const AlarmMessage& MessageLog) {
    // internal index
    DINT _idx = 0;
    // internal index to delete
    DINT _idxFound = 0;
    // lowest Severity
    Severity _lowestSeverity = Severity::FATAL_ERROR;
    // temporary buffer ( must be one element less than the message log !!! )
    ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX - 1, AlarmMessage> _tmpBuffer = ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX - 1, AlarmMessage>();
    // Check entry must be added ?
    if ((LogLevel <= MessageLog.Severity) && (LogLevel > Severity::DEACTIVATE)) {
        // Check message buffer is full ?
        if (MessagesEntries >= LINT(RobotLibraryParameter::MESSAGE_LOG_MAX)) {
            // find lowest Severity
            {
                const LINT end_1 = RobotLibraryParameter::MESSAGE_LOG_MAX;
                for (_idx = 1; _idx <= end_1; ++_idx) {
                    // check entry has a lower severity ?
                    _lowestSeverity = static_cast<Severity>(to_int(MIN<LINT>(to_int(Messages[_idx].Severity), to_int(_lowestSeverity))));
                }
            }

            // search for the oldes message with a lower Severity
            for (_idx = RobotLibraryParameter::MESSAGE_LOG_MAX; _idx >= 1; --_idx) {
                // message found ?
                if ((Messages[_idx].Severity < MessageLog.Severity) && (Messages[_idx].Severity <= _lowestSeverity)) {
                    // save index to delete
                    _idxFound = _idx;
                    break;
                }
            }

            // check message must be deleted ?
            if (_idxFound > 0) {
                // shift all messages starting from the found index one position forwards
                {
                    const LINT end_2 = LINT(RobotLibraryParameter::MESSAGE_LOG_MAX) - 1;
                    for (_idx = _idxFound; _idx <= end_2; ++_idx) {
                        Messages[_idx] = Messages[LINT(_idx) + 1];
                    }
                }
            }
        }

        // shift all messages one position backwards
        // shift messages log entries
        SysDepMemCpy(adr(&_tmpBuffer[0]), adr(&Messages[0]), UDINT(sizeof(ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX - 1, AlarmMessage>)));
        SysDepMemCpy(adr(&Messages[1]), adr(&_tmpBuffer[0]), UDINT(sizeof(ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX - 1, AlarmMessage>)));

        // Add new message
        Messages[0].Timestamp = MessageLog.Timestamp;
        Messages[0].MessageType = MessageLog.MessageType;
        Messages[0].Severity = MessageLog.Severity;
        Messages[0].MessageText = MessageLog.MessageText;
        Messages[0].MessageCode = MessageLog.MessageCode;
        Messages[0].AcrID = MessageLog.AcrID;
        Messages[0].CmdType = MessageLog.CmdType;

        // inc message counter
        MessagesEntries = convert<UINT>(LIMIT<LINT>(0, MessagesEntries + 1, RobotLibraryParameter::MESSAGE_LOG_MAX));
    }
}

void AxesGroupMessageLogFB::AddMessageLogByParameter(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText) {
    // temporary message
    AlarmMessage _message = AlarmMessage();
    _message.Timestamp = Timestamp;
    _message.MessageType = MessageType;
    _message.MessageCode = MessageCode;
    _message.MessageText = MessageText;
    _message.Severity = Severity;

    // Add message to message buffer
    this->AddMessageLog(_message);
}

void AxesGroupMessageLogFB::AddSystemLog(const STRING<255>& SystemLog) {
    STRING<255> SystemLog_copy = SystemLog;
    // internal index
    DINT _idx = 0;
    // internal log message
    AlarmMessage _message = AlarmMessage();
    // temporary buffer ( must be one element less than the system log !!! )
    ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX - 1, STRING<255>> _tmpBuffer = ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX - 1, STRING<255>>();
    // shift system log entries
    SysDepMemCpy(adr(&_tmpBuffer[0]), adr(&SystemLogs[0]), UDINT(sizeof(ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX - 1, STRING<255>>)));
    SysDepMemCpy(adr(&SystemLogs[1]), adr(&_tmpBuffer[0]), UDINT(sizeof(ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX - 1, STRING<255>>)));

    // Delete CR from system log message
    SystemLog_copy = StrReplace(SystemLog_copy, "\015", "");
    // Delete LF from system log message
    SystemLog_copy = StrReplace(SystemLog_copy, "\012", "");

    // Add System log to buffer
    SystemLogs[0] = SystemLog_copy;

    // inc SystemLog counter
    SystemLogEntries = convert<UINT>(LIMIT<LINT>(0, SystemLogEntries + 1, RobotLibraryParameter::SYSTEM_LOG_MAX));
}

BOOL AxesGroupMessageLogFB::CheckMessageCodePresent(DWORD MessageCode) {
    BOOL CheckMessageCodePresent = false;
    // internal index for loops
    DINT _idx = 0;
    {
        const LINT end_1 = RobotLibraryParameter::MESSAGE_LOG_MAX;
        for (_idx = 0; _idx <= end_1; ++_idx) {
            if (Messages[_idx].MessageCode == MessageCode) {
                CheckMessageCodePresent = true;
                return CheckMessageCodePresent;
            }
        }
    }
    return CheckMessageCodePresent;
}

void AxesGroupMessageLogFB::DeleteMessages() {
    // reset messages
    SysDepMemSet(adr(&Messages), 0, UDINT(sizeof(ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX, AlarmMessage>)));
    // reset message counter
    MessagesEntries = 0;
}

void AxesGroupMessageLogFB::DeleteSystemLogs() {
    // reset SystemLogs
    SysDepMemSet(adr(&SystemLogs), 0, UDINT(sizeof(ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX, STRING<255>>)));
    // reset SystemLogs counter
    SystemLogEntries = 0;
}

}  // namespace srci
