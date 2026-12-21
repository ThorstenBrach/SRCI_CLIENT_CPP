// SRCI Robot Library - C++ client: MC_SetTriggerMotionFB (ST source: POUs/Trigger/MC_SetTriggerMotion/MC_SetTriggerMotionFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Trigger an action based on a motion related parameter (e.g. progress of trajectory)
class MC_SetTriggerMotionFB : public RobotLibraryBaseExecuteFB {
public:
    MC_SetTriggerMotionFB() { MC_SetTriggerMotionFB::FB_init(false, false); }
    MC_SetTriggerMotionFB(const MC_SetTriggerMotionFB&) = delete;
    MC_SetTriggerMotionFB& operator=(const MC_SetTriggerMotionFB&) = delete;

    // VAR_INPUT
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // command parameter
    SetTriggerMotionParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // TRUE, when the monitoring of the input parameter values is active.
    BOOL MonitoringActive = false;
    // command results
    SetTriggerMotionOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    SetTriggerMotionParCmd _parCmd;
    // command data to send
    SetTriggerMotionSendData _command;
    // response data received
    SetTriggerMotionRecvData _response;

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
