// SRCI Robot Library - C++ client: MC_ChangeSpeedOverrideFB (ST source: POUs/BasicMove/MC_ChangeSpeedOverride/MC_ChangeSpeedOverrideFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Change actual speed override
class MC_ChangeSpeedOverrideFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ChangeSpeedOverrideFB() { MC_ChangeSpeedOverrideFB::FB_init(false, false); }
    MC_ChangeSpeedOverrideFB(const MC_ChangeSpeedOverrideFB&) = delete;
    MC_ChangeSpeedOverrideFB& operator=(const MC_ChangeSpeedOverrideFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ChangeSpeedOverrideParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    ChangeSpeedOverrideOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ChangeSpeedOverrideParCmd _parCmd;
    // command data to send
    ChangeSpeedOverrideSendData _command;
    // response data received
    ChangeSpeedOverrideRecvData _response;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    RobotLibraryCommandDataFB CreateCommandPayload(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
