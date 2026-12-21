// SRCI Robot Library - C++ client: MC_RestartControllerFB (ST source: POUs/General/MC_RestartController/MC_RestartControllerFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Restart/reboot of the RC.
class MC_RestartControllerFB : public RobotLibraryBaseExecuteFB {
public:
    MC_RestartControllerFB() { MC_RestartControllerFB::FB_init(false, false); }
    MC_RestartControllerFB(const MC_RestartControllerFB&) = delete;
    MC_RestartControllerFB& operator=(const MC_RestartControllerFB&) = delete;

    // VAR_INPUT
    // Command parameter
    RestartControllerParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command outputs
    RestartControllerOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    RestartControllerParCmd _parCmd;
    // command data to send
    RestartControllerSendData _command;
    // response data received
    RestartControllerRecvData _response;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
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
