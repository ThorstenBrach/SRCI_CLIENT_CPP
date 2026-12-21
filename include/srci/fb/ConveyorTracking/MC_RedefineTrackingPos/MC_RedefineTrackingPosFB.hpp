// SRCI Robot Library - C++ client: MC_RedefineTrackingPosFB (ST source: POUs/ConveyorTracking/MC_RedefineTrackingPos/MC_RedefineTrackingPosFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Redefine tracking position for conveyor tracking
class MC_RedefineTrackingPosFB : public RobotLibraryBaseExecuteFB {
public:
    MC_RedefineTrackingPosFB() { MC_RedefineTrackingPosFB::FB_init(false, false); }
    MC_RedefineTrackingPosFB(const MC_RedefineTrackingPosFB&) = delete;
    MC_RedefineTrackingPosFB& operator=(const MC_RedefineTrackingPosFB&) = delete;

    // VAR_INPUT
    // Relates to ListenerID >0:
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Command parameter
    RedefineTrackingPosParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // Command output
    RedefineTrackingPosOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    RedefineTrackingPosParCmd _parCmd;
    // command data to send
    RedefineTrackingPosSendData _command;
    // response data received
    RedefineTrackingPosRecvData _response;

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
