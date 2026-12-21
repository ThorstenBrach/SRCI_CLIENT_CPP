// SRCI Robot Library - C++ client: MC_ReadMessagesFB (ST source: POUs/Read/MC_ReadMessages/MC_ReadMessagesFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Read error codes of pending errors and move them into user data block "RobotData"
class MC_ReadMessagesFB : public RobotLibraryBaseEnableFB {
public:
    MC_ReadMessagesFB() { MC_ReadMessagesFB::FB_init(false, false); }
    MC_ReadMessagesFB(const MC_ReadMessagesFB&) = delete;
    MC_ReadMessagesFB& operator=(const MC_ReadMessagesFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadMessagesParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values:
    // • Values
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadMessagesOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadMessagesParCmd _parCmd;
    // command data to send
    ReadMessagesSendData _command;
    // response data received
    ReadMessagesRecvData _response;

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
    DINT OnExecCancel(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
