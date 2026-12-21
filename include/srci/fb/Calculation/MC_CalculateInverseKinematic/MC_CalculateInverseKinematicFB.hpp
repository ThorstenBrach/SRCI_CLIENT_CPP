// SRCI Robot Library - C++ client: MC_CalculateInverseKinematicFB (ST source: POUs/Calculation/MC_CalculateInverseKinematic/MC_CalculateInverseKinematicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Calculate Inverse Kinematic
class MC_CalculateInverseKinematicFB : public RobotLibraryBaseExecuteFB {
public:
    MC_CalculateInverseKinematicFB() { MC_CalculateInverseKinematicFB::FB_init(false, false); }
    MC_CalculateInverseKinematicFB(const MC_CalculateInverseKinematicFB&) = delete;
    MC_CalculateInverseKinematicFB& operator=(const MC_CalculateInverseKinematicFB&) = delete;

    // VAR_INPUT
    // Command parameter
    CalculateInverseKinematicParCmd ParCmd;
    // VAR_OUTPUT
    BOOL CommandBuffered = false;
    // Command output
    CalculateInverseKinematicOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    CalculateInverseKinematicParCmd _parCmd;
    // command data to send
    CalculateInverseKinematicSendData _command;
    // response data received
    CalculateInverseKinematicRecvData _response;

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
