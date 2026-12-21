// SRCI Robot Library - C++ client: MC_ReadActualForceFB (ST source: POUs/ForceControl/MC_ReadActualForce/MC_ReadActualForceFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read actual force/torque at TCP
class MC_ReadActualForceFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadActualForceFB() { MC_ReadActualForceFB::FB_init(false, false); }
    MC_ReadActualForceFB(const MC_ReadActualForceFB&) = delete;
    MC_ReadActualForceFB& operator=(const MC_ReadActualForceFB&) = delete;

    // VAR_INPUT
    // Processing Mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Command parameter
    ReadActualForceParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values:
    // - ActualForce
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // Command output
    ReadActualForceOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadActualForceParCmd _parCmd;
    // command data to send
    ReadActualForceSendData _command;
    // response data received
    ReadActualForceRecvData _response;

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
