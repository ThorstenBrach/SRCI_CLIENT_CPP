// SRCI Robot Library - C++ client: MC_ExchangeConfigurationFB (ST source: POUs/Additional/MC_ExchangeConfiguration/MC_ExchangeConfigurationFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_ExchangeConfiguration/MC_ExchangeConfigurationFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/DATA_ENABLE_SYNC_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/DATA_IN_SYNC_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/LOG_LEVEL_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SYNC_REACTION_TO_STRING.hpp"

namespace srci {

void MC_ExchangeConfigurationFB::operator()() {
    RobotLibraryBaseEnableFB::operator()();
}

BOOL MC_ExchangeConfigurationFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 33, BYTE> Payload = ARRAY<1, 33, BYTE>();
    // Null Byte array
    ARRAY<1, 33, BYTE> Null = ARRAY<1, 33, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 33, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(ExchangeConfigurationSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 33, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 33, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_ExchangeConfigurationFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = true;  // Function is mandatory
    return CheckFunctionSupported;

    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.ExchangeConfiguration;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseEnableFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_ExchangeConfigurationFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(ExchangeConfigurationParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(ExchangeConfigurationParCmd))) != RobotLibraryConstants::OK;

    // check parameter valid ?
    _parameterValid = this->CheckParameterValid(AxesGroup);

    if ((_parameterChanged && _parameterValid) || _parameterUpdateInternal) {
        // Create log entry for parameter changed event
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "NotifyParameterChanged Event {1}", "");

        // reset internal flag for send parameter update
        _parameterUpdateInternal = false;
        // update internal copy of parameters
        _parCmd = ParCmd;
        // inc parameter sequence
        _command.ParSeq = static_cast<BYTE>(_command.ParSeq + 1);
        // update command data
        CommandData = this->CreateCommandPayload(AxesGroup);  // ( Access via reference to rCommandFB in ACR )
        // notify active command register
        AxesGroup.Acyclic.ActiveCommandRegister.set_NotifyParameterChanged(_uniqueID);
        // Reset parameter accepted flag
        ParameterAccepted = false;
    }
    return CheckParameterChanged;
}

BOOL MC_ExchangeConfigurationFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;

    // Check ParCmd.LogLevel valid ?
    if ((((((ParCmd.LogLevel != Severity::DEACTIVATE) && (ParCmd.LogLevel != Severity::DEBUG)) && (ParCmd.LogLevel != Severity::INFO)) && (ParCmd.LogLevel != Severity::WARNING)) && (ParCmd.LogLevel != Severity::ERROR)) && (ParCmd.LogLevel != Severity::FATAL_ERROR)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LogLevel = {1}", LOG_LEVEL_TO_STRING(ParCmd.LogLevel));
        return CheckParameterValid;
    }

    // Check ParCmd.WaitAtBlendingZone
    // -> no plausibility check for boolean
    // Check ParCmd.AllowSecSeqWhileSubprogram
    // -> no plausibility check for boolean
    // Check ParCmd.DelayTime valid ?
    if (ParCmd.DelayTime < 0) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.DelayTime = {1} ms", INT_TO_STRING(ParCmd.DelayTime));
        return CheckParameterValid;
    }

    // Check ParCmd.WaitForNrOfCmd valid ?
    if (ParCmd.WaitForNrOfCmd < 0) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.WaitForNrOfCmd = {1}", INT_TO_STRING(ParCmd.WaitForNrOfCmd));
        return CheckParameterValid;
    }

    // Check ParCmd.LifeSignTimeOut valid ?
    if (ParCmd.LifeSignTimeOut < 10) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.LifeSignTimeOut = {1} ms", INT_TO_STRING(ParCmd.LifeSignTimeOut));
        return CheckParameterValid;
    }

    // Check ParCmd.SyncDelay valid ?
    if (ParCmd.SyncDelay < 0) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SyncDelay = {1}", INT_TO_STRING(ParCmd.SyncDelay));
        return CheckParameterValid;
    }

    // Check ParCmd.SyncReaction valid ?
    if ((((ParCmd.SyncReaction != SyncReaction::NO_REACTION) && (ParCmd.SyncReaction != SyncReaction::NO_AUTOMATIC_DISABLE)) && (ParCmd.SyncReaction != SyncReaction::INTERRUPT_WHEN_SEQUENCE_IS_EMPTY)) && (ParCmd.SyncReaction != SyncReaction::IMMEDIATE_INTERRUPT)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.SyncReaction = {1}", SYNC_REACTION_TO_STRING(ParCmd.SyncReaction));
        return CheckParameterValid;
    }
    // Check ParCmd.DataInSync.ToolsInSync
    // -> no plausibility check for boolean
    // Check ParCmd.DataInSync.FramesInSync
    // -> no plausibility check for boolean
    // Check ParCmd.DataInSync.LoadsInSync
    // -> no plausibility check for boolean
    // Check ParCmd.DataInSync.WorkAreasInSync
    // -> no plausibility check for boolean
    // Check ParCmd.DataInSync.SoftwareLimitsInSync
    // -> no plausibility check for boolean
    // Check ParCmd.DataInSync.DefaultDynamicsInSync
    // -> no plausibility check for boolean
    // Check ParCmd.DataInSync.ReferenceDynamicsInSync
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.EnableSyncTool
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.EnableSyncFrame
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.EnableSyncLoad
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.EnableSyncWorkArea
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.EnableSyncSWLimits
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.EnableSyncDefaultDynamics
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.EnableSyncReferenceDynamics
    // -> no plausibility check for boolean
    // Check ParCmd.DataEnableSync.AllowDynamicBlending
    // -> no plausibility check for boolean
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_ExchangeConfigurationFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::ExchangeConfiguration;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.LogLevel = _parCmd.LogLevel;
    _command.CtrlByte = set_bit(_command.CtrlByte, 0, _parCmd.WaitAtBlendingZone);
    _command.CtrlByte = set_bit(_command.CtrlByte, 1, Enable);
    _command.CtrlByte = set_bit(_command.CtrlByte, 2, _parCmd.AllowSecSeqWhileSubprogram);
    _command.CtrlByte = set_bit(_command.CtrlByte, 3, _parCmd.AllowDynamicBlending);
    _command.DelayTime = _parCmd.DelayTime;
    _command.WaitForNrOfCmd = _parCmd.WaitForNrOfCmd;
    _command.LifeSignTimeOut = _parCmd.LifeSignTimeOut;
    _command.SyncDelay = _parCmd.SyncDelay;
    _command.SyncReaction = _parCmd.SyncReaction;
    _command.Reserve1 = 0;
    _command.DataInSync = _parCmd.DataInSync;
    _command.Reserve2 = 0;
    _command.DataEnableSync = _parCmd.DataEnableSync;
    _command.Reserve3 = 0;

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseEnableFB::CreateCommandPayload(AxesGroup);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LogLeve
        CreateCommandPayload.AddUsint(convert<USINT>(to_int(_command.LogLevel)));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.CtrlByte
        CreateCommandPayload.AddByte(_command.CtrlByte);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DelayTime
        CreateCommandPayload.AddUint(_command.DelayTime);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.WaitForNrOfCmd
        CreateCommandPayload.AddUint(_command.WaitForNrOfCmd);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.LifeSignTimeOut
        CreateCommandPayload.AddUint(_command.LifeSignTimeOut);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.SyncDelay
        CreateCommandPayload.AddUint(_command.SyncDelay);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.SyncReaction
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.SyncReaction));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.SyncReaction
        CreateCommandPayload.AddUsint(static_cast<USINT>(_command.Reserve1));
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DataInSync
        CreateCommandPayload.AddDataInSync(_command.DataInSync);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Reserve1
        CreateCommandPayload.AddByte(_command.Reserve2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.DataEnableSync
        CreateCommandPayload.AddDataEnableSync(_command.DataEnableSync);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.Reserve2
        CreateCommandPayload.AddByte(_command.Reserve3);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_ExchangeConfigurationFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LogLevel
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LogLevel = {1}", LOG_LEVEL_TO_STRING(_command.LogLevel));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for CtrlByte
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.CtrlByte = {1}", INT_TO_STRING(_command.CtrlByte));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DelayTime
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DelayTime = {1}", INT_TO_STRING(_command.DelayTime));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for WaitForNrOfCmd
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.WaitForNrOfCmd = {1}", INT_TO_STRING(_command.WaitForNrOfCmd));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LifeSignTimeOut
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.LifeSignTimeOut = {1}", INT_TO_STRING(_command.LifeSignTimeOut));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SyncDelay
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SyncDelay = {1}", INT_TO_STRING(_command.SyncDelay));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for SyncReaction
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.SyncReaction = {1}", SYNC_REACTION_TO_STRING(_command.SyncReaction));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Reserve1 = {1}", INT_TO_STRING(_command.Reserve1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DataInSync = {1}", DATA_IN_SYNC_TO_STRING(_command.DataInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve1
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Reserve2 = {1}", INT_TO_STRING(_command.Reserve2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataEnableSync
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.DataEnableSync = {1}", DATA_ENABLE_SYNC_TO_STRING(_command.DataEnableSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve2
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.Reserve3 = {1}", INT_TO_STRING(_command.Reserve3));
}

BOOL MC_ExchangeConfigurationFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ExchangeConfigurationFB");
    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_ExchangeConfigurationFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ExchangeConfigurationOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || true) {
        // Update command outputs
        OutCmd.LengthACR = _response.LengthACR;
        OutCmd.HighestToolIndex = _response.HighestToolIndex;
        OutCmd.HighestFrameIndex = _response.HighestFrameIndex;
        OutCmd.HighestLoadIndex = _response.HighestLoadIndex;
        OutCmd.HighestWorkAreaIndex = _response.HighestWorkAreaIndex;
        OutCmd.DataInSync = _response.DataInSync;
        OutCmd.ChangeIndexTool = _response.ChangeIndexTool;
        OutCmd.ChangeIndexFrame = _response.ChangeIndexFrame;
        OutCmd.ChangeIndexLoad = _response.ChangeIndexLoad;
        OutCmd.ChangeIndexWorkArea = _response.ChangeIndexWorkArea;
        OutCmd.RAWorkingHours = _response.RAWorkingHours;
        OutCmd.BrakeTestRequired = bit(_response.StatusByte, 0);
        OutCmd.StepModeExactStopActive = bit(_response.StatusByte, 1);
        OutCmd.StepModeBlendingActive = bit(_response.StatusByte, 2);
        OutCmd.PathAccuracyMode = bit(_response.StatusByte, 3);
        OutCmd.AvoidSingularity = bit(_response.StatusByte, 4);
        OutCmd.CollisionDetectionEnabled = bit(_response.StatusByte, 5);
        OutCmd.AcceleratingSupported = bit(_response.StatusByte, 6);
        OutCmd.DecceleratingSupported = bit(_response.StatusByte, 7);
        OutCmd.ConstantVelocitySupported = _response.ConstantVelocitySupported;
        OutCmd.SafeReferencingRequired = _response.SafeReferencingRequired;
        OutCmd.SafeReferencingRequiredSoon = _response.SafeReferencingRequiredSoon;
        OutCmd.RCWorkingHours = _response.RCWorkingHours;
    }

    OutCmd.NumberOfServerLogs = _response.NumberOfServerLogs;
}

DINT MC_ExchangeConfigurationFB::OnExecCancel(::srci::AxesGroup& AxesGroup) {
    DINT OnExecCancel = 0;
    // internal return value
    DINT _retVal = 0;
    OnExecCancel = RobotLibraryConstants::RUNNING;

    switch (_stepCancel) {

        case 0: {
            Busy = true;

            // Create log entry
            this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Execution of {1} cancelled", MyType());

            // try to remove cmd
            _retVal = AxesGroup.Acyclic.ActiveCommandRegister.RemoveCmd(_uniqueID);

            // check result of removement
            if (_retVal == RobotLibraryConstants::OK) {
                // Reset step counter
                _stepCancel = 0;
                // finished okay
                OnExecCancel = RobotLibraryConstants::OK;

                // Create log entry
                this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "{1} successfully removed from ACR", MyType());
            } else {
                // set timeout
                SetTimeout(_timeoutCancel, &_timerCancel);
                // inc step counter
                _stepCancel = static_cast<DINT>(LINT(_stepCancel) + 1);

                // Create log entry
                this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "{1} was not removed from ACR because execution was already in progress", MyType());
            }
            break;
        }

        case 1: {
            OnExecCancel = this->OnExecErrorClear(AxesGroup);

            if (OnExecCancel == RobotLibraryConstants::OK) {
                // Reset busy flag
                Busy = false;
                // Reset step counter
                _stepCancel = 0;
                // finished okay
                OnExecCancel = RobotLibraryConstants::OK;
            }
            break;
        }
        default: {
            // invalid step
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP), true);
            break;
        }
    }

    // reset step counter
    if (OnExecCancel != RobotLibraryConstants::RUNNING) {
        // Reset FB variables
        this->Reset();
        // Reset step counter
        _stepCancel = 0;
    }
    return OnExecCancel;
}

DINT MC_ExchangeConfigurationFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
    DINT OnExecErrorClear = 0;
    OnExecErrorClear = RobotLibraryConstants::RUNNING;

    switch (_stepClearError) {

        case 0: {
            Busy = true;
            // trigger parameter update to disable FB
            _parameterUpdateInternal = true;
            // call Check Parameter changed method to trigger the parameter update to disable the function
            this->CheckParameterChanged(AxesGroup);
            // set timeout
            SetTimeout(_timeoutClearError, &_timerClearError);
            // inc step counter
            _stepClearError = static_cast<DINT>(LINT(_stepClearError) + 1);
            break;
        }

        case 1: {
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;
                // reset step counter
                _stepClearError = 0;
                // finished
                OnExecErrorClear = RobotLibraryConstants::OK;
            } else {
                // timeout exceeded ?
                if (CheckTimeout(&_timerClearError) == RobotLibraryConstants::OK) {
                    OnExecErrorClear = RobotLibraryConstants::HAS_ERROR;
                }
            }
            break;
        }
        default: {
            // invalid step
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP), true);
            break;
        }
    }

    // reset step counter
    if (OnExecErrorClear != RobotLibraryConstants::RUNNING) {
        // Reset
        this->Reset();
        // reset step counter
        _stepClearError = 0;
    }
    return OnExecErrorClear;
}

DINT MC_ExchangeConfigurationFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    RobotLibraryBaseEnableFB::OnExecRun(AxesGroup);

    switch (_stepCmd) {

        case 0: {
            if (_enable_R.Q && (!Error)) {
                // reset the rising edge
                _enable_R();

                // Check function is supported and parameter are valid ?
                if (Both{this->CheckFunctionSupported(AxesGroup), this->CheckParameterValid(AxesGroup)}.all()) {
                    // Reset all internal flags
                    this->Reset();
                    // set busy flag
                    Busy = true;
                    // Reset command outputs
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ExchangeConfigurationOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // init parameter sequence
                    _command.ParSeq = 1;
                    // create command data
                    CommandData = this->CreateCommandPayload(AxesGroup);
                    // Add command to active command register
                    _uniqueID = AxesGroup.Acyclic.ActiveCommandRegister.AddCmd(this);
                    // set timeout
                    SetTimeout(_timeoutCmd, &_timerCmd);
                    // inc step counter
                    _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                }
            }
            break;
        }

        case 1: {
            if (_responseReceived) {
                // reset response received flag
                _responseReceived = false;
                // update state flags
                this->OnUpdateStateFlags(_response.State);
                // update state flags
                this->OnApplyOutCmd(_response.State);
            }

            // do not abort directly, so that the ParSeq update can be send
            if (_enable_F.Q) {
                // Reset Enabled Flag
                Enabled = false;
                // Set Busy flag
                Busy = true;
                // trigger parameter update to disable FB
                _parameterUpdateInternal = true;
                // reset the falling edge
                _enable_F();
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            }
            break;
        }

        case 2: {
            if ((_responseReceived || (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK)) || ((!AxesGroup.State.Initialized) && (!AxesGroup.State.Synchronized))) {
                this->Reset();
            }
            break;
        }
        default: {
            // invalid step
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP), true);
            break;
        }
    }

    // Reset FB
    if (_enable_R.Q || _enable_F.Q) {
        this->Reset();
    }
    return OnExecRun;
}

void MC_ExchangeConfigurationFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags

    // Update Enabled flag
    Enabled = _response.Enabled || (State == CmdMessageState::ACTIVE);  // {warning 'ToDo: Stäubli send Enabled = FALSE instead of true'}

    switch (State) {

        // No operation or process is active
        case CmdMessageState::EMPTY: {
            break;
        }
        // Created but not yet started
        case CmdMessageState::CREATED: {
            break;
        }
        // Buffered and awaiting execution
        case CmdMessageState::BUFFERED: {
            CommandBuffered = true;
            ParameterAccepted = true;
            break;
        }
        // Buffered in planner for future execution
        case CmdMessageState::BUFFERED_IN_PLANNER: {
            CommandBuffered = true;
            ParameterAccepted = true;
            break;
        }
        // Currently active and in progress
        case CmdMessageState::ACTIVE: {
            break;
        }
        // Interrupted and awaiting continuation
        case CmdMessageState::INTERRUPTED: {
            break;
        }
        // Requested for abort
        case CmdMessageState::ABORT_REQUEST: {
            break;
        }
        // Successfully completed
        case CmdMessageState::DONE: {
            Busy = false;
            break;
        }
        // Aborted before completion
        case CmdMessageState::ABORTED: {
            Busy = false;
            break;
        }
        // Encountered an error during execution
        case CmdMessageState::ERROR: {
            Error = true;
            Busy = false;
            // error response without payload
            Enabled = false;
            break;
        }
        default: {
            break;
        }
    }

    // parameters acknowledged by the RC also while the function is ACTIVE
    // (response ParSeq = command ParSeq, ParSeq is 4 bit in the telegram)
    if ((State == CmdMessageState::ACTIVE) && (imod(_response.ParSeq, 16) == imod(_command.ParSeq, 16))) {
        ParameterAccepted = true;
    }
}

DINT MC_ExchangeConfigurationFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseEnableFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(ExchangeConfigurationRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Enabled
        _response.Enabled = ResponseData.GetBool();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Reserve1
        _response.Reserve1 = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.LengthACR
        _response.LengthACR = ResponseData.GetUint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.HighestToolIndex
        _response.HighestToolIndex = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.HighestFrameIndex
        _response.HighestFrameIndex = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.HighestLoadIndex
        _response.HighestLoadIndex = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.HighestWorkAreaIndex
        _response.HighestWorkAreaIndex = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.DataInSync
        _response.DataInSync = ResponseData.GetDataInSync();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.Reserve2
        _response.Reserve2 = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.ChangeIndexTool
        _response.ChangeIndexTool = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.ChangeIndexFrame
        _response.ChangeIndexFrame = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.ChangeIndexLoad
        _response.ChangeIndexLoad = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.ChangeIndexWorkArea
        _response.ChangeIndexWorkArea = ResponseData.GetUsint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.RAWorkingHours
        _response.RAWorkingHours = ResponseData.GetUdint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.StatusByte
        _response.StatusByte = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.ConstantVelocitySupported
        _response.StatusByte2 = ResponseData.GetByte();  // byte 23 is a bit field
        _response.ConstantVelocitySupported = bit(_response.StatusByte2, 0);
        _response.SafeReferencingRequired = bit(_response.StatusByte2, 1);
        _response.SafeReferencingRequiredSoon = bit(_response.StatusByte2, 2);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get Response.RCWorkingHours
        _response.RCWorkingHours = ResponseData.GetUdint();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    if (ResponseData.IsPayloadRemaining()) {
        _response.NumberOfServerLogs = ResponseData.GetUint();
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_ExchangeConfigurationFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Enabled
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Enabled = {1}", BOOL_TO_STRING(_response.Enabled));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve1
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Reserve1 = {1}", INT_TO_STRING(_response.Reserve1));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for LengthACR
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.LengthACR = {1}", INT_TO_STRING(_response.LengthACR));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for HighestToolIndex
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.HighestToolIndex = {1}", INT_TO_STRING(_response.HighestToolIndex));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for HighestFrameIndex
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.HighestFrameIndex = {1}", INT_TO_STRING(_response.HighestFrameIndex));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for HighestLoadIndex
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.HighestLoadIndex = {1}", INT_TO_STRING(_response.HighestLoadIndex));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for HighestWorkAreaIndex
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.HighestWorkAreaIndex = {1}", INT_TO_STRING(_response.HighestWorkAreaIndex));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync.ToolsInSync
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataInSync.ToolsInSync = {1}", BOOL_TO_STRING(_response.DataInSync.ToolsInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync.FramesInSync
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataInSync.FramesInSync = {1}", BOOL_TO_STRING(_response.DataInSync.FramesInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync.LoadsInSync
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataInSync.LoadsInSync = {1}", BOOL_TO_STRING(_response.DataInSync.LoadsInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync.WorkAreasInSync
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataInSync.WorkAreasInSync = {1}", BOOL_TO_STRING(_response.DataInSync.WorkAreasInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync.SoftwareLimitsInSync
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataInSync.SoftwareLimitsInSync = {1}", BOOL_TO_STRING(_response.DataInSync.SoftwareLimitsInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync.DefaultDynamicsInSync
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataInSync.DefaultDynamicsInSync = {1}", BOOL_TO_STRING(_response.DataInSync.DefaultDynamicsInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for DataInSync.ReferenceDynamicsInSync
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.DataInSync.ReferenceDynamicsInSync = {1}", BOOL_TO_STRING(_response.DataInSync.ReferenceDynamicsInSync));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for Reserve2
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.Reserve2 = {1}", INT_TO_STRING(_response.Reserve2));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ChangeIndexTool
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ChangeIndexTool = {1}", INT_TO_STRING(_response.ChangeIndexTool));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ChangeIndexFrame
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ChangeIndexFrame = {1}", INT_TO_STRING(_response.ChangeIndexFrame));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ChangeIndexLoad
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ChangeIndexLoad = {1}", INT_TO_STRING(_response.ChangeIndexLoad));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ChangeIndexWorkArea
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ChangeIndexWorkArea = {1}", INT_TO_STRING(_response.ChangeIndexWorkArea));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RAWorkingHours
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RAWorkingHours = {1}", INT_TO_STRING(_response.RAWorkingHours));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for StatusByte
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.StatusByte = {1}", BYTE_TO_STRING_BIN(_response.StatusByte));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ConstantVelocitySupported
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ConstantVelocitySupported = {1}", BOOL_TO_STRING(_response.ConstantVelocitySupported));
    // log entries for SafeReferencingRequired / SafeReferencingRequiredSoon (byte 23)
    this->CreateLogMessagePara2(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.SafeReferencingRequired = {1}, SafeReferencingRequiredSoon = {2}", BOOL_TO_STRING(_response.SafeReferencingRequired), BOOL_TO_STRING(_response.SafeReferencingRequiredSoon));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RCWorkingHours
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RCWorkingHours = {1}", INT_TO_STRING(_response.RCWorkingHours));
}

DINT MC_ExchangeConfigurationFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseEnableFB::Reset();

    Busy = false;
    CommandBuffered = false;
    ParameterAccepted = false;
    return Reset;
}

}  // namespace srci
