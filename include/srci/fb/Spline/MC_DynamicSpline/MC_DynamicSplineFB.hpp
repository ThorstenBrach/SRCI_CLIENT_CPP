// SRCI Robot Library - C++ client: MC_DynamicSplineFB (ST source: POUs/Spline/MC_DynamicSpline/MC_DynamicSplineFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Create and move spline on RC simultaneously
class MC_DynamicSplineFB : public RobotLibraryBaseEnableFB {
public:
    MC_DynamicSplineFB() { MC_DynamicSplineFB::FB_init(false, false); }
    MC_DynamicSplineFB(const MC_DynamicSplineFB&) = delete;
    MC_DynamicSplineFB& operator=(const MC_DynamicSplineFB&) = delete;

    // VAR_INPUT
    // Parameter which determines the behavior towards the previously sent and still active or buffered commands
    ::srci::AbortingMode AbortingMode = ::srci::AbortingMode::BUFFER;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    DynamicSplineParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command takes control of the motion of the according axis group
    BOOL Active = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued.
    BOOL CommandInterrupted = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command results
    DynamicSplineOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    DynamicSplineParCmd _parCmd;
    // command data to send
    DynamicSplineSendData _command;
    // response data received
    DynamicSplineRecvData _response;
    DINT _pointIndex = 1;
    DINT _pointCount = 0;
    SplineData _emptyPoint;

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
    DINT OnExecCancel(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
