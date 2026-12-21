// SRCI Robot Library - C++ client: MC_ShiftPositionFB (ST source: POUs/Additional/MC_ShiftPosition/MC_ShiftPositionFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Transform a defined position in space
class MC_ShiftPositionFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ShiftPositionFB() { MC_ShiftPositionFB::FB_init(false, false); }
    MC_ShiftPositionFB(const MC_ShiftPositionFB&) = delete;
    MC_ShiftPositionFB& operator=(const MC_ShiftPositionFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ShiftPositionParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    ShiftPositionOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ShiftPositionParCmd _parCmd;
    // command data to send
    ShiftPositionSendData _command;
    // response data received
    ShiftPositionRecvData _response;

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
