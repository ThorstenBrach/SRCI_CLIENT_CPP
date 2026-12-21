// SRCI Robot Library - C++ client: RobotLibraryLogFB (ST source: POUs/_internal/BaseFBs/RobotLibraryLogFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

class RobotLibraryLogFB : public FunctionBlock {
public:
    RobotLibraryLogFB() {}
    RobotLibraryLogFB(const RobotLibraryLogFB&) = delete;
    RobotLibraryLogFB& operator=(const RobotLibraryLogFB&) = delete;

    // VAR_INPUT
    // Interface to an internal logger
    IMessageLogger* InternalLogger = nullptr;
    // Interface to an external logger
    IMessageLogger* ExternalLogger = nullptr;
    // Logging level
    Severity LogLevel = Severity::INFO;
    // VAR
    // Type of the function block
    STRING<80> _myType;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual STRING<255> CreateLogMessage(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText);
    virtual STRING<255> CreateLogMessagePara1(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1);
    virtual STRING<255> CreateLogMessagePara2(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2);
    virtual STRING<255> CreateLogMessagePara3(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3);
    virtual STRING<255> CreateLogMessagePara4(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3, const STRING<255>& Para4);
    virtual STRING<255> CreateLogMessagePara5(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3, const STRING<255>& Para4, const STRING<255>& Para5);
    virtual STRING<255> CreateLogMessagePara6(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText, const STRING<255>& Para1, const STRING<255>& Para2, const STRING<255>& Para3, const STRING<255>& Para4, const STRING<255>& Para5, const STRING<255>& Para6);
    virtual STRING<80> MyType();
    virtual void set_MyType(const STRING<80>& MyType);
};

}  // namespace srci
