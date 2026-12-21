// SRCI Robot Library - C++ client: MC_WriteCallSubprogramCyclicFB (ST source: POUs/Additional/MC_WriteCallSubprogramCyclic/MC_WriteCallSubprogramCyclicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_WriteCallSubprogramCyclic/MC_WriteCallSubprogramCyclicFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

void MC_WriteCallSubprogramCyclicFB::operator()() {
    RobotLibraryBaseEnableFB::operator()();
}

BOOL MC_WriteCallSubprogramCyclicFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.WriteCallSubprogramCyclic;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseEnableFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_WriteCallSubprogramCyclicFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_WriteCallSubprogramCyclicFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

DINT MC_WriteCallSubprogramCyclicFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
    DINT OnExecErrorClear = 0;
    // Overwrite base implementation, because FB does not send telegrams via ACR
    OnExecErrorClear = this->Reset();
    return OnExecErrorClear;
}

DINT MC_WriteCallSubprogramCyclicFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // call base implementation
    RobotLibraryBaseEnableFB::OnExecRun(AxesGroup);

    // configures the optional cyclic data area of the message frame (applied with the next initialization)
    AxesGroup.Parameter.Plc.OptionalCyclic.UseCallSubprogram = Enable;

    // step chain like MC_ReadCallSubprogramCyclicFB (spec 6.5.19): the function must be
    // supported, "Enabled" while the cyclic area is active and "Data" is written only while enabled
    switch (_stepCmd) {

        case 0: {
            if (_enable_R.Q && (!Error)) {
                // reset the rising edge
                _enable_R();
                // Check function is supported ?
                if (this->CheckFunctionSupported(AxesGroup)) {
                    // Reset all internal flags
                    this->Reset();
                    // set busy flag
                    Busy = true;
                    // inc step counter
                    _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                }
            }
            break;
        }

        case 1: {
            if (AxesGroup.CyclicOptional.PlcToRob.SubProgramData.Active) {
                Busy = false;
                Enabled = true;
                // write the data to the RC
                AxesGroup.CyclicOptional.PlcToRob.SubProgramData.Data = ParCmd.Data;
            }

            if (_enable_F.Q) {
                // reset the falling edge
                _enable_F();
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

}  // namespace srci
