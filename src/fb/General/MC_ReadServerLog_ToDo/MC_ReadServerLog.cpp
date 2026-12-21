// SRCI Robot Library - C++ client: MC_ReadServerLog (ST source: POUs/General/MC_ReadServerLog_ToDo/MC_ReadServerLog.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/General/MC_ReadServerLog_ToDo/MC_ReadServerLog.hpp"

namespace srci {

void MC_ReadServerLog::operator()() {
}

BOOL MC_ReadServerLog::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ReadServerLogFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

}  // namespace srci
