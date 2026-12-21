// SRCI Robot Library - C++ client: MC_ReadRobotDefaultDynamicsFB (ST source: POUs/Read/MC_ReadRobotDefaultDynamics/MC_ReadRobotDefaultDynamicsFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read default values of dynamic parameters used by move commands
class MC_ReadRobotDefaultDynamicsFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadRobotDefaultDynamicsFB() { MC_ReadRobotDefaultDynamicsFB::FB_init(false, false); }
    MC_ReadRobotDefaultDynamicsFB(const MC_ReadRobotDefaultDynamicsFB&) = delete;
    MC_ReadRobotDefaultDynamicsFB& operator=(const MC_ReadRobotDefaultDynamicsFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadRobotDefaultDynamicsParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadRobotDefaultDynamicsOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadRobotDefaultDynamicsParCmd _parCmd;
    // command data to send
    ReadRobotDefaultDynamicsSendData _command;
    // response data received
    ReadRobotDefaultDynamicsRecvData _response;
    // VAR_INPUT
    BOOL UpdateSystemData = true;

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
