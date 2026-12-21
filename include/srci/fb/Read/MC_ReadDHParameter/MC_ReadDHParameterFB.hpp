// SRCI Robot Library - C++ client: MC_ReadDHParameterFB (ST source: POUs/Read/MC_ReadDHParameter/MC_ReadDHParameterFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read DH (Denavit–Hartenberg) parameters of robot
class MC_ReadDHParameterFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadDHParameterFB() { MC_ReadDHParameterFB::FB_init(false, false); }
    MC_ReadDHParameterFB(const MC_ReadDHParameterFB&) = delete;
    MC_ReadDHParameterFB& operator=(const MC_ReadDHParameterFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadDHParameterParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadDHParameterOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadDHParameterParCmd _parCmd;
    // command data to send
    ReadDHParameterSendData _command;
    // response data received
    ReadDHParameterRecvData _response;
    BYTE _directionBits = 0;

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
