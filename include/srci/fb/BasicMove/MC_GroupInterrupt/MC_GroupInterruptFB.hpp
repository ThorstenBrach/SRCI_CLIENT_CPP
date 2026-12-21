// SRCI Robot Library - C++ client: MC_GroupInterruptFB (ST source: POUs/BasicMove/MC_GroupInterrupt/MC_GroupInterruptFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Interrupt active movement, possible to continue movement
class MC_GroupInterruptFB : public RobotLibraryBaseExecuteFB {
public:
    MC_GroupInterruptFB() { MC_GroupInterruptFB::FB_init(false, false); }
    MC_GroupInterruptFB(const MC_GroupInterruptFB&) = delete;
    MC_GroupInterruptFB& operator=(const MC_GroupInterruptFB&) = delete;

    // VAR_INPUT
    // Command parameter
    GroupInterruptParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command takes control of the motion of the according axis group.
    BOOL Active = false;
    // Command output
    GroupInterruptOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    GroupInterruptParCmd _parCmd;
    // command data to send
    GroupInterruptSendData _command;
    // response data received
    GroupInterruptRecvData _response;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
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
