// SRCI Robot Library - C++ client: MC_EnableRobotFB (ST source: POUs/General/MC_EnableRobot/MC_EnableRobotFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Enable/Disable robot into RA power state "Enabled"
class MC_EnableRobotFB : public RobotLibraryBaseEnableFB {
public:
    MC_EnableRobotFB() { MC_EnableRobotFB::FB_init(false, false); }
    MC_EnableRobotFB(const MC_EnableRobotFB&) = delete;
    MC_EnableRobotFB& operator=(const MC_EnableRobotFB&) = delete;

    // VAR_INPUT
    // Command parameter
    EnableRobotParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command results
    EnableRobotOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    EnableRobotParCmd _parCmd;
    // command data to send
    EnableRobotSendData _command;
    // response data received
    EnableRobotRecvData _response;
    // internal flag for synchronisation valid
    BOOL _synchronizationValid = false;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    virtual BOOL CheckSynchronizationValid(::srci::AxesGroup& AxesGroup);
    RobotLibraryCommandDataFB CreateCommandPayload(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    DINT OnExecCancel(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
