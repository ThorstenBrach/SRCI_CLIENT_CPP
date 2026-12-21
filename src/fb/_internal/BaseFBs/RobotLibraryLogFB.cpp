// SRCI Robot Library - C++ client: RobotLibraryLogFB (ST source: POUs/_internal/BaseFBs/RobotLibraryLogFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryLogFB.hpp"
#include "srci/functions/Convert/TO_STRING/ALARM_MESSAGE_TO_STRING.hpp"
#include "srci/functions/String/StrPadRight.hpp"
#include "srci/functions/String/StrReplace.hpp"
#include "srci/interfaces/IMessageLogger.hpp"

namespace srci {

void RobotLibraryLogFB::operator()() {
}

STRING<255> RobotLibraryLogFB::CreateLogMessage(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText) {
    STRING<255> CreateLogMessage = STRING<255>();
    // internal log message
    AlarmMessage _message = AlarmMessage();
    // internal string
    STRING<255> _tmpString = STRING<255>();
    if (LogLevel <= Severity) {
        _message.Timestamp = Timestamp;
        _message.MessageType = MessageType;
        _message.Severity = Severity;
        _message.MessageCode = MessageCode;
        _message.MessageText = StrPadRight(MyType(), " ", RobotLibraryDefines::MaxTypeNameLength);
        _message.MessageText = CONCAT(_message.MessageText, ": ");
        _message.MessageText = CONCAT(_message.MessageText, MessageText);

        // return log message
        CreateLogMessage = ALARM_MESSAGE_TO_STRING(_message);

        // Check internal logger valid ?
        if (InternalLogger != nullptr) {
            InternalLogger->AddSystemLog(ALARM_MESSAGE_TO_STRING(_message));
        }

        // Check external logger valid ?
        if (ExternalLogger != nullptr) {
            ExternalLogger->AddSystemLog(ALARM_MESSAGE_TO_STRING(_message));
        }
    }
    return CreateLogMessage;
}

STRING<255> RobotLibraryLogFB::CreateLogMessagePara1(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1) {
    STRING<255> CreateLogMessagePara1 = STRING<255>();
    STRING<255> MessageText_copy = MessageText;
    // internal log message
    AlarmMessage _logMessage = AlarmMessage();
    if (LogLevel <= Severity) {
        MessageText_copy = StrReplace(MessageText_copy, "{1}", Para1);

        CreateLogMessagePara1 = this->CreateLogMessage(Timestamp, MessageType, Severity, MessageCode, MessageText_copy);
    }
    return CreateLogMessagePara1;
}

STRING<255> RobotLibraryLogFB::CreateLogMessagePara2(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2) {
    STRING<255> CreateLogMessagePara2 = STRING<255>();
    STRING<255> MessageText_copy = MessageText;
    // internal log message
    AlarmMessage _logMessage = AlarmMessage();
    if (LogLevel <= Severity) {
        MessageText_copy = StrReplace(MessageText_copy, "{2}", Para2);

        CreateLogMessagePara2 = this->CreateLogMessagePara1(Timestamp, MessageType, Severity, MessageCode, MessageText_copy, Para1);
    }
    return CreateLogMessagePara2;
}

STRING<255> RobotLibraryLogFB::CreateLogMessagePara3(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3) {
    STRING<255> CreateLogMessagePara3 = STRING<255>();
    STRING<255> MessageText_copy = MessageText;
    // internal log message
    AlarmMessage _logMessage = AlarmMessage();
    if (LogLevel <= Severity) {
        MessageText_copy = StrReplace(MessageText_copy, "{3}", Para3);

        CreateLogMessagePara3 = this->CreateLogMessagePara2(Timestamp, MessageType, Severity, MessageCode, MessageText_copy, Para1, Para2);
    }
    return CreateLogMessagePara3;
}

STRING<255> RobotLibraryLogFB::CreateLogMessagePara4(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3, const STRING<255>& Para4) {
    STRING<255> CreateLogMessagePara4 = STRING<255>();
    STRING<255> MessageText_copy = MessageText;
    // internal log message
    AlarmMessage _logMessage = AlarmMessage();
    if (LogLevel <= Severity) {
        MessageText_copy = StrReplace(MessageText_copy, "{4}", Para4);

        CreateLogMessagePara4 = this->CreateLogMessagePara3(Timestamp, MessageType, Severity, MessageCode, MessageText_copy, Para1, Para2, Para3);
    }
    return CreateLogMessagePara4;
}

STRING<255> RobotLibraryLogFB::CreateLogMessagePara5(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3, const STRING<255>& Para4, const STRING<255>& Para5) {
    STRING<255> CreateLogMessagePara5 = STRING<255>();
    STRING<255> MessageText_copy = MessageText;
    // internal log message
    AlarmMessage _logMessage = AlarmMessage();
    if (LogLevel <= Severity) {
        MessageText_copy = StrReplace(MessageText_copy, "{5}", Para5);

        CreateLogMessagePara5 = this->CreateLogMessagePara4(Timestamp, MessageType, Severity, MessageCode, MessageText_copy, Para1, Para2, Para3, Para4);
    }
    return CreateLogMessagePara5;
}

STRING<255> RobotLibraryLogFB::CreateLogMessagePara6(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3, const STRING<255>& Para4, const STRING<255>& Para5, const STRING<255>& Para6) {
    STRING<255> CreateLogMessagePara6 = STRING<255>();
    STRING<255> MessageText_copy = MessageText;
    // internal log message
    AlarmMessage _logMessage = AlarmMessage();
    if (LogLevel <= Severity) {
        MessageText_copy = StrReplace(MessageText_copy, "{6}", Para6);

        CreateLogMessagePara6 = this->CreateLogMessagePara5(Timestamp, MessageType, Severity, MessageCode, MessageText_copy, Para1, Para2, Para3, Para4, Para5);
    }
    return CreateLogMessagePara6;
}

STRING<80> RobotLibraryLogFB::MyType() {
    STRING<80> MyType = STRING<80>();
    MyType = _myType;
    return MyType;
}

void RobotLibraryLogFB::set_MyType(const STRING<80>& MyType) {
    _myType = MyType;

    // set the max type name length
    RobotLibraryDefines::MaxTypeNameLength = static_cast<INT>(MAX<LINT>(LEN(_myType), RobotLibraryDefines::MaxTypeNameLength));
}

}  // namespace srci
