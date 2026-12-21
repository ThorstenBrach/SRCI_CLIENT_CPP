// SRCI Robot Library - C++ client: MC_SetOperationModeFB (ST source: POUs/General/MC_SetOperationMode/MC_SetOperationModeFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Switch operation mode of RC (Automatic External, T1 External, T2 External)
class MC_SetOperationModeFB : public RobotLibraryBaseExecuteFB {
public:
    MC_SetOperationModeFB() { MC_SetOperationModeFB::FB_init(false, false); }
    MC_SetOperationModeFB(const MC_SetOperationModeFB&) = delete;
    MC_SetOperationModeFB& operator=(const MC_SetOperationModeFB&) = delete;

    // VAR_INPUT
    // command parameter
    SetOperationModeParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    SetOperationModeOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    SetOperationModeParCmd _parCmd;
    // command data to send
    SetOperationModeSendData _command;
    // response data received
    SetOperationModeRecvData _response;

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
