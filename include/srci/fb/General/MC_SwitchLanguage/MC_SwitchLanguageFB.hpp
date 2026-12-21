// SRCI Robot Library - C++ client: MC_SwitchLanguageFB (ST source: POUs/General/MC_SwitchLanguage/MC_SwitchLanguageFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Switch language of robot teach pendant from PLC
class MC_SwitchLanguageFB : public RobotLibraryBaseExecuteFB {
public:
    MC_SwitchLanguageFB() { MC_SwitchLanguageFB::FB_init(false, false); }
    MC_SwitchLanguageFB(const MC_SwitchLanguageFB&) = delete;
    MC_SwitchLanguageFB& operator=(const MC_SwitchLanguageFB&) = delete;

    // VAR_INPUT
    // Command parameter
    SwitchLanguageParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command results
    SwitchLanguageOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    SwitchLanguageParCmd _parCmd;
    // command data to send
    SwitchLanguageSendData _command;
    // response data received
    SwitchLanguageRecvData _response;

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
