// SRCI Robot Library - C++ client: MC_ActivateConveyorTrackingFB (ST source: POUs/ConveyorTracking/MC_ActivateConveyorTracking/MC_ActivateConveyorTrackingFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Activate conveyor tracking mode
class MC_ActivateConveyorTrackingFB : public RobotLibraryBaseEnableFB {
public:
    MC_ActivateConveyorTrackingFB() { MC_ActivateConveyorTrackingFB::FB_init(false, false); }
    MC_ActivateConveyorTrackingFB(const MC_ActivateConveyorTrackingFB&) = delete;
    MC_ActivateConveyorTrackingFB& operator=(const MC_ActivateConveyorTrackingFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ActivateConveyorTrackingParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values:
    // • TrackingStatusByte
    // • RCEncoderValue
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // Command output
    ActivateConveyorTrackingOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ActivateConveyorTrackingParCmd _parCmd;
    // command data to send
    ActivateConveyorTrackingSendData _command;
    // response data received
    ActivateConveyorTrackingRecvData _response;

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
    DINT OnExecCancel(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
