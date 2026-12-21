// SRCI Robot Library - C++ client: MC_WriteRobotReferenceDynamicsFB (ST source: POUs/Write/MC_WriteRobotReferenceDynamics/MC_WriteRobotReferenceDynamicsFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Write reference values of robot dynamics for path movement
class MC_WriteRobotReferenceDynamicsFB : public RobotLibraryBaseExecuteFB {
public:
    MC_WriteRobotReferenceDynamicsFB() { MC_WriteRobotReferenceDynamicsFB::FB_init(false, false); }
    MC_WriteRobotReferenceDynamicsFB(const MC_WriteRobotReferenceDynamicsFB&) = delete;
    MC_WriteRobotReferenceDynamicsFB& operator=(const MC_WriteRobotReferenceDynamicsFB&) = delete;

    // VAR_INPUT
    // internal copy of command parameter
    WriteRobotReferenceDynamicsParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command was aborted by another command
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued.
    BOOL CommandInterrupted = false;
    // command outputs
    WriteRobotReferenceDynamicsOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    WriteRobotReferenceDynamicsParCmd _parCmd;
    // command data to send
    WriteRobotReferenceDynamicsSendData _command;
    // response data received
    WriteRobotReferenceDynamicsRecvData _response;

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
