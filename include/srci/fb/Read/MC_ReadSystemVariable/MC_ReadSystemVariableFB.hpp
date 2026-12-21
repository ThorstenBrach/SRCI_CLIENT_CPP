// SRCI Robot Library - C++ client: MC_ReadSystemVariableFB (ST source: POUs/Read/MC_ReadSystemVariable/MC_ReadSystemVariableFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read specific parameter of the robot
class MC_ReadSystemVariableFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadSystemVariableFB() { MC_ReadSystemVariableFB::FB_init(false, false); }
    MC_ReadSystemVariableFB(const MC_ReadSystemVariableFB&) = delete;
    MC_ReadSystemVariableFB& operator=(const MC_ReadSystemVariableFB&) = delete;

    // VAR_INPUT
    // Processing Mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    ReadSystemVariableParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values:
    // • DataType
    // • Data_0
    // • Data_1
    // • Data_2
    // • Data_3
    // • Data_4
    // • Data_5
    // • Data_6
    // • Data_7
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The command was aborted by another command.
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued
    BOOL CommandInterrupted = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command outputs
    ReadSystemVariableOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadSystemVariableParCmd _parCmd;
    // command data to send
    ReadSystemVariableSendData _command;
    // response data received
    ReadSystemVariableRecvData _response;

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
