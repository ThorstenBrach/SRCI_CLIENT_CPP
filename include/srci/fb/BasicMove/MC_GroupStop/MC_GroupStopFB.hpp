// SRCI Robot Library - C++ client: MC_GroupStopFB (ST source: POUs/BasicMove/MC_GroupStop/MC_GroupStopFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Abort actual movement and delete buffer
class MC_GroupStopFB : public RobotLibraryBaseExecuteFB {
public:
    MC_GroupStopFB() { MC_GroupStopFB::FB_init(false, false); }
    MC_GroupStopFB(const MC_GroupStopFB&) = delete;
    MC_GroupStopFB& operator=(const MC_GroupStopFB&) = delete;

    // VAR_INPUT
    // Command parameter
    GroupStopParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Frame index
    SequenceFlag AbortedSequence = SequenceFlag::NO_SEQUENCE;
    // Command output
    GroupStopOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    GroupStopParCmd _parCmd;
    // command data to send
    GroupStopSendData _command;
    // response data received
    GroupStopRecvData _response;
    // VAR_OUTPUT
    BOOL Active = false;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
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
