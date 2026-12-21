// SRCI Robot Library - C++ client: MC_ReadActualPositionCyclicFB (ST source: POUs/Read/MC_ReadActualPositionCyclic/MC_ReadActualPositionCyclicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Read the actual position cyclically
class MC_ReadActualPositionCyclicFB : public RobotLibraryBaseEnableFB {
public:
    MC_ReadActualPositionCyclicFB() { MC_ReadActualPositionCyclicFB::FB_init(false, false); }
    MC_ReadActualPositionCyclicFB(const MC_ReadActualPositionCyclicFB&) = delete;
    MC_ReadActualPositionCyclicFB& operator=(const MC_ReadActualPositionCyclicFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadActualPositionCyclicParCmd ParCmd;
    // VAR_OUTPUT
    // command outputs
    ReadActualPositionCyclicOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadActualPositionCyclicParCmd _parCmd;
    // copy of the input ParCmd (_parCmd can have the base position added)
    ReadActualPositionCyclicParCmd _parCmdInput;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandParameterLog(::srci::AxesGroup& AxesGroup);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    void OnCall(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    DINT Reset() override;
};

}  // namespace srci
