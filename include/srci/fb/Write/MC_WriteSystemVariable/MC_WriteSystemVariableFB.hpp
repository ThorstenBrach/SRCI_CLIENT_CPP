// SRCI Robot Library - C++ client: MC_WriteSystemVariableFB (ST source: POUs/Write/MC_WriteSystemVariable/MC_WriteSystemVariableFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Write specific parameter of the robot
class MC_WriteSystemVariableFB : public RobotLibraryBaseExecuteFB {
public:
    MC_WriteSystemVariableFB() { MC_WriteSystemVariableFB::FB_init(false, false); }
    MC_WriteSystemVariableFB(const MC_WriteSystemVariableFB&) = delete;
    MC_WriteSystemVariableFB& operator=(const MC_WriteSystemVariableFB&) = delete;

    // VAR_INPUT
    // Processing Mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    WriteSystemVariableParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued
    BOOL CommandInterrupted = false;
    // TRUE, when parameters were overwritten but not activated on RC until a restart of the RC
    BOOL RestartRequested = false;
    // command outputs
    WriteSystemVariableOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    WriteSystemVariableParCmd _parCmd;
    // command data to send
    WriteSystemVariableSendData _command;
    // response data received
    WriteSystemVariableRecvData _response;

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
