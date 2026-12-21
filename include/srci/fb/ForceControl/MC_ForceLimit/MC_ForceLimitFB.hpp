// SRCI Robot Library - C++ client: MC_ForceLimitFB (ST source: POUs/ForceControl/MC_ForceLimit/MC_ForceLimitFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Commands specified reaction from RA when defined force/torque detected
class MC_ForceLimitFB : public RobotLibraryBaseEnableFB {
public:
    MC_ForceLimitFB() { MC_ForceLimitFB::FB_init(false, false); }
    MC_ForceLimitFB(const MC_ForceLimitFB&) = delete;
    MC_ForceLimitFB& operator=(const MC_ForceLimitFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ForceLimitParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // Command output
    ForceLimitOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ForceLimitParCmd _parCmd;
    // command data to send
    ForceLimitSendData _command;
    // response data received
    ForceLimitRecvData _response;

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
