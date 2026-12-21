// SRCI Robot Library - C++ client: MC_DeleteSplineFB (ST source: POUs/Spline/MC_DeleteSpline/MC_DeleteSplineFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Delete spline previously created on RC
class MC_DeleteSplineFB : public RobotLibraryBaseExecuteFB {
public:
    MC_DeleteSplineFB() { MC_DeleteSplineFB::FB_init(false, false); }
    MC_DeleteSplineFB(const MC_DeleteSplineFB&) = delete;
    MC_DeleteSplineFB& operator=(const MC_DeleteSplineFB&) = delete;

    // VAR_INPUT
    // command parameter
    DeleteSplineParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    DeleteSplineOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    DeleteSplineParCmd _parCmd;
    // command data to send
    DeleteSplineSendData _command;
    // response data received
    DeleteSplineRecvData _response;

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
