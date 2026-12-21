// SRCI Robot Library - C++ client: MC_CreateServerLog_ToDo (ST source: POUs/General/MC_CreateServerLog_ToDo/MC_CreateServerLog_ToDo.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/General/MC_CreateServerLog_ToDo/MC_CreateServerLog_ToDo.hpp"

namespace srci {

void MC_CreateServerLog_ToDo::operator()() {
}

BOOL MC_CreateServerLog_ToDo::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_CreateServerLogFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

}  // namespace srci
