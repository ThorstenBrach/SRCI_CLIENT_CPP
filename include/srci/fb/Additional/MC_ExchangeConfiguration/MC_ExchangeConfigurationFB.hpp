// SRCI Robot Library - C++ client: MC_ExchangeConfigurationFB (ST source: POUs/Additional/MC_ExchangeConfiguration/MC_ExchangeConfigurationFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Reads and writes specific configuration parameters on RC that are required for the RI to work
class MC_ExchangeConfigurationFB : public RobotLibraryBaseEnableFB {
public:
    MC_ExchangeConfigurationFB() { MC_ExchangeConfigurationFB::FB_init(false, false); }
    MC_ExchangeConfigurationFB(const MC_ExchangeConfigurationFB&) = delete;
    MC_ExchangeConfigurationFB& operator=(const MC_ExchangeConfigurationFB&) = delete;

    // VAR_INPUT
    // Command parameter
    ExchangeConfigurationParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command results
    ExchangeConfigurationOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    ExchangeConfigurationParCmd _parCmd;
    // command data to send
    ExchangeConfigurationSendData _command;
    // response data received
    ExchangeConfigurationRecvData _response;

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
    DINT OnExecCancel(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
