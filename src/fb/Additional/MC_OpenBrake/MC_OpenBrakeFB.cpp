// SRCI Robot Library - C++ client: MC_OpenBrakeFB (ST source: POUs/Additional/MC_OpenBrake/MC_OpenBrakeFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_OpenBrake/MC_OpenBrakeFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"

namespace srci {

void MC_OpenBrakeFB::operator()() {
    RobotLibraryBaseEnableFB::operator()();
}

BOOL MC_OpenBrakeFB::CheckAddParameter(UDINT PayloadPtr) {
    BOOL CheckAddParameter = false;
    // Payload as byte array
    ARRAY<1, 7, BYTE> Payload = ARRAY<1, 7, BYTE>();
    // Null Byte array
    ARRAY<1, 7, BYTE> Null = ARRAY<1, 7, BYTE>();
    // Data length to compare
    UDINT DataLen = 0;
    // Payload pointer must be decreased by one byte, because ADR(Payload) is already one byte !
    PayloadPtr = static_cast<UDINT>(LIMIT<LINT>(0, LINT(PayloadPtr) - 1, LINT(UDINT(sizeof(ARRAY<1, 7, BYTE>))) - 1));
    // Convert command struct to payload array
    SysDepMemCpy(adr(&Payload), adr(&_command), UDINT(sizeof(OpenBrakeSendData)));
    // Calculate the data length to compare - at least one byte must be compared !
    DataLen = static_cast<UDINT>(LIMIT<LINT>(1, LINT(UDINT(sizeof(ARRAY<1, 7, BYTE>))) - LINT(PayloadPtr), UDINT(sizeof(ARRAY<1, 7, BYTE>))));
    // Compare Payload-Array with Null-Byte-Array
    CheckAddParameter = SysDepMemCmp(adr(&Payload) + PayloadPtr, adr(&Null), DataLen) != RobotLibraryConstants::OK;
    return CheckAddParameter;
}

BOOL MC_OpenBrakeFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.OpenBrake;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseEnableFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_OpenBrakeFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(OpenBrakeParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(OpenBrakeParCmd))) != RobotLibraryConstants::OK;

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

BOOL MC_OpenBrakeFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;

    // Check ParCmd.ParCmd.RobotAxesBrakeRelease.AxisJ1 valid ?
    if (ParCmd.RobotAxesBrakeRelease.AxisJ1 && (!AxesGroup.State.RobotData.AxisJointUsed.J1)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RobotAxesBrakeRelease.AxisJ1 = {1}", BOOL_TO_STRING(ParCmd.RobotAxesBrakeRelease.AxisJ1));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.RobotAxesBrakeRelease.AxisJ2 valid ?
    if (ParCmd.RobotAxesBrakeRelease.AxisJ2 && (!AxesGroup.State.RobotData.AxisJointUsed.J2)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RobotAxesBrakeRelease.AxisJ2 = {1}", BOOL_TO_STRING(ParCmd.RobotAxesBrakeRelease.AxisJ2));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.RobotAxesBrakeRelease.AxisJ3 valid ?
    if (ParCmd.RobotAxesBrakeRelease.AxisJ3 && (!AxesGroup.State.RobotData.AxisJointUsed.J3)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RobotAxesBrakeRelease.AxisJ3 = {1}", BOOL_TO_STRING(ParCmd.RobotAxesBrakeRelease.AxisJ3));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.RobotAxesBrakeRelease.AxisJ4 valid ?
    if (ParCmd.RobotAxesBrakeRelease.AxisJ4 && (!AxesGroup.State.RobotData.AxisJointUsed.J4)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RobotAxesBrakeRelease.AxisJ4 = {1}", BOOL_TO_STRING(ParCmd.RobotAxesBrakeRelease.AxisJ4));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.RobotAxesBrakeRelease.AxisJ5 valid ?
    if (ParCmd.RobotAxesBrakeRelease.AxisJ5 && (!AxesGroup.State.RobotData.AxisJointUsed.J5)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RobotAxesBrakeRelease.AxisJ5 = {1}", BOOL_TO_STRING(ParCmd.RobotAxesBrakeRelease.AxisJ5));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.RobotAxesBrakeRelease.AxisJ6 valid ?
    if (ParCmd.RobotAxesBrakeRelease.AxisJ6 && (!AxesGroup.State.RobotData.AxisJointUsed.J6)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.RobotAxesBrakeRelease.AxisJ6 = {1}", BOOL_TO_STRING(ParCmd.RobotAxesBrakeRelease.AxisJ6));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.ExternalAxesBrakeRelease.AxisE1 valid ?
    if (ParCmd.ExternalAxesBrakeRelease.AxisE1 && (!AxesGroup.State.RobotData.AxisExternalUsed.E1)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExternalAxesBrakeRelease.AxisE1 = {1}", BOOL_TO_STRING(ParCmd.ExternalAxesBrakeRelease.AxisE1));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.ExternalAxesBrakeRelease.AxisE2 valid ?
    if (ParCmd.ExternalAxesBrakeRelease.AxisE2 && (!AxesGroup.State.RobotData.AxisExternalUsed.E2)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExternalAxesBrakeRelease.AxisE2 = {1}", BOOL_TO_STRING(ParCmd.ExternalAxesBrakeRelease.AxisE2));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.ExternalAxesBrakeRelease.AxisE3 valid ?
    if (ParCmd.ExternalAxesBrakeRelease.AxisE3 && (!AxesGroup.State.RobotData.AxisExternalUsed.E3)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExternalAxesBrakeRelease.AxisE3 = {1}", BOOL_TO_STRING(ParCmd.ExternalAxesBrakeRelease.AxisE3));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.ExternalAxesBrakeRelease.AxisE4 valid ?
    if (ParCmd.ExternalAxesBrakeRelease.AxisE4 && (!AxesGroup.State.RobotData.AxisExternalUsed.E4)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExternalAxesBrakeRelease.AxisE4 = {1}", BOOL_TO_STRING(ParCmd.ExternalAxesBrakeRelease.AxisE4));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.ExternalAxesBrakeRelease.AxisE5 valid ?
    if (ParCmd.ExternalAxesBrakeRelease.AxisE5 && (!AxesGroup.State.RobotData.AxisExternalUsed.E5)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExternalAxesBrakeRelease.AxisE5 = {1}", BOOL_TO_STRING(ParCmd.ExternalAxesBrakeRelease.AxisE5));
        return CheckParameterValid;
    }

    // Check ParCmd.ParCmd.ExternalAxesBrakeRelease.AxisE6 valid ?
    if (ParCmd.ExternalAxesBrakeRelease.AxisE6 && (!AxesGroup.State.RobotData.AxisExternalUsed.E6)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ExternalAxesBrakeRelease.AxisE6 = {1}", BOOL_TO_STRING(ParCmd.ExternalAxesBrakeRelease.AxisE6));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

RobotLibraryCommandDataFB MC_OpenBrakeFB::CreateCommandPayload(::srci::AxesGroup& AxesGroup) {
    RobotLibraryCommandDataFB CreateCommandPayload = RobotLibraryCommandDataFB();
    // Parameter count
    DINT _parameterCnt = 0;
    // set command parameter
    _command.CmdTyp = CmdType::OpenBrake;
    _command.ExecMode = ExecMode;
    _command.ParSeq = _command.ParSeq;
    _command.Priority = Priority;
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 0, _parCmd.RobotAxesBrakeRelease.Bit00);
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 1, _parCmd.RobotAxesBrakeRelease.AxisJ1);
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 2, _parCmd.RobotAxesBrakeRelease.AxisJ2);
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 3, _parCmd.RobotAxesBrakeRelease.AxisJ3);
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 4, _parCmd.RobotAxesBrakeRelease.AxisJ4);
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 5, _parCmd.RobotAxesBrakeRelease.AxisJ5);
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 6, _parCmd.RobotAxesBrakeRelease.AxisJ6);
    _command.RobotAxesBrakeRelease = set_bit(_command.RobotAxesBrakeRelease, 7, _parCmd.RobotAxesBrakeRelease.Bit07);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 0, _parCmd.ExternalAxesBrakeRelease.Bit00);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 1, _parCmd.ExternalAxesBrakeRelease.AxisE1);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 2, _parCmd.ExternalAxesBrakeRelease.AxisE2);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 3, _parCmd.ExternalAxesBrakeRelease.AxisE3);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 4, _parCmd.ExternalAxesBrakeRelease.AxisE4);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 5, _parCmd.ExternalAxesBrakeRelease.AxisE5);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 6, _parCmd.ExternalAxesBrakeRelease.AxisE6);
    _command.ExternalAxesBrakeRelease = set_bit(_command.ExternalAxesBrakeRelease, 7, _parCmd.ExternalAxesBrakeRelease.Bit07);

    // copy command data to header
    _cmdHeader = _command;
    // call base implementation to copy header to payload buffer
    CreateCommandPayload = RobotLibraryBaseEnableFB::CreateCommandPayload(AxesGroup);
    // byte 4 Enable (spec table of OpenBrake)
    CreateCommandPayload.AddBool(Enable);
    _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.RobotAxesBrakeRelease
        CreateCommandPayload.AddByte(_command.RobotAxesBrakeRelease);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check parameter must be added ?
    if (this->CheckAddParameter(CreateCommandPayload.PayloadPtr)) {
        // add command.ExternalAxesBrakeRelease
        CreateCommandPayload.AddByte(_command.ExternalAxesBrakeRelease);
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->CreateCommandPayloadLog(AxesGroup, _parameterCnt);
    return CreateCommandPayload;
}

void MC_OpenBrakeFB::CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Create command payload with {1} parameter(s) :", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RobotAxesBrakeRelease
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.RobotAxesBrakeRelease = {1}", BYTE_TO_STRING_BIN(_command.RobotAxesBrakeRelease));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ExternalAxesBrakeRelease
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Command.ExternalAxesBrakeRelease = {1}", BYTE_TO_STRING_BIN(_command.ExternalAxesBrakeRelease));
}

BOOL MC_OpenBrakeFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_OpenBrakeFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_OpenBrakeFB::OnApplyOutCmd(CmdMessageState State) {
    if (State == CmdMessageState::EMPTY) {
        // Reset command outputs
        SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(OpenBrakeOutCmd)));
    }

    if ((State == CmdMessageState::ACTIVE) || (State == CmdMessageState::DONE)) {
        // Update results
        OutCmd.Enabled = bit(_response.Enabled, 0);
        OutCmd.RobotAxesBrakeReleased.Bit00 = bit(_response.RobotAxesBrakeReleased, 0);
        OutCmd.RobotAxesBrakeReleased.AxisJ1 = bit(_response.RobotAxesBrakeReleased, 1);
        OutCmd.RobotAxesBrakeReleased.AxisJ2 = bit(_response.RobotAxesBrakeReleased, 2);
        OutCmd.RobotAxesBrakeReleased.AxisJ3 = bit(_response.RobotAxesBrakeReleased, 3);
        OutCmd.RobotAxesBrakeReleased.AxisJ4 = bit(_response.RobotAxesBrakeReleased, 4);
        OutCmd.RobotAxesBrakeReleased.AxisJ5 = bit(_response.RobotAxesBrakeReleased, 5);
        OutCmd.RobotAxesBrakeReleased.AxisJ6 = bit(_response.RobotAxesBrakeReleased, 6);
        OutCmd.RobotAxesBrakeReleased.Bit07 = bit(_response.RobotAxesBrakeReleased, 7);
        OutCmd.ExternalAxesBrakeReleased.Bit00 = bit(_response.ExternalAxesBrakeReleased, 0);
        OutCmd.ExternalAxesBrakeReleased.AxisE1 = bit(_response.ExternalAxesBrakeReleased, 1);
        OutCmd.ExternalAxesBrakeReleased.AxisE2 = bit(_response.ExternalAxesBrakeReleased, 2);
        OutCmd.ExternalAxesBrakeReleased.AxisE3 = bit(_response.ExternalAxesBrakeReleased, 3);
        OutCmd.ExternalAxesBrakeReleased.AxisE4 = bit(_response.ExternalAxesBrakeReleased, 4);
        OutCmd.ExternalAxesBrakeReleased.AxisE5 = bit(_response.ExternalAxesBrakeReleased, 5);
        OutCmd.ExternalAxesBrakeReleased.AxisE6 = bit(_response.ExternalAxesBrakeReleased, 6);
        OutCmd.ExternalAxesBrakeReleased.Bit07 = bit(_response.ExternalAxesBrakeReleased, 7);
    }

    // output Enabled of the enable block
    Enabled = OutCmd.Enabled;
}

DINT MC_OpenBrakeFB::OnExecCancel(::srci::AxesGroup& AxesGroup) {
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

DINT MC_OpenBrakeFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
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

DINT MC_OpenBrakeFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(OpenBrakeOutCmd)));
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

        // Wait for response received or timeout or not Initialized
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

void MC_OpenBrakeFB::OnUpdateStateFlags(CmdMessageState State) {
    // Reset State flags

    // Update Enable flag
    // Enabled: see OnApplyOutCmd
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

DINT MC_OpenBrakeFB::ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) {
    DINT ParseResponsePayload = 0;
    // Parameter count
    DINT _parameterCnt = 0;
    // call base implementation to parse the header from payload buffer
    ResponseData.PayloadPtr = RobotLibraryBaseEnableFB::ParseResponsePayload(ResponseData, Timestamp);

    // missing (trailing zero) bytes of the payload are 0, no values of the previous response
    SysDepMemSet(adr(&_response), 0, UDINT(sizeof(OpenBrakeRecvData)));

    // copy parsed header to response
    _response.ParSeq = _rspHeader.ParSeq;
    _response.State = _rspHeader.State;
    _response.AlarmMessageSeverity = _rspHeader.AlarmMessageSeverity;
    _response.AlarmMessageCode = _rspHeader.AlarmMessageCode;

    // byte 4 Enabled
    if (ResponseData.IsPayloadRemaining()) {
        _response.Enabled = ResponseData.GetByte();
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get RobotAxesStatus
        _response.RobotAxesBrakeReleased = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Check payload remaining ?
    if (ResponseData.IsPayloadRemaining()) {
        // Get ExternalAxesStatus
        _response.ExternalAxesBrakeReleased = ResponseData.GetByte();
        // inc parameter counter
        _parameterCnt = static_cast<DINT>(LINT(_parameterCnt) + 1);
    }

    // Create logging
    this->ParseResponsePayloadLog(ResponseData, Timestamp, _parameterCnt);
    return ParseResponsePayload;
}

void MC_OpenBrakeFB::ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt) {
    // Create log entry for Parameter start
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "{1} parameter(s) to parse from the response data:", INT_TO_STRING(ParameterCnt));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for RobotAxesBrakeReleased
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.RobotAxesBrakeReleased = {1}", BYTE_TO_STRING_BIN(_response.RobotAxesBrakeReleased));

    // Return if no parameter is remaining...
    if (ParameterCnt == 0) {
        return;
    }
    // dec remaining parameter(s)
    ParameterCnt = static_cast<DINT>(LINT(ParameterCnt) - 1);
    // Create log entry for ExternalAxesBrakeReleased
    this->CreateLogMessagePara1(Timestamp, MessageType::CMD, Severity::DEBUG, 0, "Response.ExternalAxesBrakeReleased = {1}", BYTE_TO_STRING_BIN(_response.ExternalAxesBrakeReleased));
}

DINT MC_OpenBrakeFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseEnableFB::Reset();

    Busy = false;
    CommandBuffered = false;
    ParameterAccepted = false;
    return Reset;
}

}  // namespace srci
