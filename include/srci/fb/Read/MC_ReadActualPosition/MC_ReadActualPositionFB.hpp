// SRCI Robot Library - C++ client: MC_ReadActualPositionFB (ST source: POUs/Read/MC_ReadActualPosition/MC_ReadActualPositionFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read the actual position – TCP: X…RZ + config/Turn, … Joint: (J1…E6)
class MC_ReadActualPositionFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadActualPositionFB() { MC_ReadActualPositionFB::FB_init(false, false); }
    MC_ReadActualPositionFB(const MC_ReadActualPositionFB&) = delete;
    MC_ReadActualPositionFB& operator=(const MC_ReadActualPositionFB&) = delete;

    // VAR_INPUT
    // Processing mode - For more information see chapter 5.6.4.5.
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    ReadActualPositionParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values
    // • ActualCartesianPosition
    // • ToolNoReturn
    // • FrameNoReturn
    // • ActualJointPosition
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued.
    BOOL CommandInterrupted = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command outputs
    ReadActualPositionOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadActualPositionParCmd _parCmd;
    // command data to send
    ReadActualPositionSendData _command;
    // response data received
    ReadActualPositionRecvData _response;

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
