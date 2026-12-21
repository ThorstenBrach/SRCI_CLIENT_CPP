// SRCI Robot Library - C++ client: RobotLibraryBaseEnableFB (ST source: POUs/_internal/BaseFBs/RobotLibraryBaseEnableFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

class RobotLibraryBaseEnableFB : public RobotLibraryBaseFB {
public:
    RobotLibraryBaseEnableFB() {}
    RobotLibraryBaseEnableFB(const RobotLibraryBaseEnableFB&) = delete;
    RobotLibraryBaseEnableFB& operator=(const RobotLibraryBaseEnableFB&) = delete;

    // VAR_INPUT
    // Set TRUE to activate / Set False to deactivate
    BOOL Enable = false;
    // VAR_OUTPUT
    // FB is being processed
    BOOL Busy = false;
    // TRUE while function is active
    BOOL Enabled = false;
    // VAR
    // Rising edge for enable
    R_TRIG _enable_R;
    // Falling edge for enable
    F_TRIG _enable_F;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    void OnCall(::srci::AxesGroup& AxesGroup) override;
    virtual DINT OnExecCancel(::srci::AxesGroup& AxesGroup);
    virtual DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup);
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    virtual DINT OnExecStart(::srci::AxesGroup& AxesGroup);
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT Reset() override;
};

}  // namespace srci
