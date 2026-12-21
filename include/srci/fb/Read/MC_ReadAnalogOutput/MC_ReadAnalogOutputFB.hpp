// SRCI Robot Library - C++ client: MC_ReadAnalogOutputFB (ST source: POUs/Read/MC_ReadAnalogOutput/MC_ReadAnalogOutputFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read analog output of RC new function block (SRCI command 6108 ReadAnalogOutput, spec 6.4.12)
class MC_ReadAnalogOutputFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadAnalogOutputFB() { MC_ReadAnalogOutputFB::FB_init(false, false); }
    MC_ReadAnalogOutputFB(const MC_ReadAnalogOutputFB&) = delete;
    MC_ReadAnalogOutputFB& operator=(const MC_ReadAnalogOutputFB&) = delete;

    // VAR_INPUT
    // Processing Mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // command parameter
    ReadAnalogOutputParCmd ParCmd;
    // VAR_OUTPUT
    // TRUE, while the following outputs return valid values:
    // • Values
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
    ReadAnalogOutputOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ReadAnalogOutputParCmd _parCmd;
    // command data to send
    ReadAnalogOutputSendData _command;
    // response data received
    ReadAnalogOutputRecvData _response;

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
