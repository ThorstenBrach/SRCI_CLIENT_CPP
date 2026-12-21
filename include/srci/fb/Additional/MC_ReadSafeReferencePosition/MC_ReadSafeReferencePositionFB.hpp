// SRCI Robot Library - C++ client: MC_ReadSafeReferencePositionFB (ST source: POUs/Additional/MC_ReadSafeReferencePosition/MC_ReadSafeReferencePositionFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read a safe reference position of the RC new function block (SRCI command 7009 ReadSafeReferencePosition, spec 6.5.38)
class MC_ReadSafeReferencePositionFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadSafeReferencePositionFB() { MC_ReadSafeReferencePositionFB::FB_init(false, false); }
    MC_ReadSafeReferencePositionFB(const MC_ReadSafeReferencePositionFB&) = delete;
    MC_ReadSafeReferencePositionFB& operator=(const MC_ReadSafeReferencePositionFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadSafeReferencePositionParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadSafeReferencePositionOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadSafeReferencePositionParCmd _parCmd;
    // command data to send
    ReadSafeReferencePositionSendData _command;
    // response data received
    ReadSafeReferencePositionRecvData _response;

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
