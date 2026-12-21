// SRCI Robot Library - C++ client: MC_AbortMeasuringInputFB (ST source: POUs/Additional/MC_AbortMeasuringInput/MC_AbortMeasuringInputFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Abort triggering of Position, measuring input
class MC_AbortMeasuringInputFB : public RobotLibraryBaseExecuteFB {
public:
    MC_AbortMeasuringInputFB() { MC_AbortMeasuringInputFB::FB_init(false, false); }
    MC_AbortMeasuringInputFB(const MC_AbortMeasuringInputFB&) = delete;
    MC_AbortMeasuringInputFB& operator=(const MC_AbortMeasuringInputFB&) = delete;

    // VAR_INPUT
    // Command parameter
    AbortMeasuringInputParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    AbortMeasuringInputOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    AbortMeasuringInputParCmd _parCmd;
    // command data to send
    AbortMeasuringInputSendData _command;
    // response data received
    AbortMeasuringInputRecvData _response;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    RobotLibraryCommandDataFB CreateCommandPayload(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
