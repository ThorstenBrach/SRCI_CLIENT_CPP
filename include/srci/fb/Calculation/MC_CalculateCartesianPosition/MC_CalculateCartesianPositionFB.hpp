// SRCI Robot Library - C++ client: MC_CalculateCartesianPositionFB (ST source: POUs/Calculation/MC_CalculateCartesianPosition/MC_CalculateCartesianPositionFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Calculate cartesian position from existing cartesian position
class MC_CalculateCartesianPositionFB : public RobotLibraryBaseExecuteFB {
public:
    MC_CalculateCartesianPositionFB() { MC_CalculateCartesianPositionFB::FB_init(false, false); }
    MC_CalculateCartesianPositionFB(const MC_CalculateCartesianPositionFB&) = delete;
    MC_CalculateCartesianPositionFB& operator=(const MC_CalculateCartesianPositionFB&) = delete;

    // VAR_INPUT
    // Command parameter
    CalculateCartesianPositionParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    CalculateCartesianPositionOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    CalculateCartesianPositionParCmd _parCmd;
    // command data to send
    CalculateCartesianPositionSendData _command;
    // response data received
    CalculateCartesianPositionRecvData _response;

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
