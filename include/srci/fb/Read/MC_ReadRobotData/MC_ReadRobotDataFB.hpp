// SRCI Robot Library - C++ client: MC_ReadRobotDataFB (ST source: POUs/Read/MC_ReadRobotData/MC_ReadRobotDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read robot-specific data from the RC
class MC_ReadRobotDataFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadRobotDataFB() { MC_ReadRobotDataFB::FB_init(false, false); }
    MC_ReadRobotDataFB(const MC_ReadRobotDataFB&) = delete;
    MC_ReadRobotDataFB& operator=(const MC_ReadRobotDataFB&) = delete;

    // VAR_INPUT
    // internal copy of command parameter
    ReadRobotDataParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadRobotDataOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadRobotDataParCmd _parCmd;
    // command data to send
    ReadRobotDataSendData _command;
    // response data received
    ReadRobotDataRecvData _response;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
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
