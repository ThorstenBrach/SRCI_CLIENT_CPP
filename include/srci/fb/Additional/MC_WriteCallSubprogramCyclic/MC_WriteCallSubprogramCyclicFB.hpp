// SRCI Robot Library - C++ client: MC_WriteCallSubprogramCyclicFB (ST source: POUs/Additional/MC_WriteCallSubprogramCyclic/MC_WriteCallSubprogramCyclicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Writes cyclic data of called subprogram
class MC_WriteCallSubprogramCyclicFB : public RobotLibraryBaseEnableFB {
public:
    MC_WriteCallSubprogramCyclicFB() { MC_WriteCallSubprogramCyclicFB::FB_init(false, false); }
    MC_WriteCallSubprogramCyclicFB(const MC_WriteCallSubprogramCyclicFB&) = delete;
    MC_WriteCallSubprogramCyclicFB& operator=(const MC_WriteCallSubprogramCyclicFB&) = delete;

    // VAR_INPUT
    // command parameter
    WriteCallSubprogramCyclicParCmd ParCmd;
    // VAR_OUTPUT
    // command outputs
    WriteCallSubprogramCyclicOutCmd OutCmd;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
};

}  // namespace srci
