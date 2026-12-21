// SRCI Robot Library - C++ client: IMessageLogger (ST source: Interfaces/IMessageLogger.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

class IMessageLogger {
public:
    virtual ~IMessageLogger() = default;
    virtual void AddMessageLog(const AlarmMessage& MessageLog) = 0;
    virtual void AddSystemLog(const STRING<255>& SystemLog) = 0;
};

}  // namespace srci
