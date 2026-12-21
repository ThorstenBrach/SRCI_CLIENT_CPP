// SRCI Robot Library - C++ client: MC_GroupContinueFB (ST source: POUs/BasicMove/MC_GroupContinue/MC_GroupContinueFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Continue interrupted path
class MC_GroupContinueFB : public RobotLibraryBaseExecuteFB {
public:
    MC_GroupContinueFB() { MC_GroupContinueFB::FB_init(false, false); }
    MC_GroupContinueFB(const MC_GroupContinueFB&) = delete;
    MC_GroupContinueFB& operator=(const MC_GroupContinueFB&) = delete;

    // VAR_INPUT
    // Command parameter
    GroupContinueParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    GroupContinueOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    GroupContinueParCmd _parCmd;
    // command data to send
    GroupContinueSendData _command;
    // response data received
    GroupContinueRecvData _response;
    // internal flag for synchronisation valid
    BOOL _synchronizationValid = false;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    virtual BOOL CheckSynchronizationValid(::srci::AxesGroup& AxesGroup);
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
