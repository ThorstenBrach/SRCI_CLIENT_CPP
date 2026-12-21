// SRCI Robot Library - C++ client: MC_ReadServerLogFB (ST source: POUs/General/MC_ReadServerLog/MC_ReadServerLogFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseExecuteFB.hpp"

namespace srci {

// Read a server log of the RC line by line into LogFile
class MC_ReadServerLogFB : public RobotLibraryBaseExecuteFB {
public:
    MC_ReadServerLogFB() { MC_ReadServerLogFB::FB_init(false, false); }
    MC_ReadServerLogFB(const MC_ReadServerLogFB&) = delete;
    MC_ReadServerLogFB& operator=(const MC_ReadServerLogFB&) = delete;

    // VAR_INPUT
    // command parameter
    ReadServerLogParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // command outputs
    ReadServerLogOutCmd OutCmd;
    // VAR_IN_OUT
    // Requested log file: one log line per element
    ArrayRef<STRING<1023>> LogFile{};
    // VAR
    // internal copy of command parameter
    ReadServerLogParCmd _parCmd;
    // command data to send
    ReadServerLogSendData _command;
    // response data received
    ReadServerLogRecvData _response;
    // a part of the log was received and must be stored in LogFile (StoreLogContent)
    BOOL _contentReceived = false;
    // the response to the current Offset was handled
    BOOL _offsetHandled = false;
    // new rising edge of Execute during the transfer: start again after the end of this one
    BOOL _restart = false;
    // index of the element of LogFile for the current log line
    DINT _line = 0;
    // number of elements of LogFile used by this transfer
    DINT _lines = 0;
    // a log line is open (parts received, end of line not yet)
    BOOL _lineOpen = false;
    // characters of the current log line
    DINT _lineLen = 0;
    // characters copied from the received part
    DINT _copyLen = 0;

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
    virtual void StoreLogContent(::srci::AxesGroup& AxesGroup, ArrayRef<STRING<1023>> LogFile);
};

}  // namespace srci
