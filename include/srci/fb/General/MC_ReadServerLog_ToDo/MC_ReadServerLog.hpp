// SRCI Robot Library - C++ client: MC_ReadServerLog (ST source: POUs/General/MC_ReadServerLog_ToDo/MC_ReadServerLog.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

class MC_ReadServerLog : public RobotLibraryBaseFB {
public:
    MC_ReadServerLog() { MC_ReadServerLog::FB_init(false, false); }
    MC_ReadServerLog(const MC_ReadServerLog&) = delete;
    MC_ReadServerLog& operator=(const MC_ReadServerLog&) = delete;


    /// Body of the function block, call it once per cycle
    void operator()() override;
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
};

}  // namespace srci
