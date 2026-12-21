// SRCI Robot Library - C++ client: MC_ConfigureConveyorFB (ST source: POUs/ConveyorTracking/MC_ConfigureConveyor/MC_ConfigureConveyorFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Configure conveyor parameters
class MC_ConfigureConveyorFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ConfigureConveyorFB() { MC_ConfigureConveyorFB::FB_init(false, false); }
    MC_ConfigureConveyorFB(const MC_ConfigureConveyorFB&) = delete;
    MC_ConfigureConveyorFB& operator=(const MC_ConfigureConveyorFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ConfigureConveyorParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    ConfigureConveyorOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ConfigureConveyorParCmd _parCmd;
    // command data to send
    ConfigureConveyorSendData _command;
    // response data received
    ConfigureConveyorRecvData _response;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    RobotLibraryCommandDataFB CreateCommandPayload(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
