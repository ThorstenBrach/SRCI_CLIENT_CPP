// SRCI Robot Library - C++ client: MC_ReadActualTCPVelocityFB (ST source: POUs/Read/MC_ReadActualTCPVelocity/MC_ReadActualTCPVelocityFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read actual TCP velocity
class MC_ReadActualTCPVelocityFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadActualTCPVelocityFB() { MC_ReadActualTCPVelocityFB::FB_init(false, false); }
    MC_ReadActualTCPVelocityFB(const MC_ReadActualTCPVelocityFB&) = delete;
    MC_ReadActualTCPVelocityFB& operator=(const MC_ReadActualTCPVelocityFB&) = delete;

    // VAR_INPUT
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Defines the target sequence in which the command will be executed
    // For more information about the differentiation of sequences see chapter 5.5.3.4
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    ReadActualTCPVelocityParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values:
    // • ActualTCPVelocity
    // • ToolNoReturn
    // • FrameNoReturn
    BOOL Valid = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // TRUE, while command is interrupted during execution and can be continued
    BOOL CommandInterrupted = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command outputs
    ReadActualTCPVelocityOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadActualTCPVelocityParCmd _parCmd;
    // command data to send
    ReadActualTCPVelocitySendData _command;
    // response data received
    ReadActualTCPVelocityRecvData _response;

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
