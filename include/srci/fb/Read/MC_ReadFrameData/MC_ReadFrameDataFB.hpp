// SRCI Robot Library - C++ client: MC_ReadFrameDataFB (ST source: POUs/Read/MC_ReadFrameData/MC_ReadFrameDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read content of selected user frame number
class MC_ReadFrameDataFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadFrameDataFB() { MC_ReadFrameDataFB::FB_init(false, false); }
    MC_ReadFrameDataFB(const MC_ReadFrameDataFB&) = delete;
    MC_ReadFrameDataFB& operator=(const MC_ReadFrameDataFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadFrameDataParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadFrameDataOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadFrameDataParCmd _parCmd;
    // command data to send
    ReadFrameDataSendData _command;
    // response data received
    ReadFrameDataRecvData _response;
    // VAR_INPUT
    BOOL UpdateSystemData = true;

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
