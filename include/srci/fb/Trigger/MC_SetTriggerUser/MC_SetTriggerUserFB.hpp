// SRCI Robot Library - C++ client: MC_SetTriggerUserFB (ST source: POUs/Trigger/MC_SetTriggerUser/MC_SetTriggerUserFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Trigger "Actions" based on physical events (e.g. force limit reached)
class MC_SetTriggerUserFB : public RobotLibraryBaseExecuteFB {
public:
    MC_SetTriggerUserFB() { MC_SetTriggerUserFB::FB_init(false, false); }
    MC_SetTriggerUserFB(const MC_SetTriggerUserFB&) = delete;
    MC_SetTriggerUserFB& operator=(const MC_SetTriggerUserFB&) = delete;

    // VAR_INPUT
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    SetTriggerUserParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command was aborted by another command
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued.
    BOOL CommandInterrupted = false;
    // command results
    SetTriggerUserOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    SetTriggerUserParCmd _parCmd;
    // command data to send
    SetTriggerUserSendData _command;
    // response data received
    SetTriggerUserRecvData _response;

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
