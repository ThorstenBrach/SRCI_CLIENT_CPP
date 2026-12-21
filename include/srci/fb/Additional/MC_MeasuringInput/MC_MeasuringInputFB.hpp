// SRCI Robot Library - C++ client: MC_MeasuringInputFB (ST source: POUs/Additional/MC_MeasuringInput/MC_MeasuringInputFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Capture trigger Position, measuring input
class MC_MeasuringInputFB : public RobotLibraryBaseExecuteFB {
public:
    MC_MeasuringInputFB() { MC_MeasuringInputFB::FB_init(false, false); }
    MC_MeasuringInputFB(const MC_MeasuringInputFB&) = delete;
    MC_MeasuringInputFB& operator=(const MC_MeasuringInputFB&) = delete;

    // VAR_INPUT
    // Command parameter
    MeasuringInputParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    MeasuringInputOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    MeasuringInputParCmd _parCmd;
    // command data to send
    MeasuringInputSendData _command;
    // response data received
    MeasuringInputRecvData _response;
    // VAR_OUTPUT
    BOOL CommandAborted = false;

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
