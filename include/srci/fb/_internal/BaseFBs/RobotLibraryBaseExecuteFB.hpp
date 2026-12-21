// SRCI Robot Library - C++ client: RobotLibraryBaseExecuteFB (ST source: POUs/_internal/BaseFBs/RobotLibraryBaseExecuteFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

class RobotLibraryBaseExecuteFB : public RobotLibraryBaseFB {
public:
    RobotLibraryBaseExecuteFB() {}
    RobotLibraryBaseExecuteFB(const RobotLibraryBaseExecuteFB&) = delete;
    RobotLibraryBaseExecuteFB& operator=(const RobotLibraryBaseExecuteFB&) = delete;

    // VAR_INPUT
    // Start of the command at the rising edge
    BOOL Execute = false;
    // VAR_OUTPUT
    // The command has been completed successfully
    BOOL Done = false;
    // FB is being processed
    BOOL Busy = false;
    // VAR
    // Rising edge for execute
    R_TRIG _execute_R;
    // Falling edge for execute
    F_TRIG _execute_F;
    BOOL _executeIn = false;
    BOOL _executeHold = false;
    // rising edge of the Execute input (also while Busy)
    R_TRIG _executeRestart_R;
    // the block has the input ProcessingMode (execution context is checked)
    BOOL _ctxUsed = false;
    // input ProcessingMode in this cycle
    ProcessingMode _ctxActualProcessingMode = ProcessingMode::BUFFERED;
    // input SequenceFlag in this cycle
    SequenceFlag _ctxActualSequenceFlag = SequenceFlag::NO_SEQUENCE;
    // ProcessingMode of the running command
    ProcessingMode _ctxProcessingMode = ProcessingMode::BUFFERED;
    // SequenceFlag of the running command
    SequenceFlag _ctxSequenceFlag = SequenceFlag::NO_SEQUENCE;
    // execution context of the running command stored
    BOOL _ctxStored = false;
    // ProcessingMode / SequenceFlag differ from the running command
    BOOL _ctxChanged = false;
    // the running command is continuous
    BOOL _ctxContinuous = false;
    // the running command is trigger related
    BOOL _ctxTrigger = false;
    // a parameter of ParCmd changed since the start or the last rising edge of Execute
    BOOL _ctxParChanged = false;
    // InfoID 16#6650 shown for the running command
    BOOL _ctxInfoShown = false;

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
