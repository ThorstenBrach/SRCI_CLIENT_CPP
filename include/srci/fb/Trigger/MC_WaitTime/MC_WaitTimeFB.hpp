// SRCI Robot Library - C++ client: MC_WaitTimeFB (ST source: POUs/Trigger/MC_WaitTime/MC_WaitTimeFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Set wait command between motion commands
class MC_WaitTimeFB : public RobotLibraryBaseExecuteFB {
public:
    MC_WaitTimeFB() { MC_WaitTimeFB::FB_init(false, false); }
    MC_WaitTimeFB(const MC_WaitTimeFB&) = delete;
    MC_WaitTimeFB& operator=(const MC_WaitTimeFB&) = delete;

    // VAR_INPUT
    // Parameter which determines the behavior towards the previously sent and still active or buffered commands
    ::srci::AbortingMode AbortingMode = ::srci::AbortingMode::BUFFER;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    WaitTimeParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command is currently processed by the active sequence, takes control of the motion of the
    // according axis group and is waiting for the time specified via "Time" to elapse.
    BOOL Active = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued.
    BOOL CommandInterrupted = false;
    // command results
    WaitTimeOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    WaitTimeParCmd _parCmd;
    // command data to send
    WaitTimeSendData _command;
    // response data received
    WaitTimeRecvData _response;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    RobotLibraryCommandDataFB CreateCommandPayload(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    void OnApplyOutCmd(CmdMessageState State) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
