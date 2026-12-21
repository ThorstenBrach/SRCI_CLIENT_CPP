// SRCI Robot Library - C++ client: MC_SetTriggerRegisterFB (ST source: POUs/Trigger/MC_SetTriggerRegister/MC_SetTriggerRegisterFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Trigger "Actions" based on I/O related events (e.g. change of DI’s state)
class MC_SetTriggerRegisterFB : public RobotLibraryBaseExecuteFB {
public:
    MC_SetTriggerRegisterFB() { MC_SetTriggerRegisterFB::FB_init(false, false); }
    MC_SetTriggerRegisterFB(const MC_SetTriggerRegisterFB&) = delete;
    MC_SetTriggerRegisterFB& operator=(const MC_SetTriggerRegisterFB&) = delete;

    // VAR_INPUT
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // command parameter
    SetTriggerRegisterParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // TRUE, when the monitoring of the input parameter values is active.
    BOOL MonitoringActive = false;
    // command results
    SetTriggerRegisterOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    SetTriggerRegisterParCmd _parCmd;
    // command data to send
    SetTriggerRegisterSendData _command;
    // response data received
    SetTriggerRegisterRecvData _response;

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
