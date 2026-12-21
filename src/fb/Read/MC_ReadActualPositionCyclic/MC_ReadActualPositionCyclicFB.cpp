// SRCI Robot Library - C++ client: MC_ReadActualPositionCyclicFB (ST source: POUs/Read/MC_ReadActualPositionCyclic/MC_ReadActualPositionCyclicFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Read/MC_ReadActualPositionCyclic/MC_ReadActualPositionCyclicFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"
#include "srci/functions/Common/SetTimeout.hpp"

namespace srci {

void MC_ReadActualPositionCyclicFB::operator()() {
    RobotLibraryBaseEnableFB::operator()();
}

BOOL MC_ReadActualPositionCyclicFB::CheckFunctionSupported(::srci::AxesGroup& AxesGroup) {
    BOOL CheckFunctionSupported = false;
    CheckFunctionSupported = AxesGroup.State.RobotData.RCSupportedFunctions.ReadActualPositionCyclic;

    if (!CheckFunctionSupported) {
        // call base implementation for set error and create log entry
        RobotLibraryBaseEnableFB::CheckFunctionSupported(AxesGroup);
    }
    return CheckFunctionSupported;
}

BOOL MC_ReadActualPositionCyclicFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // Check ParCmd Size is > 0, because MemCmp does not work correctly with size = 0
    if ((UDINT(sizeof(ReadActualPositionCyclicParCmd)) == 0U) || (_stepCmd == 0)) {
        return CheckParameterChanged;
    }

    // compare memory
    _parameterChanged = SysDepMemCmp(adr(&ParCmd), adr(&_parCmdInput), UDINT(sizeof(ReadActualPositionCyclicParCmd))) != RobotLibraryConstants::OK;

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
        // the extended position cannot be read without the position -> the position is read
        // as well (spec 6.1.6.2; InfoID 16#6002 / 16#6003 as for the RobotTask, table 7-4 has no WarningID)
        _parCmdInput = ParCmd;
        if (_parCmd.ReadCartesianPositionExt && (!_parCmd.ReadCartesianPosition)) {
            _parCmd.ReadCartesianPosition = true;
            this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_RECV_EXT_CART_POS_NOT_USABLE_WITH_RECV_CART_POS), true);
        }
        if (_parCmd.ReadJointPositionExt && (!_parCmd.ReadJointPosition)) {
            _parCmd.ReadJointPosition = true;
            this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_RECV_EXT_JOINT_POS_NOT_USABLE_WITH_RECV_JOINT_POS), true);
        }
        // update tool number
        AxesGroup.Cyclic.PlcToRob.ToolNo = _parCmd.ToolNo;
        // update frame number
        AxesGroup.Cyclic.PlcToRob.FrameNo = _parCmd.FrameNo;
        // Create logging
        this->CreateCommandParameterLog(AxesGroup);
    }
    return CheckParameterChanged;
}

BOOL MC_ReadActualPositionCyclicFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    CheckParameterValid = true;

    // Check ParCmd.ReadCartesianPosition valid ?
    if (ParCmd.ReadCartesianPosition && (!AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReadCartesianPosition = {1} but CyclicOptional.RobToPlc.CartesianPosition = FALSE", BOOL_TO_STRING(ParCmd.ReadCartesianPosition));
        return CheckParameterValid;
    }

    // Check ParCmd.ReadCartesianPositionExt valid ?
    if (ParCmd.ReadCartesianPositionExt && (!AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.Active)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReadCartesianPositionExt = {1} but CyclicOptional.RobToPlc.CartesianPositionExt = FALSE", BOOL_TO_STRING(ParCmd.ReadCartesianPositionExt));
        return CheckParameterValid;
    }

    // Check ParCmd.ToolNo valid ?
    // not limited by the PLC arrays (ToolNo available on the RC)
    if (((ParCmd.ToolNo < -1) || (ParCmd.ToolNo > 254)) || (ParCmd.ToolNo > AxesGroup.State.ConfigurationData.HighestToolIndex)) {
        // Parameter not valid
        CheckParameterValid = false;

        // Check ToolNo available on RC ?
        // outside -1..254 is a range error
        if ((ParCmd.ToolNo > AxesGroup.State.ConfigurationData.HighestToolIndex) && (ParCmd.ToolNo <= 254)) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TOOLNO_UNAVAILABLE), true);
        } else {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TOOLNO_RANGE), true);
        }

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ToolNo = {1}", INT_TO_STRING(ParCmd.ToolNo));
        return CheckParameterValid;
    }

    // Check ParCmd.FrameNo valid ?
    // not limited by the PLC arrays (FrameNo available on the RC)
    if (((ParCmd.FrameNo < -1) || (ParCmd.FrameNo > 254)) || (ParCmd.FrameNo > AxesGroup.State.ConfigurationData.HighestFrameIndex)) {
        // Parameter not valid
        CheckParameterValid = false;

        // Check FrameNo available on RC ?
        // outside -1..254 is a range error
        if ((ParCmd.FrameNo > AxesGroup.State.ConfigurationData.HighestFrameIndex) && (ParCmd.FrameNo <= 254)) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_FRAMENO_UNAVAILABLE), true);
        } else {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_FRAMENO_RANGE), true);
        }

        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.FrameNo = {1}", INT_TO_STRING(ParCmd.FrameNo));
        return CheckParameterValid;
    }

    // Check ParCmd.ReadJointPosition valid ?
    if (ParCmd.ReadJointPosition && (!AxesGroup.CyclicOptional.RobToPlc.JointPosition.Active)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReadJointPosition = {1} but CyclicOptional.RobToPlc.JointPosition = FALSE", BOOL_TO_STRING(ParCmd.ReadJointPosition));
        return CheckParameterValid;
    }

    // Check ParCmd.ReadJointPositionExt valid ?
    if (ParCmd.ReadJointPositionExt && (!AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.Active)) {
        // Parameter not valid
        CheckParameterValid = false;
        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_PAR_CMD), true);
        // Create log entry
        this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid Parameter ParCmd.ReadJointPositionExt = {1} but CyclicOptional.RobToPlc.JointPositionExt = FALSE", BOOL_TO_STRING(ParCmd.ReadJointPositionExt));
        return CheckParameterValid;
    }
    return CheckParameterValid;
}

void MC_ReadActualPositionCyclicFB::CreateCommandParameterLog(::srci::AxesGroup& AxesGroup) {
    // Create log entry for Parameter start
    this->CreateLogMessage(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Update position with the following parameter(s) :");

    // Create log entry for _parCmd.ReadCartesianPosition
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "_parCmd.ReadCartesianPosition = {1}", BOOL_TO_STRING(_parCmd.ReadCartesianPosition));

    // Create log entry for _parCmd.ReadCartesianPositionExt
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "_parCmd.ReadCartesianPositionExt = {1}", BOOL_TO_STRING(_parCmd.ReadCartesianPositionExt));

    // Create log entry for _parCmd.ToolNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "_parCmd.ToolNo = {1}", INT_TO_STRING(_parCmd.ToolNo));

    // Create log entry for _parCmd.FrameNo
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "_parCmd.FrameNo = {1}", INT_TO_STRING(_parCmd.FrameNo));

    // Create log entry for _parCmd.ReadJointPosition
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "_parCmd.ReadJointPosition = {1}", BOOL_TO_STRING(_parCmd.ReadJointPosition));

    // Create log entry for _parCmd.ReadJointPositionExt
    this->CreateLogMessagePara1(AxesGroup.State.SystemTime, MessageType::CMD, Severity::DEBUG, 0, "_parCmd.ReadJointPositionExt = {1}", BOOL_TO_STRING(_parCmd.ReadJointPositionExt));
}

BOOL MC_ReadActualPositionCyclicFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_ReadActualPositionCyclicFB");

    ExecMode = ExecutionMode::PARALLEL;
    Priority = PriorityLevel::NORMAL;
    return FB_init;
}

void MC_ReadActualPositionCyclicFB::OnCall(::srci::AxesGroup& AxesGroup) {
    // internal return value
    DINT _retVal = 0;
    RobotLibraryBaseEnableFB::OnCall(AxesGroup);

    // update status flags
    AxesGroup.State.ReadingCartesianPosition = Enabled && _parCmd.ReadCartesianPosition;
    AxesGroup.State.ReadingCartesianPositionExt = Enabled && _parCmd.ReadCartesianPositionExt;
    AxesGroup.State.ReadingJointPosition = Enabled && _parCmd.ReadJointPosition;
    AxesGroup.State.ReadingJointPositionExt = Enabled && _parCmd.ReadJointPositionExt;
}

DINT MC_ReadActualPositionCyclicFB::OnExecErrorClear(::srci::AxesGroup& AxesGroup) {
    DINT OnExecErrorClear = 0;
    // Overwrite base implementation, because FB does not send telegrams via ACR
    OnExecErrorClear = this->Reset();
    return OnExecErrorClear;
}

DINT MC_ReadActualPositionCyclicFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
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
                    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadActualPositionCyclicOutCmd)));
                    // apply command parameter
                    _parCmd = ParCmd;
                    // the extended position cannot be read without the position -> the position is read
                    // as well (spec 6.1.6.2; InfoID 16#6002 / 16#6003 as for the RobotTask, table 7-4 has no WarningID)
                    _parCmdInput = ParCmd;
                    if (_parCmd.ReadCartesianPositionExt && (!_parCmd.ReadCartesianPosition)) {
                        _parCmd.ReadCartesianPosition = true;
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_RECV_EXT_CART_POS_NOT_USABLE_WITH_RECV_CART_POS), true);
                    }
                    if (_parCmd.ReadJointPositionExt && (!_parCmd.ReadJointPosition)) {
                        _parCmd.ReadJointPosition = true;
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_RECV_EXT_JOINT_POS_NOT_USABLE_WITH_RECV_JOINT_POS), true);
                    }
                    // set parameter
                    AxesGroup.Cyclic.PlcToRob.ToolNo = _parCmd.ToolNo;
                    AxesGroup.Cyclic.PlcToRob.FrameNo = _parCmd.FrameNo;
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
            if ((((AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CoordinateSystem.FrameNo == _parCmd.FrameNo) || (_parCmd.FrameNo == -1)) && ((AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CoordinateSystem.ToolNo == _parCmd.ToolNo) || (_parCmd.ToolNo == -1))) || (_parCmd.ReadCartesianPosition == false)) {
                // busy
                Busy = false;
                // reset busy flag
                Enabled = true;
                // Reset command outputs
                SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadActualPositionCyclicOutCmd)));
                // set ToolNo and FrameNo
                OutCmd.CurrentCoordinateSystem.FrameNo = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CurrentCoordinateSystem.FrameNo;
                OutCmd.CoordinateSystem.FrameNo = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CoordinateSystem.FrameNo;
                OutCmd.CurrentCoordinateSystem.ToolNo = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CurrentCoordinateSystem.ToolNo;
                OutCmd.CoordinateSystem.ToolNo = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CoordinateSystem.ToolNo;

                // Set cartesian position
                if (_parCmd.ReadCartesianPosition) {
                    OutCmd.ReadingCartesianPosition = true;
                    OutCmd.CartesianPositionShort.X = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.X;
                    OutCmd.CartesianPosition.X = OutCmd.CartesianPositionShort.X;
                    OutCmd.CartesianPositionShort.Y = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Y;
                    OutCmd.CartesianPosition.Y = OutCmd.CartesianPositionShort.Y;
                    OutCmd.CartesianPositionShort.Z = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Z;
                    OutCmd.CartesianPosition.Z = OutCmd.CartesianPositionShort.Z;
                    OutCmd.CartesianPositionShort.Rx = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Rx;
                    OutCmd.CartesianPosition.Rx = OutCmd.CartesianPositionShort.Rx;
                    OutCmd.CartesianPositionShort.Ry = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Ry;
                    OutCmd.CartesianPosition.Ry = OutCmd.CartesianPositionShort.Ry;
                    OutCmd.CartesianPositionShort.Rz = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Rz;
                    OutCmd.CartesianPosition.Rz = OutCmd.CartesianPositionShort.Rz;
                    OutCmd.CartesianPositionShort.Config = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Config;
                    OutCmd.CartesianPosition.Config = OutCmd.CartesianPositionShort.Config;
                    OutCmd.CartesianPositionShort.TurnNumber = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber;
                    OutCmd.CartesianPosition.TurnNumber = OutCmd.CartesianPositionShort.TurnNumber;
                    OutCmd.CartesianPositionShort.E1 = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.E1;
                    OutCmd.CartesianPosition.E1 = OutCmd.CartesianPositionShort.E1;
                }

                // Set extended cartesian position
                if (_parCmd.ReadCartesianPositionExt) {
                    OutCmd.ReadingCartesianPositionExt = true;
                    OutCmd.CartesianPositionExt.E2 = AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E2;
                    OutCmd.CartesianPosition.E2 = OutCmd.CartesianPositionExt.E2;
                    OutCmd.CartesianPositionExt.E3 = AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E3;
                    OutCmd.CartesianPosition.E3 = OutCmd.CartesianPositionExt.E3;
                    OutCmd.CartesianPositionExt.E4 = AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E4;
                    OutCmd.CartesianPosition.E4 = OutCmd.CartesianPositionExt.E4;
                    OutCmd.CartesianPositionExt.E5 = AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E5;
                    OutCmd.CartesianPosition.E5 = OutCmd.CartesianPositionExt.E5;
                    OutCmd.CartesianPositionExt.E6 = AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E6;
                    OutCmd.CartesianPosition.E6 = OutCmd.CartesianPositionExt.E6;
                }

                // Set joint position
                if (_parCmd.ReadJointPosition) {
                    OutCmd.ReadingJointPosition = true;
                    OutCmd.JointPositionShort.J1 = AxesGroup.CyclicOptional.RobToPlc.JointPosition.J1;
                    OutCmd.JointPosition.J1 = OutCmd.JointPositionShort.J1;
                    OutCmd.JointPositionShort.J2 = AxesGroup.CyclicOptional.RobToPlc.JointPosition.J2;
                    OutCmd.JointPosition.J2 = OutCmd.JointPositionShort.J2;
                    OutCmd.JointPositionShort.J3 = AxesGroup.CyclicOptional.RobToPlc.JointPosition.J3;
                    OutCmd.JointPosition.J3 = OutCmd.JointPositionShort.J3;
                    OutCmd.JointPositionShort.J4 = AxesGroup.CyclicOptional.RobToPlc.JointPosition.J4;
                    OutCmd.JointPosition.J4 = OutCmd.JointPositionShort.J4;
                    OutCmd.JointPositionShort.J5 = AxesGroup.CyclicOptional.RobToPlc.JointPosition.J5;
                    OutCmd.JointPosition.J5 = OutCmd.JointPositionShort.J5;
                    OutCmd.JointPositionShort.J6 = AxesGroup.CyclicOptional.RobToPlc.JointPosition.J6;
                    OutCmd.JointPosition.J6 = OutCmd.JointPositionShort.J6;
                    // the first external axis is part of the joint position (like E1 of the cartesian position)
                    OutCmd.JointPositionShort.E1 = AxesGroup.CyclicOptional.RobToPlc.JointPosition.E1;
                    OutCmd.JointPosition.E1 = OutCmd.JointPositionShort.E1;
                }

                // Set extended joint position
                if (_parCmd.ReadJointPositionExt) {
                    // own reading flag (was ReadingCartesianPositionExt)
                    OutCmd.ReadingJointPositionExt = true;
                    OutCmd.JointPositionExt.E2 = AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E2;
                    OutCmd.JointPosition.E2 = OutCmd.JointPositionExt.E2;
                    OutCmd.JointPositionExt.E3 = AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E3;
                    OutCmd.JointPosition.E3 = OutCmd.JointPositionExt.E3;
                    OutCmd.JointPositionExt.E4 = AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E4;
                    OutCmd.JointPosition.E4 = OutCmd.JointPositionExt.E4;
                    OutCmd.JointPositionExt.E5 = AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E5;
                    OutCmd.JointPosition.E5 = OutCmd.JointPositionExt.E5;
                    OutCmd.JointPositionExt.E6 = AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E6;
                    OutCmd.JointPosition.E6 = OutCmd.JointPositionExt.E6;
                }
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
                // the RC keeps sending the optional cyclic data until the RobotTask is
                // initialized again -> warning
                if ((((_parCmd.ReadCartesianPosition && AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active) || (_parCmd.ReadCartesianPositionExt && AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.Active)) || (_parCmd.ReadJointPosition && AxesGroup.CyclicOptional.RobToPlc.JointPosition.Active)) || (_parCmd.ReadJointPositionExt && AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.Active)) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_CYCLIC_DATA_DISABLED_STILL_ACTIVE), true);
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

    // Reset FB
    if (_enable_R.Q || _enable_F.Q) {
        this->Reset();
    }
    return OnExecRun;
}

DINT MC_ReadActualPositionCyclicFB::Reset() {
    DINT Reset = 0;
    Reset = RobotLibraryBaseEnableFB::Reset();

    // Reset command outputs
    SysDepMemSet(adr(&OutCmd), 0, UDINT(sizeof(ReadActualPositionCyclicOutCmd)));
    return Reset;
}

}  // namespace srci
