// SRCI Robot Library - C++ client: MC_WriteRobotDefaultDynamicsFB (ST source: POUs/Write/MC_WriteRobotDefaultDynamics/MC_WriteRobotDefaultDynamicsFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Write default values of dynamic parameters used by move commands
class MC_WriteRobotDefaultDynamicsFB : public RobotLibraryBaseExecuteFB {
public:
    MC_WriteRobotDefaultDynamicsFB() { MC_WriteRobotDefaultDynamicsFB::FB_init(false, false); }
    MC_WriteRobotDefaultDynamicsFB(const MC_WriteRobotDefaultDynamicsFB&) = delete;
    MC_WriteRobotDefaultDynamicsFB& operator=(const MC_WriteRobotDefaultDynamicsFB&) = delete;

    // VAR_INPUT
    // command parameter
    WriteRobotDefaultDynamicsParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command was aborted by another command
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued.
    BOOL CommandInterrupted = false;
    // command outputs
    WriteRobotDefaultDynamicsOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    WriteRobotDefaultDynamicsParCmd _parCmd;
    // command data to send
    WriteRobotDefaultDynamicsSendData _command;
    // response data received
    WriteRobotDefaultDynamicsRecvData _response;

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
