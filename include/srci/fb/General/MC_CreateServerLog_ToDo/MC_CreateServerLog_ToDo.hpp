// SRCI Robot Library - C++ client: MC_CreateServerLog_ToDo (ST source: POUs/General/MC_CreateServerLog_ToDo/MC_CreateServerLog_ToDo.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

class MC_CreateServerLog_ToDo : public RobotLibraryBaseFB {
public:
    MC_CreateServerLog_ToDo() { MC_CreateServerLog_ToDo::FB_init(false, false); }
    MC_CreateServerLog_ToDo(const MC_CreateServerLog_ToDo&) = delete;
    MC_CreateServerLog_ToDo& operator=(const MC_CreateServerLog_ToDo&) = delete;


    /// Body of the function block, call it once per cycle
    void operator()() override;
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
};

}  // namespace srci
