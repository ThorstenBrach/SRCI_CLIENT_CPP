// SRCI Robot Library - C++ client: RobotLibraryBaseFB (ST source: POUs/_internal/BaseFBs/RobotLibraryBaseFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryLogFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"

namespace srci {

class RobotLibraryBaseFB : public RobotLibraryLogFB {
public:
    RobotLibraryBaseFB() {}
    RobotLibraryBaseFB(const RobotLibraryBaseFB&) = delete;
    RobotLibraryBaseFB& operator=(const RobotLibraryBaseFB&) = delete;

    // VAR_INPUT
    // User defined command name
    STRING<80> Name;
    // Execution Mode
    ExecutionMode ExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    // Priority
    PriorityLevel Priority = PriorityLevel::VERY_HIGH;
    // VAR_OUTPUT
    // Command data
    RobotLibraryCommandDataFB CommandData;
    // response data
    RobotLibraryResponseDataFB ResponseData;
    // An error occurred during the execution of the command
    BOOL Error = false;
    // ErrorID reported by RC for error identification according to Table 7-1
    WORD ErrorID = 0;
    RobotLibraryErrorIdEnum ErrorIdEnum = RobotLibraryErrorIdEnum::NO_ERROR;
    STRING<40> ErrorAddTxt;
    // WarningID for warning identification reported during execution of command according to Table 7-3
    WORD WarningID = 0;
    RobotLibraryWarningIdEnum WarningIdEnum = RobotLibraryWarningIdEnum::NO_WARNING;
    // InfoID for info identification reported during execution of command according to Table 7-5
    WORD InfoID = 0;
    RobotLibraryInfoIdEnum InfoIdEnum = RobotLibraryInfoIdEnum::NO_INFO;
    // VAR_IN_OUT
    // Robot assignment of function
    ::srci::AxesGroup* AxesGroup = nullptr;
    // VAR
    // Rising edge for error
    R_TRIG _error_R;
    // Rising edge for warning
    R_TRIG _warning_R;
    // Rising edge for information
    R_TRIG _info_R;
    // clear error active
    BOOL _clearError = false;
    // cancel active
    BOOL _cancel = false;
    // unique ID
    UDINT _uniqueID = 0;
    // flag for response received
    BOOL _responseReceived = false;
    // internal step counter
    DINT _stepCmd = 0;
    // internal timer
    TON _timerCmd;
    // internal timeout
    TIME _timeoutCmd = 5000;
    // internal step counter for ClearError
    DINT _stepClearError = 0;
    // internal timer for ClearError
    TON _timerClearError;
    // internal timeout for ClearError
    TIME _timeoutClearError = 5000;
    // internal step counter for Cancel
    DINT _stepCancel = 0;
    // internal timer for Cancel
    TON _timerCancel;
    // internal timeout for Cancel
    TIME _timeoutCancel = 5000;
    // internal command header
    CmdHeader _cmdHeader;
    // internal response header
    RspHeader _rspHeader;
    // internal flag for send a parameter update
    BOOL _parameterUpdateInternal = false;
    // internal flag for parameter has changed
    BOOL _parameterChanged = false;
    // internal flag for parameter are valid
    BOOL _parameterValid = false;
    // message of the command for the message buffer
    AlarmMessage _alarmMessage;
    // block type and command name for the messages
    STRING<80> _messageSource;
    // axes group of the running command
    ::srci::AxesGroup* _axesGroupAdr = nullptr;
    // _axesGroupAdr is valid
    BOOL _axesGroupStored = false;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual DINT CallBack(const AxesGroupAcyclicAcrEntryRspBuffer& RspData, const SystemTime& Timestamp);
    virtual BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup);
    virtual BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup);
    virtual BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup);
    virtual RobotLibraryCommandDataFB CreateCommandPayload(::srci::AxesGroup& AxesGroup);
    virtual void OnApplyOutCmd(CmdMessageState State);
    virtual void OnCall(::srci::AxesGroup& AxesGroup);
    virtual DINT OnExecRun(::srci::AxesGroup& AxesGroup);
    virtual DINT OnOnlineChange(::srci::AxesGroup& AxesGroup);
    virtual void OnUpdateStateFlags(CmdMessageState State);
    virtual DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp);
    virtual DINT Reset();
    virtual void SetError(WORD ErrorID, BOOL Overwrite);
    virtual void SetInfo(WORD InfoID, BOOL Overwrite);
    virtual void SetWarning(WORD WarningID, BOOL Overwrite);
    virtual BOOL HasError();
    virtual BOOL HasInfo();
    virtual BOOL HasWarning();
};

}  // namespace srci
