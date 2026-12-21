// SRCI Robot Library - C++ client: MC_MoveAxesAbsoluteFB (ST source: POUs/BasicMove/MC_MoveAxesAbsolute/MC_MoveAxesAbsoluteFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Move all joints to an absolute joint position (Absolute Joint PTP)
class MC_MoveAxesAbsoluteFB : public RobotLibraryBaseExecuteFB {
public:
    MC_MoveAxesAbsoluteFB() { MC_MoveAxesAbsoluteFB::FB_init(false, false); }
    MC_MoveAxesAbsoluteFB(const MC_MoveAxesAbsoluteFB&) = delete;
    MC_MoveAxesAbsoluteFB& operator=(const MC_MoveAxesAbsoluteFB&) = delete;

    // VAR_INPUT
    // Parameter which determines the behavior towards the previously sent and still active or buffered commands
    ::srci::AbortingMode AbortingMode = ::srci::AbortingMode::BUFFER;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    MoveAxesAbsoluteParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command takes control of the motion of the according axis group
    BOOL Active = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued
    BOOL CommandInterrupted = false;
    // command results
    MoveAxesAbsoluteOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    MoveAxesAbsoluteParCmd _parCmd;
    // command data to send
    MoveAxesAbsoluteSendData _command;
    // response data received
    MoveAxesAbsoluteRecvData _response;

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
