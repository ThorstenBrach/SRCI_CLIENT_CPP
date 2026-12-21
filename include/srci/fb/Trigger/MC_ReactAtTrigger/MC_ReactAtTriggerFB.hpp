// SRCI Robot Library - C++ client: MC_ReactAtTriggerFB (ST source: POUs/Trigger/MC_ReactAtTrigger/MC_ReactAtTriggerFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// "Action" that initiates specified events when triggered
class MC_ReactAtTriggerFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReactAtTriggerFB() { MC_ReactAtTriggerFB::FB_init(false, false); }
    MC_ReactAtTriggerFB(const MC_ReactAtTriggerFB&) = delete;
    MC_ReactAtTriggerFB& operator=(const MC_ReactAtTriggerFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReactAtTriggerParCmd ParCmd;
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    ReactAtTriggerOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReactAtTriggerParCmd _parCmd;
    // command data to send
    ReactAtTriggerSendData _command;
    // response data received
    ReactAtTriggerRecvData _response;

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
