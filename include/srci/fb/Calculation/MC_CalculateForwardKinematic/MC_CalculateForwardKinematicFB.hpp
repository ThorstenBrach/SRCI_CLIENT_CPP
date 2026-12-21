// SRCI Robot Library - C++ client: MC_CalculateForwardKinematicFB (ST source: POUs/Calculation/MC_CalculateForwardKinematic/MC_CalculateForwardKinematicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Calculate Forward Kinematic
class MC_CalculateForwardKinematicFB : public RobotLibraryBaseExecuteFB {
public:
    MC_CalculateForwardKinematicFB() { MC_CalculateForwardKinematicFB::FB_init(false, false); }
    MC_CalculateForwardKinematicFB(const MC_CalculateForwardKinematicFB&) = delete;
    MC_CalculateForwardKinematicFB& operator=(const MC_CalculateForwardKinematicFB&) = delete;

    // VAR_INPUT
    // Command parameter
    CalculateForwardKinematicParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    CalculateForwardKinematicOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    CalculateForwardKinematicParCmd _parCmd;
    // command data to send
    CalculateForwardKinematicSendData _command;
    // response data received
    CalculateForwardKinematicRecvData _response;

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
