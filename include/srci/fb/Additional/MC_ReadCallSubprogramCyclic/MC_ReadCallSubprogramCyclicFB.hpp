// SRCI Robot Library - C++ client: MC_ReadCallSubprogramCyclicFB (ST source: POUs/Additional/MC_ReadCallSubprogramCyclic/MC_ReadCallSubprogramCyclicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Reads cyclic data of called subprogram
class MC_ReadCallSubprogramCyclicFB : public RobotLibraryBaseEnableFB {
public:
    MC_ReadCallSubprogramCyclicFB() { MC_ReadCallSubprogramCyclicFB::FB_init(false, false); }
    MC_ReadCallSubprogramCyclicFB(const MC_ReadCallSubprogramCyclicFB&) = delete;
    MC_ReadCallSubprogramCyclicFB& operator=(const MC_ReadCallSubprogramCyclicFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadCallSubprogramCyclicParCmd ParCmd;
    // VAR_OUTPUT
    // command outputs
    ReadCallSubprogramCyclicOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadCallSubprogramCyclicParCmd _parCmd;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandParameterLog(::srci::AxesGroup& AxesGroup);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    DINT Reset() override;
};

}  // namespace srci
