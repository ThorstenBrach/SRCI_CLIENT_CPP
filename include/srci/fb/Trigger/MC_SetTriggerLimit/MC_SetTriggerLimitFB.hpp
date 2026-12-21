// SRCI Robot Library - C++ client: MC_SetTriggerLimitFB (ST source: POUs/Trigger/MC_SetTriggerLimit/MC_SetTriggerLimitFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Trigger "Actions" based on physical events (e.g. force limit reached)
class MC_SetTriggerLimitFB : public RobotLibraryBaseExecuteFB {
public:
    MC_SetTriggerLimitFB() { MC_SetTriggerLimitFB::FB_init(false, false); }
    MC_SetTriggerLimitFB(const MC_SetTriggerLimitFB&) = delete;
    MC_SetTriggerLimitFB& operator=(const MC_SetTriggerLimitFB&) = delete;

    // VAR_INPUT
    // command parameter
    SetTriggerLimitParCmd ParCmd;
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values:
    // • Data
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // TRUE, when the monitoring of the input parameter values is active.
    BOOL MonitoringActive = false;
    // command results
    SetTriggerLimitOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    SetTriggerLimitParCmd _parCmd;
    // command data to send
    SetTriggerLimitSendData _command;
    // response data received
    SetTriggerLimitRecvData _response;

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
