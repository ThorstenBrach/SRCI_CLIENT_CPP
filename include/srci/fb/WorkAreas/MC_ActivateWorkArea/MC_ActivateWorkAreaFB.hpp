// SRCI Robot Library - C++ client: MC_ActivateWorkAreaFB (ST source: POUs/WorkAreas/MC_ActivateWorkArea/MC_ActivateWorkAreaFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Enable/Disable work areas of RC and check if TCP is inside/outside of active work area
class MC_ActivateWorkAreaFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ActivateWorkAreaFB() { MC_ActivateWorkAreaFB::FB_init(false, false); }
    MC_ActivateWorkAreaFB(const MC_ActivateWorkAreaFB&) = delete;
    MC_ActivateWorkAreaFB& operator=(const MC_ActivateWorkAreaFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ActivateWorkAreaParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command parameter
    ActivateWorkAreaOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ActivateWorkAreaParCmd _parCmd;
    // command data to send
    ActivateWorkAreaSendData _command;
    // response data received
    ActivateWorkAreaRecvData _response;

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
