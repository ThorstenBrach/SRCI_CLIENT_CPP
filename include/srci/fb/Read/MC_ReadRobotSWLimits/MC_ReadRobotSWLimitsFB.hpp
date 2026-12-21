// SRCI Robot Library - C++ client: MC_ReadRobotSWLimitsFB (ST source: POUs/Read/MC_ReadRobotSWLimits/MC_ReadRobotSWLimitsFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read actual software limits of the axes Positive and negative Limit of Joint J1…J6, E1…E6
class MC_ReadRobotSWLimitsFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadRobotSWLimitsFB() { MC_ReadRobotSWLimitsFB::FB_init(false, false); }
    MC_ReadRobotSWLimitsFB(const MC_ReadRobotSWLimitsFB&) = delete;
    MC_ReadRobotSWLimitsFB& operator=(const MC_ReadRobotSWLimitsFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadRobotSWLimitsParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadRobotSWLimitsOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadRobotSWLimitsParCmd _parCmd;
    // command data to send
    ReadRobotSWLimitsSendData _command;
    // response data received
    ReadRobotSWLimitsRecvData _response;
    // VAR_INPUT
    BOOL UpdateSystemData = true;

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
