// SRCI Robot Library - C++ client: MC_MoveSuperImposedFB (ST source: POUs/SuperImposing/MC_MoveSuperImposed/MC_MoveSuperImposedFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Activate superimposed motion of TCP to defined motion
class MC_MoveSuperImposedFB : public RobotLibraryBaseExecuteFB {
public:
    MC_MoveSuperImposedFB() { MC_MoveSuperImposedFB::FB_init(false, false); }
    MC_MoveSuperImposedFB(const MC_MoveSuperImposedFB&) = delete;
    MC_MoveSuperImposedFB& operator=(const MC_MoveSuperImposedFB&) = delete;

    // VAR_INPUT
    // Processing Mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // command parameter
    MoveSuperImposedParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command takes control of the motion of the according axis group
    BOOL Active = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command outputs
    MoveSuperImposedOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    MoveSuperImposedParCmd _parCmd;
    // command data to send
    MoveSuperImposedSendData _command;
    // response data received
    MoveSuperImposedRecvData _response;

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
