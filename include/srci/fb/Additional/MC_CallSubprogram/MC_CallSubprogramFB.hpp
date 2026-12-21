// SRCI Robot Library - C++ client: MC_CallSubprogramFB (ST source: POUs/Additional/MC_CallSubprogram/MC_CallSubprogramFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Call subprogram stored in RC from PLC
class MC_CallSubprogramFB : public RobotLibraryBaseExecuteFB {
public:
    MC_CallSubprogramFB() { MC_CallSubprogramFB::FB_init(false, false); }
    MC_CallSubprogramFB(const MC_CallSubprogramFB&) = delete;
    MC_CallSubprogramFB& operator=(const MC_CallSubprogramFB&) = delete;

    // VAR_INPUT
    // command parameter
    CallSubprogramParCmd ParCmd;
    // Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    // Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    // VAR_OUTPUT
    // TRUE while the output ReturnData returns valid data according to the user defined subprogram
    BOOL Valid = false;
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // The requested subprogram on the RC is in progress. Movement of the axes trough this subprogram is possible.
    BOOL InProgress = false;
    // The command was aborted by another command
    BOOL CommandAborted = false;
    // TRUE, while command is interrupted during execution and can be continued.
    BOOL CommandInterrupted = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command outputs
    CallSubprogramOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    CallSubprogramParCmd _parCmd;
    // command data to send
    CallSubprogramSendData _command;
    // response data received
    CallSubprogramRecvData _response;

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
