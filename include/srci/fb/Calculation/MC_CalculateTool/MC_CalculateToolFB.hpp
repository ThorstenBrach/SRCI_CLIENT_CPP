// SRCI Robot Library - C++ client: MC_CalculateToolFB (ST source: POUs/Calculation/MC_CalculateTool/MC_CalculateToolFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Calculate tool (TCP) with four-point method
class MC_CalculateToolFB : public RobotLibraryBaseExecuteFB {
public:
    MC_CalculateToolFB() { MC_CalculateToolFB::FB_init(false, false); }
    MC_CalculateToolFB(const MC_CalculateToolFB&) = delete;
    MC_CalculateToolFB& operator=(const MC_CalculateToolFB&) = delete;

    // VAR_INPUT
    // Command parameter
    CalculateToolParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    CalculateToolOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    CalculateToolParCmd _parCmd;
    // command data to send
    CalculateToolSendData _command;
    // response data received
    CalculateToolRecvData _response;
    // Incremented with each position of the input parameter "PositionsArray" sent from the PLC to the RC.
    // • Default: 0
    USINT _dataIndex = 0;
    // Set TRUE by the client, when according to the user selected "Mode" the final position of the input parameter "PositionsArray" is sent to the RC.
    // • Default: FALSE
    BOOL _dataComplete = false;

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
