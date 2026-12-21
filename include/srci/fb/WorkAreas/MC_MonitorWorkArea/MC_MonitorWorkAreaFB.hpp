// SRCI Robot Library - C++ client: MC_MonitorWorkAreaFB (ST source: POUs/WorkAreas/MC_MonitorWorkArea/MC_MonitorWorkAreaFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

// Monitor enabled work areas
class MC_MonitorWorkAreaFB : public RobotLibraryBaseFB {
public:
    MC_MonitorWorkAreaFB() { MC_MonitorWorkAreaFB::FB_init(false, false); }
    MC_MonitorWorkAreaFB(const MC_MonitorWorkAreaFB&) = delete;
    MC_MonitorWorkAreaFB& operator=(const MC_MonitorWorkAreaFB&) = delete;

    // VAR_INPUT
    // Set TRUE to activate monitoring of work areas
    BOOL Enable = false;
    // Command parameter
    MonitorWorkAreaParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values ActivationState MonitoringState
    BOOL Valid = false;
    // FB is being processed
    BOOL Busy = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command results
    MonitorWorkAreaOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    MonitorWorkAreaParCmd _parCmd;
    // command data to send
    MonitorWorkAreaSendData _command;
    // response data received
    MonitorWorkAreaRecvData _response;
    // Rising edge for enable
    R_TRIG _enable_R;
    // Falling edge for enable
    F_TRIG _enable_F;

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
