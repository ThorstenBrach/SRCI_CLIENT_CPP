// SRCI Robot Library - C++ client: MC_MoveSuperImposedDynamicFB (ST source: POUs/SuperImposing/MC_MoveSuperImposedDynamic/MC_MoveSuperImposedDynamicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

// Activate superimposed motion of TCP to defined motion
class MC_MoveSuperImposedDynamicFB : public RobotLibraryBaseFB {
public:
    MC_MoveSuperImposedDynamicFB() { MC_MoveSuperImposedDynamicFB::FB_init(false, false); }
    MC_MoveSuperImposedDynamicFB(const MC_MoveSuperImposedDynamicFB&) = delete;
    MC_MoveSuperImposedDynamicFB& operator=(const MC_MoveSuperImposedDynamicFB&) = delete;

    // VAR_INPUT
    // Start of the command at the rising edge
    BOOL Enable = false;
    // command parameter
    MoveSuperImposedDynamicParCmd ParCmd;
    // VAR_OUTPUT
    // FB is being processed
    BOOL Busy = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // TRUE, when function is enabled and continuously reads the input parameters.
    BOOL Enabled = false;
    // The command takes control of the motion of the according axis group
    BOOL Active = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command outputs
    MoveSuperImposedDynamicOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    MoveSuperImposedDynamicParCmd _parCmd;
    // command data to send
    MoveSuperImposedDynamicSendData _command;
    // response data received
    MoveSuperImposedDynamicRecvData _response;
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
