// SRCI Robot Library - C++ client: AxesGroupMessageLogFB (ST source: POUs/_internal/LogFBs/AxesGroupMessageLogFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/interfaces/IMessageLogger.hpp"

namespace srci {

class AxesGroupMessageLogFB : public FunctionBlock, public IMessageLogger {
public:
    AxesGroupMessageLogFB() {}
    AxesGroupMessageLogFB(const AxesGroupMessageLogFB&) = delete;
    AxesGroupMessageLogFB& operator=(const AxesGroupMessageLogFB&) = delete;

    // VAR_INPUT
    // Logging level
    Severity LogLevel = Severity::DEACTIVATE;
    // Interface to an external logger
    IMessageLogger* ExternalLogger = nullptr;
    // VAR_OUTPUT
    // Amount of system log entries
    UINT SystemLogEntries = 0;
    // Amount of message log entries
    UINT MessagesEntries = 0;
    // System log
    ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX, STRING<255>> SystemLogs;
    // Message Log
    ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX, AlarmMessage> Messages;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    void AddMessageLog(const AlarmMessage& MessageLog) override;
    virtual void AddMessageLogByParameter(const SystemTime& Timestamp, MessageType MessageType, Severity Severity, DWORD MessageCode, const STRING<255>& MessageText);
    void AddSystemLog(const STRING<255>& SystemLog) override;
    virtual BOOL CheckMessageCodePresent(DWORD MessageCode);
    virtual void DeleteMessages();
    virtual void DeleteSystemLogs();
};

}  // namespace srci
