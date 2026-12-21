// SRCI Robot Library - C++ client: MC_SetTriggerErrorFB (ST source: POUs/Trigger/MC_SetTriggerError/MC_SetTriggerErrorFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Trigger "Actions" based on incoming error event
class MC_SetTriggerErrorFB : public RobotLibraryBaseExecuteFB {
public:
    MC_SetTriggerErrorFB() { MC_SetTriggerErrorFB::FB_init(false, false); }
    MC_SetTriggerErrorFB(const MC_SetTriggerErrorFB&) = delete;
    MC_SetTriggerErrorFB& operator=(const MC_SetTriggerErrorFB&) = delete;

    // VAR_INPUT
    // command parameter
    SetTriggerErrorParCmd ParCmd;
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // TRUE, when the monitoring of the input parameter values is active.
    BOOL MonitoringActive = false;
    // command results
    SetTriggerErrorOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    SetTriggerErrorParCmd _parCmd;
    // command data to send
    SetTriggerErrorSendData _command;
    // response data received
    SetTriggerErrorRecvData _response;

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
