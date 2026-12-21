// SRCI Robot Library - C++ client: MC_ReturnToPrimaryFB (ST source: POUs/BasicMove/MC_ReturnToPrimary/MC_ReturnToPrimaryFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"

namespace srci {

// Return to path left during active interrupt
class MC_ReturnToPrimaryFB : public RobotLibraryBaseFB {
public:
    MC_ReturnToPrimaryFB() { MC_ReturnToPrimaryFB::FB_init(false, false); }
    MC_ReturnToPrimaryFB(const MC_ReturnToPrimaryFB&) = delete;
    MC_ReturnToPrimaryFB& operator=(const MC_ReturnToPrimaryFB&) = delete;

    // VAR_INPUT
    // Activate ReturnToPrimary
    BOOL Enable = false;
    // command parameter
    ReturnToPrimaryParCmd ParCmd;
    // VAR_OUTPUT
    // The command has been completed successfully
    BOOL Done = false;
    // FB is being processed
    BOOL Busy = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command takes control of the motion of the according axis group
    BOOL Active = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued
    BOOL CommandInterrupted = false;
    // command results
    ReturnToPrimaryOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReturnToPrimaryParCmd _parCmd;
    // command data to send
    ReturnToPrimarySendData _command;
    // response data received
    ReturnToPrimaryRecvData _response;
    // Rising edge for enable
    R_TRIG _enable_R;
    // Falling edge for enable
    F_TRIG _enable_F;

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
