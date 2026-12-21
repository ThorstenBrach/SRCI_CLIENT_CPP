// SRCI Robot Library - C++ client: MC_ReadCallSubprogramCyclicFB (ST source: POUs/Additional/MC_ReadCallSubprogramCyclic/MC_ReadCallSubprogramCyclicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_ReadCallSubprogramCyclic/MC_ReadCallSubprogramCyclicFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"

namespace srci {

void MC_ReadCallSubprogramCyclicFB::operator()() {
    RobotLibraryBaseEnableFB::operator()();
}

BOOL MC_ReadCallSubprogramCyclicFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.ReadCallSubprogramCyclic;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseEnableFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_ReadCallSubprogramCyclicFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(ReadCallSubprogramCyclicParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmd), UDINT(sizeof(ReadCallSubprogramCyclicParCmd))) != RobotLibraryConstants::OK;

    // check parameter valid ?
    _parameterValid = this->CheckParameterValid(AxesGroup);

    if ((_parameterChanged && _parameterValid) || _parameterUpdateInternal) {
        // Create log entry for parameter changed event
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "NotifyParameterChanged Event {1}", "");

        // reset internal flag for send parameter update
        _parameterUpdateInternal = false;
        // Set busy flag
        Busy = true;
        // reset enable flag
        Enabled = false;
        // update internal copy of parameters
        _parCmd = ParCmd;
        // Create logging
        this->CreateCommandParameterLog(AxesGroup);
    }
    return CheckParameterChanged;
}

BOOL MC_ReadCallSubprogramCyclicFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;
    return CheckParameterValid;
}

void MC_ReadCallSubprogramCyclicFB::CreateCommandParameterLog(::srci::AxesGroup& AxesGroup) {
}

BOOL MC_ReadCallSubprogramCyclicFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ReadCallSubprogramCyclicFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

DINT MC_ReadCallSubprogramCyclicFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
    DINT OnExecErrorClear = 0;
    // Overwrite base implementation, because FB does not send telegrams via ACR
    OnExecErrorClear = this->Reset();
    return OnExecErrorClear;
}

DINT MC_ReadCallSubprogramCyclicFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadCallSubprogramCyclicOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // Create logging
                    this->CreateCommandParameterLog(AxesGroup);
                    // set timeout
                    SetTimeout(_timeoutCmd, &_timerCmd);
                    // inc step counter
                    _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                }
            }
            break;
        }

        case 1: {
            if (AxesGroup.CyclicOptional.RobToPlc.SubProgramData.Active) {
                // busy
                Busy = false;
                // reset busy flag
                Enabled = true;
                // Reset command outputs
                SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadCallSubprogramCyclicOutCmd)));
                // update command outputs
                OutCmd.Data = AxesGroup.CyclicOptional.RobToPlc.SubProgramData.Data;
            }

            if (_enable_F.Q) {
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
            if (!Enable) {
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

DINT MC_ReadCallSubprogramCyclicFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseEnableFB::Reset();

    // Reset command outputs
    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadCallSubprogramCyclicOutCmd)));
    return Reset;
}

}  // namespace srci
