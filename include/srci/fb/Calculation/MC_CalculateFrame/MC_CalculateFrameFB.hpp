// SRCI Robot Library - C++ client: MC_CalculateFrameFB (ST source: POUs/Calculation/MC_CalculateFrame/MC_CalculateFrameFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Calculate frame with three-point method
class MC_CalculateFrameFB : public RobotLibraryBaseExecuteFB {
public:
    MC_CalculateFrameFB() { MC_CalculateFrameFB::FB_init(false, false); }
    MC_CalculateFrameFB(const MC_CalculateFrameFB&) = delete;
    MC_CalculateFrameFB& operator=(const MC_CalculateFrameFB&) = delete;

    // VAR_INPUT
    // command parameter
    CalculateFrameParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Command output
    CalculateFrameOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    CalculateFrameParCmd _parCmd;
    // command data to send
    CalculateFrameSendData _command;
    // response data received
    CalculateFrameRecvData _response;
    // Incremented with each position of the input parameter "PositionsArray" sent from the PLC to the RC.
    // Default: 0
    USINT _dataIndex = 0;
    // Set TRUE by the client, when according to the user selected "Mode" the final position of the input parameter "PositionsArray" is sent to the RC.
    // Default: FALSE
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
