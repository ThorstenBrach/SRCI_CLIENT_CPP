// SRCI Robot Library - C++ client: MC_CreateSplineFB (ST source: POUs/Spline/MC_CreateSpline/MC_CreateSplineFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Create spline on RC from positions stored in PLC
class MC_CreateSplineFB : public RobotLibraryBaseExecuteFB {
public:
    MC_CreateSplineFB() { MC_CreateSplineFB::FB_init(false, false); }
    MC_CreateSplineFB(const MC_CreateSplineFB&) = delete;
    MC_CreateSplineFB& operator=(const MC_CreateSplineFB&) = delete;

    // VAR_INPUT
    // command parameter
    CreateSplineParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    CreateSplineOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    CreateSplineParCmd _parCmd;
    // command data to send
    CreateSplineSendData _command;
    // response data received
    CreateSplineRecvData _response;
    DINT _pointIndex = 1;
    DINT _pointCount = 0;
    SplineData _emptyPoint;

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
