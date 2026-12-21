// SRCI Robot Library - C++ client: MC_ActivateNextCommandFB (ST source: POUs/Additional/MC_ActivateNextCommand/MC_ActivateNextCommandFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Cancel currently active move command and continue with the next buffered command
class MC_ActivateNextCommandFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ActivateNextCommandFB() { MC_ActivateNextCommandFB::FB_init(false, false); }
    MC_ActivateNextCommandFB(const MC_ActivateNextCommandFB&) = delete;
    MC_ActivateNextCommandFB& operator=(const MC_ActivateNextCommandFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ActivateNextCommandParCmd ParCmd;
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    ActivateNextCommandOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ActivateNextCommandParCmd _parCmd;
    // command data to send
    ActivateNextCommandSendData _command;
    // response data received
    ActivateNextCommandRecvData _response;
    // Trigger related EmitterID
    ARRAY<0, 3, SINT> _emitterID;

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
