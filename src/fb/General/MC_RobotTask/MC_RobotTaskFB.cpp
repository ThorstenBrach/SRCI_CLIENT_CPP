// SRCI Robot Library - C++ client: MC_RobotTaskFB (ST source: POUs/General/MC_RobotTask/MC_RobotTaskFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_ExchangeConfiguration/MC_ExchangeConfigurationFB.hpp"
#include "srci/fb/General/MC_RobotTask/MC_RobotTaskFB.hpp"
#include "srci/fb/Read/MC_ReadFrameData/MC_ReadFrameDataFB.hpp"
#include "srci/fb/Read/MC_ReadLoadData/MC_ReadLoadDataFB.hpp"
#include "srci/fb/Read/MC_ReadMessages/MC_ReadMessagesFB.hpp"
#include "srci/fb/Read/MC_ReadRobotData/MC_ReadRobotDataFB.hpp"
#include "srci/fb/Read/MC_ReadRobotDefaultDynamics/MC_ReadRobotDefaultDynamicsFB.hpp"
#include "srci/fb/Read/MC_ReadRobotReferenceDynamics/MC_ReadRobotReferenceDynamicsFB.hpp"
#include "srci/fb/Read/MC_ReadRobotSWLimits/MC_ReadRobotSWLimitsFB.hpp"
#include "srci/fb/Read/MC_ReadToolData/MC_ReadToolDataFB.hpp"
#include "srci/fb/WorkAreas/MC_ReadWorkArea/MC_ReadWorkAreaFB.hpp"
#include "srci/fb/WorkAreas/MC_WriteWorkArea/MC_WriteWorkAreaFB.hpp"
#include "srci/fb/Write/MC_WriteFrameData/MC_WriteFrameDataFB.hpp"
#include "srci/fb/Write/MC_WriteLoadData/MC_WriteLoadDataFB.hpp"
#include "srci/fb/Write/MC_WriteRobotDefaultDynamics/MC_WriteRobotDefaultDynamicsFB.hpp"
#include "srci/fb/Write/MC_WriteRobotReferenceDynamics/MC_WriteRobotReferenceDynamicsFB.hpp"
#include "srci/fb/Write/MC_WriteRobotSWLimits/MC_WriteRobotSWLimitsFB.hpp"
#include "srci/fb/Write/MC_WriteToolData/MC_WriteToolDataFB.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/LogFBs/AxesGroupMessageLogFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryRecvDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataFB.hpp"
#include "srci/fb/_internal/SystemData/AxesGroupSystemDataFB.hpp"
#include "srci/functions/Check/IsDefaultDynamicsEqual.hpp"
#include "srci/functions/Check/IsFrameDataEqual.hpp"
#include "srci/functions/Check/IsLoadDataEqual.hpp"
#include "srci/functions/Check/IsReferenceDynamicsEqual.hpp"
#include "srci/functions/Check/IsSwLimitsEqual.hpp"
#include "srci/functions/Check/IsToolDataEqual.hpp"
#include "srci/functions/Check/IsWorkAreaEqual.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"
#include "srci/functions/Common/SetTimeout.hpp"
#include "srci/functions/Convert/DT/DATE_TO_IEC_DATE.hpp"
#include "srci/functions/Convert/DT/TIME_TO_IEC_TIME.hpp"
#include "srci/functions/Convert/Misc/ByteToVersion.hpp"
#include "srci/functions/Convert/Misc/CombineBytesToUint.hpp"
#include "srci/functions/Convert/Misc/CombineHalfBytes.hpp"
#include "srci/functions/Convert/Misc/CombineHalfSints.hpp"
#include "srci/functions/Convert/Misc/DwordToRaStatusWord.hpp"
#include "srci/functions/Convert/Misc/FragmentActionToByte.hpp"
#include "srci/functions/Convert/Misc/PERCENT_UINT_TO_REAL.hpp"
#include "srci/functions/Convert/Misc/PlcOptionalCyclicToUint.hpp"
#include "srci/functions/Convert/Misc/RobOptionalCyclicToUint.hpp"
#include "srci/functions/Convert/Misc/SyncModesToDataEnableSync.hpp"
#include "srci/functions/Convert/Misc/VersionToByte.hpp"
#include "srci/functions/Convert/Misc/WordToArmConfigElbow.hpp"
#include "srci/functions/Convert/Misc/WordToArmConfigShoulder.hpp"
#include "srci/functions/Convert/Misc/WordToArmConfigWrist.hpp"
#include "srci/functions/Convert/TO_STRING/CMD_MESSAGE_STATE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/CMD_TYPE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/EXECUTION_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/FRAGMENT_ACTION_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SYNC_MODE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/SYNC_TIME_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/TELEGRAM_CONTROL_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/TELEGRAM_STATE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/WORD_TO_STRING_BIN.hpp"
#include "srci/functions/Swap/GetHalfeByteHi.hpp"
#include "srci/functions/Swap/GetHalfeByteLo.hpp"

namespace srci {

void MC_RobotTaskFB::operator()() {
    // Get array dimension of RobotInData
    ROBOT_IN_DATA_MIN = DINT(RobotInData.lower());
    ROBOT_IN_DATA_MAX = DINT(RobotInData.upper());
    ROBOT_IN_DATA_SIZE = convert<UDINT>((LINT(ROBOT_IN_DATA_MAX) - LINT(ROBOT_IN_DATA_MIN)) + 1);

    // Get array dimension of RobotInData
    ROBOT_OUT_DATA_MIN = DINT(RobotOutData.lower());
    ROBOT_OUT_DATA_MAX = DINT(RobotOutData.upper());
    ROBOT_OUT_DATA_SIZE = convert<UDINT>((LINT(ROBOT_OUT_DATA_MAX) - LINT(ROBOT_OUT_DATA_MIN)) + 1);

    // an AxesGroup and the telegram buffers belong to one RobotTask only (table 7-1:
    // 16#8007 / 16#8008); a second instance does nothing else, so it cannot disturb the first one
    if (!this->CheckAssignmentValid((*AxesGroup), RobotInData, RobotOutData)) {
        Error = HasError();
        ErrorIdEnum = static_cast<RobotLibraryErrorIdEnum>(ErrorID);
        return;
    }

    this->HandleAxesGroup((*AxesGroup), ToolData, FrameData, LoadData, WorkAreas, (*SWLimits), (*DefaultDynamics), (*ReferenceDynamics));

    this->HandleLifeSign((*AxesGroup));
    this->HandleLogMessagesAck((*AxesGroup));
    this->HandleInvalidFrames((*AxesGroup), RobotInData);
    this->HandleTelegramStateCtrl();
    this->HandleAliveBit(RobotInData[1]);
    this->HandleSeqAck((*AxesGroup));
    this->HandleUserData((*AxesGroup), (*UserData));

    this->HandleSync((*AxesGroup), ToolData, FrameData, LoadData, WorkAreas, (*SWLimits), (*DefaultDynamics), (*ReferenceDynamics));

    this->OnCall((*AxesGroup));
    this->OnExecRun((*AxesGroup));

    this->AxesGroupToTelegram((*AxesGroup));

    this->CreateSendPayload((*AxesGroup), RobotOutData);
    if (!_frameInvalid) {
        this->ParseRecvPayload((*AxesGroup), RobotInData);
    }

    this->AxesGroupFromTelegram((*AxesGroup));

    // call internal functionblocks
    _exchangeConfiguration.Name = RobotName;
    _exchangeConfiguration.ExecMode = ExecutionMode::PARALLEL;
    _exchangeConfiguration.Priority = PriorityLevel::NORMAL;
    _exchangeConfiguration.AxesGroup = AxesGroup;
    _exchangeConfiguration();
    _readRobotData.Name = RobotName;
    _readRobotData.ExecMode = ExecutionMode::PARALLEL;
    _readRobotData.Priority = PriorityLevel::NORMAL;
    _readRobotData.AxesGroup = AxesGroup;
    _readRobotData();
    _readMessages.Name = RobotName;
    _readMessages.ExecMode = ExecutionMode::PARALLEL;
    _readMessages.Priority = PriorityLevel::NORMAL;
    _readMessages.AxesGroup = AxesGroup;
    _readMessages();
    _readToolData.UpdateSystemData = false;
    _readToolData.Name = RobotName;
    _readToolData.ExecMode = ExecutionMode::PARALLEL;
    _readToolData.Priority = PriorityLevel::NORMAL;
    _readToolData.AxesGroup = AxesGroup;
    _readToolData();
    _readFrameData.UpdateSystemData = false;
    _readFrameData.Name = RobotName;
    _readFrameData.ExecMode = ExecutionMode::PARALLEL;
    _readFrameData.Priority = PriorityLevel::NORMAL;
    _readFrameData.AxesGroup = AxesGroup;
    _readFrameData();
    _readLoadData.UpdateSystemData = false;
    _readLoadData.Name = RobotName;
    _readLoadData.ExecMode = ExecutionMode::PARALLEL;
    _readLoadData.Priority = PriorityLevel::NORMAL;
    _readLoadData.AxesGroup = AxesGroup;
    _readLoadData();
    _readWorkArea.UpdateSystemData = false;
    _readWorkArea.Name = RobotName;
    _readWorkArea.ExecMode = ExecutionMode::PARALLEL;
    _readWorkArea.Priority = PriorityLevel::NORMAL;
    _readWorkArea.AxesGroup = AxesGroup;
    _readWorkArea();
    _readRobotSWLimits.UpdateSystemData = false;
    _readRobotSWLimits.Name = RobotName;
    _readRobotSWLimits.ExecMode = ExecutionMode::PARALLEL;
    _readRobotSWLimits.Priority = PriorityLevel::NORMAL;
    _readRobotSWLimits.AxesGroup = AxesGroup;
    _readRobotSWLimits();
    _readRobotDefaultDynamics.UpdateSystemData = false;
    _readRobotDefaultDynamics.Name = RobotName;
    _readRobotDefaultDynamics.ExecMode = ExecutionMode::PARALLEL;
    _readRobotDefaultDynamics.Priority = PriorityLevel::NORMAL;
    _readRobotDefaultDynamics.AxesGroup = AxesGroup;
    _readRobotDefaultDynamics();
    _readRobotReferenceDynamics.UpdateSystemData = false;
    _readRobotReferenceDynamics.Name = RobotName;
    _readRobotReferenceDynamics.ExecMode = ExecutionMode::PARALLEL;
    _readRobotReferenceDynamics.Priority = PriorityLevel::NORMAL;
    _readRobotReferenceDynamics.AxesGroup = AxesGroup;
    _readRobotReferenceDynamics();
    _writeToolData.Name = RobotName;
    _writeToolData.ExecMode = ExecutionMode::PARALLEL;
    _writeToolData.Priority = PriorityLevel::NORMAL;
    _writeToolData.AxesGroup = AxesGroup;
    _writeToolData();
    _writeFrameData.Name = RobotName;
    _writeFrameData.ExecMode = ExecutionMode::PARALLEL;
    _writeFrameData.Priority = PriorityLevel::NORMAL;
    _writeFrameData.AxesGroup = AxesGroup;
    _writeFrameData();
    _writeLoadData.Name = RobotName;
    _writeLoadData.ExecMode = ExecutionMode::PARALLEL;
    _writeLoadData.Priority = PriorityLevel::NORMAL;
    _writeLoadData.AxesGroup = AxesGroup;
    _writeLoadData();
    _writeWorkArea.Name = RobotName;
    _writeWorkArea.ExecMode = ExecutionMode::PARALLEL;
    _writeWorkArea.Priority = PriorityLevel::NORMAL;
    _writeWorkArea.AxesGroup = AxesGroup;
    _writeWorkArea();
    _writeRobotSWLimits.Name = RobotName;
    _writeRobotSWLimits.ExecMode = ExecutionMode::PARALLEL;
    _writeRobotSWLimits.Priority = PriorityLevel::NORMAL;
    _writeRobotSWLimits.AxesGroup = AxesGroup;
    _writeRobotSWLimits();
    _writeRobotDefaultDynamics.Name = RobotName;
    _writeRobotDefaultDynamics.ExecMode = ExecutionMode::PARALLEL;
    _writeRobotDefaultDynamics.Priority = PriorityLevel::NORMAL;
    _writeRobotDefaultDynamics.AxesGroup = AxesGroup;
    _writeRobotDefaultDynamics();
    _writeRobotReferenceDynamics.Name = RobotName;
    _writeRobotReferenceDynamics.ExecMode = ExecutionMode::PARALLEL;
    _writeRobotReferenceDynamics.Priority = PriorityLevel::NORMAL;
    _writeRobotReferenceDynamics.AxesGroup = AxesGroup;
    _writeRobotReferenceDynamics();

    // Update SystemLog and MessageLog
    (*SystemLog) = AxesGroup->MessageLog.SystemLogs;
    (*MessageLog) = AxesGroup->MessageLog.Messages;
}

MC_RobotTaskFB::~MC_RobotTaskFB() {
    for (DINT _idx = 1; _idx <= PERIPHERY_ENTRIES; ++_idx) {
        if (_peripheryOwner[_idx] == _instanceId) {
            _peripheryInAdr[_idx] = nullptr;
            _peripheryOutAdr[_idx] = nullptr;
            _peripheryOwner[_idx] = 0U;
        }
    }
}

void MC_RobotTaskFB::AxesGroupFromTelegram(::srci::AxesGroup& AxesGroup) {
    this->AxesGroupFromTelegramCyclic(AxesGroup);
    this->AxesGroupFromTelegramCyclicOptional(AxesGroup);
}

void MC_RobotTaskFB::AxesGroupFromTelegramCyclic(::srci::AxesGroup& AxesGroup) {
    // ---------------------------------
    // Mapp Telegramm to AxesGroup Data
    // ---------------------------------
    AxesGroup.Cyclic.RobToPlc.SRCIVersion = Telegram.RobToPlc.Header.SRCIVersion;
    AxesGroup.Cyclic.RobToPlc.LifeSign = Telegram.RobToPlc.Header.LifeSign;
    AxesGroup.Cyclic.RobToPlc.TelegramState = Telegram.RobToPlc.Header.TelegramState;
    AxesGroup.Cyclic.RobToPlc.StatusRobotArm = DwordToRaStatusWord(Telegram.RobToPlc.Header.StatusRobotArm);
    AxesGroup.Cyclic.RobToPlc.Override = Telegram.RobToPlc.Header.Override;
}

void MC_RobotTaskFB::AxesGroupFromTelegramCyclicOptional(::srci::AxesGroup& AxesGroup) {
    // Sub ProgramData {{{
    AxesGroup.CyclicOptional.RobToPlc.SubProgramData.Data = Telegram.RobToPlc.CyclicOptional.SubProgramData.Data;

    // }}}
    // Cartesian position {{{
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.X = Telegram.RobToPlc.CyclicOptional.CartesianPosition.X;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Y = Telegram.RobToPlc.CyclicOptional.CartesianPosition.Y;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Z = Telegram.RobToPlc.CyclicOptional.CartesianPosition.Z;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Rx = Telegram.RobToPlc.CyclicOptional.CartesianPosition.Rx;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Ry = Telegram.RobToPlc.CyclicOptional.CartesianPosition.Ry;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Rz = Telegram.RobToPlc.CyclicOptional.CartesianPosition.Rz;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Config.Shoulder = WordToArmConfigShoulder(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Config);
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Config.Elbow = WordToArmConfigElbow(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Config);
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Config.Wrist = WordToArmConfigWrist(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Config);
    _turns = GetHalfeByteLo(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J2_J1);  // sign + magnitude (spec 5.5.4.4)
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J1Turns = convert<SINT>(_turns & 7);
    if ((_turns & 8) != 0) {
        AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J1Turns = convert<SINT>(-convert<INT>(AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J1Turns));
    }
    _turns = GetHalfeByteHi(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J2_J1);  // sign + magnitude (spec 5.5.4.4)
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J2Turns = convert<SINT>(_turns & 7);
    if ((_turns & 8) != 0) {
        AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J2Turns = convert<SINT>(-convert<INT>(AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J2Turns));
    }
    _turns = GetHalfeByteLo(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J4_J3);  // sign + magnitude (spec 5.5.4.4)
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J3Turns = convert<SINT>(_turns & 7);
    if ((_turns & 8) != 0) {
        AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J3Turns = convert<SINT>(-convert<INT>(AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J3Turns));
    }
    _turns = GetHalfeByteHi(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J4_J3);  // sign + magnitude (spec 5.5.4.4)
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J4Turns = convert<SINT>(_turns & 7);
    if ((_turns & 8) != 0) {
        AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J4Turns = convert<SINT>(-convert<INT>(AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J4Turns));
    }
    _turns = GetHalfeByteLo(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J6_J5);  // sign + magnitude (spec 5.5.4.4)
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J5Turns = convert<SINT>(_turns & 7);
    if ((_turns & 8) != 0) {
        AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J5Turns = convert<SINT>(-convert<INT>(AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J5Turns));
    }
    _turns = GetHalfeByteHi(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J6_J5);  // sign + magnitude (spec 5.5.4.4)
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J6Turns = convert<SINT>(_turns & 7);
    if ((_turns & 8) != 0) {
        AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J6Turns = convert<SINT>(-convert<INT>(AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.J6Turns));
    }
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.E1Turns = convert<SINT>(Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_E1 & 127);  // sign + magnitude (spec 5.5.4.4)
    if ((Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_E1 & 128) != 0) {
        AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.E1Turns = convert<SINT>(-convert<INT>(AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.TurnNumber.E1Turns));
    }
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.E1 = Telegram.RobToPlc.CyclicOptional.CartesianPosition.E1;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CoordinateSystem.ToolNo = Telegram.RobToPlc.CyclicOptional.CartesianPosition.ToolNo;  // tool/frame of the returned position
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CurrentCoordinateSystem.ToolNo = Telegram.RobToPlc.CyclicOptional.CartesianPosition.CurrentlyUsedToolNo;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CoordinateSystem.FrameNo = Telegram.RobToPlc.CyclicOptional.CartesianPosition.FrameNo;  // tool/frame of the returned position
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.CurrentCoordinateSystem.FrameNo = Telegram.RobToPlc.CyclicOptional.CartesianPosition.CurrentlyUsedFrameNo;

    // }}}
    // Joint position {{{
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.Active = AxesGroup.CyclicOptional.RobToPlc.JointPosition.Active;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.J1 = Telegram.RobToPlc.CyclicOptional.JointPosition.J1;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.J2 = Telegram.RobToPlc.CyclicOptional.JointPosition.J2;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.J3 = Telegram.RobToPlc.CyclicOptional.JointPosition.J3;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.J4 = Telegram.RobToPlc.CyclicOptional.JointPosition.J4;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.J5 = Telegram.RobToPlc.CyclicOptional.JointPosition.J5;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.J6 = Telegram.RobToPlc.CyclicOptional.JointPosition.J6;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.E1 = Telegram.RobToPlc.CyclicOptional.JointPosition.E1;

    // }}}
    // Force {{{
    AxesGroup.CyclicOptional.RobToPlc.Force.Active = AxesGroup.CyclicOptional.RobToPlc.Force.Active;
    AxesGroup.CyclicOptional.RobToPlc.Force.X = Telegram.RobToPlc.CyclicOptional.Force.X;
    AxesGroup.CyclicOptional.RobToPlc.Force.Y = Telegram.RobToPlc.CyclicOptional.Force.Y;
    AxesGroup.CyclicOptional.RobToPlc.Force.Z = Telegram.RobToPlc.CyclicOptional.Force.Z;
    AxesGroup.CyclicOptional.RobToPlc.Force.Rx = Telegram.RobToPlc.CyclicOptional.Force.Rx;
    AxesGroup.CyclicOptional.RobToPlc.Force.Ry = Telegram.RobToPlc.CyclicOptional.Force.Ry;
    AxesGroup.CyclicOptional.RobToPlc.Force.Rz = Telegram.RobToPlc.CyclicOptional.Force.Rz;

    // }}}
    // Current {{{
    AxesGroup.CyclicOptional.RobToPlc.Current.Active = AxesGroup.CyclicOptional.RobToPlc.Current.Active;
    AxesGroup.CyclicOptional.RobToPlc.Current.J1 = Telegram.RobToPlc.CyclicOptional.Current.J1;
    AxesGroup.CyclicOptional.RobToPlc.Current.J2 = Telegram.RobToPlc.CyclicOptional.Current.J2;
    AxesGroup.CyclicOptional.RobToPlc.Current.J3 = Telegram.RobToPlc.CyclicOptional.Current.J3;
    AxesGroup.CyclicOptional.RobToPlc.Current.J4 = Telegram.RobToPlc.CyclicOptional.Current.J4;
    AxesGroup.CyclicOptional.RobToPlc.Current.J5 = Telegram.RobToPlc.CyclicOptional.Current.J5;
    AxesGroup.CyclicOptional.RobToPlc.Current.J6 = Telegram.RobToPlc.CyclicOptional.Current.J6;

    // }}}
    // Two Sequences {{{
    // }}}
    // Cartesian Position Extended
    AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.Active = AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.Active;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E2 = Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E2;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E3 = Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E3;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E4 = Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E4;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E5 = Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E5;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.E6 = Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E6;

    // Joint Position Extended
    AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.Active = AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.Active;
    AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E2 = Telegram.RobToPlc.CyclicOptional.JointPositionExt.E2;
    AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E3 = Telegram.RobToPlc.CyclicOptional.JointPositionExt.E3;
    AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E4 = Telegram.RobToPlc.CyclicOptional.JointPositionExt.E4;
    AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E5 = Telegram.RobToPlc.CyclicOptional.JointPositionExt.E5;
    AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.E6 = Telegram.RobToPlc.CyclicOptional.JointPositionExt.E6;

    // Force Extended
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.Active = AxesGroup.CyclicOptional.RobToPlc.ForceExt.Active;
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.E1 = Telegram.RobToPlc.CyclicOptional.ForceExt.E1;
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.E2 = Telegram.RobToPlc.CyclicOptional.ForceExt.E2;
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.E3 = Telegram.RobToPlc.CyclicOptional.ForceExt.E3;
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.E4 = Telegram.RobToPlc.CyclicOptional.ForceExt.E4;
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.E5 = Telegram.RobToPlc.CyclicOptional.ForceExt.E5;
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.E6 = Telegram.RobToPlc.CyclicOptional.ForceExt.E6;

    // Current Extended
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.Active = AxesGroup.CyclicOptional.RobToPlc.CurrentExt.Active;
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.E1 = Telegram.RobToPlc.CyclicOptional.CurrentExt.E1;
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.E2 = Telegram.RobToPlc.CyclicOptional.CurrentExt.E2;
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.E3 = Telegram.RobToPlc.CyclicOptional.CurrentExt.E3;
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.E4 = Telegram.RobToPlc.CyclicOptional.CurrentExt.E4;
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.E5 = Telegram.RobToPlc.CyclicOptional.CurrentExt.E5;
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.E6 = Telegram.RobToPlc.CyclicOptional.CurrentExt.E6;
}

DINT MC_RobotTaskFB::AxesGroupToTelegram(::srci::AxesGroup& AxesGroup) {
    DINT AxesGroupToTelegram = 0;
    // internal index
    DINT _idx = 0;
    // internal sequence index
    DINT _seqIdx = 0;
    // internal fragment index
    DINT _fragIdx = 0;
    // internal register index
    DINT _regIdx = 0;
    // internal execution order list index
    DINT _listIdx = 1;
    // internal payload pointer
    DWORD _payLoadPtr = 0;
    // internal fragment action
    FragmentAction _fragmentAction = FragmentAction();
    // internal fragment action as string
    STRING<80> _fragmentActionString = STRING<80>();
    // maximount amount of bytes per sequence
    UDINT SEQUENCE_MAX_PAYLOAD_SIZE = 0;
    // the data of a telegram sequence is cleared in AxesGroupToTelegramSequence only
    // when it gets a new Seq number; a sequence that is not acknowledged yet is sent unchanged
    this->AxesGroupToTelegramHeader(AxesGroup);
    this->AxesGroupToTelegramCyclic(AxesGroup);
    this->AxesGroupToTelegramCyclicOptional(AxesGroup);
    this->AxesGroupToTelegramSequence(AxesGroup);
    this->AxesGroupToTelegramFooter(AxesGroup);
    this->AxesGroupToTelegramLogging(AxesGroup);
    return AxesGroupToTelegram;
}

DINT MC_RobotTaskFB::AxesGroupToTelegramCyclic(::srci::AxesGroup& AxesGroup) {
    DINT AxesGroupToTelegramCyclic = 0;
    if (AxesGroup.Cyclic.PlcToRob.ToolNo == -1) {
        Telegram.PlcToRob.Cyclic.ToolNo = 255;
    } else {
        Telegram.PlcToRob.Cyclic.ToolNo = convert<BYTE>(AxesGroup.Cyclic.PlcToRob.ToolNo);
    }

    if (AxesGroup.Cyclic.PlcToRob.FrameNo == -1) {
        Telegram.PlcToRob.Cyclic.FrameNo = 255;
    } else {
        Telegram.PlcToRob.Cyclic.FrameNo = convert<BYTE>(AxesGroup.Cyclic.PlcToRob.FrameNo);
    }
    return AxesGroupToTelegramCyclic;
}

DINT MC_RobotTaskFB::AxesGroupToTelegramCyclicOptional(::srci::AxesGroup& AxesGroup) {
    DINT AxesGroupToTelegramCyclicOptional = 0;
    // AxesGroup.CyclicOptional.PlcToRob.SubProgramData {{{
    if (AxesGroup.CyclicOptional.PlcToRob.SubProgramData.Active) {
        Telegram.PlcToRob.CyclicOptional.SubProgramData.Data = AxesGroup.CyclicOptional.PlcToRob.SubProgramData.Data;
    }

    // }}}
    // AxesGroup.CyclicOptional.PlcToRob.CartesianPosition  {{{
    if (AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Active) {
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.X = AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.X;
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Y = AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Y;
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Z = AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Z;
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Rx = AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Rx;
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Ry = AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Ry;
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Rz = AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Rz;
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_J2_J1 = static_cast<BYTE>(CombineHalfSints(AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.J2Turns, AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.J1Turns));
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_J4_J3 = static_cast<BYTE>(CombineHalfSints(AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.J4Turns, AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.J3Turns));
        Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_J6_J5 = static_cast<BYTE>(CombineHalfSints(AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.J6Turns, AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.J5Turns));
        // sign + magnitude (spec 5.5.4.4)
        if (AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.E1Turns < 0) {
            Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_E1 = static_cast<BYTE>((convert<BYTE>(-convert<INT>(AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.E1Turns)) & 127) | 128);
        } else {
            Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_E1 = static_cast<BYTE>(convert<BYTE>(AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.TurnNumber.E1Turns) & 127);
        }
    }

    // }}}
    // AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt {{{
    if (AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.Active) {
        Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E2 = AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.E2;
        Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E3 = AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.E3;
        Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E4 = AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.E4;
        Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E5 = AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.E5;
        Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E6 = AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.E6;
    }

    // }}}
    // AxesGroup.CyclicOptional.PlcToRob.JointPosition {{{
    if (AxesGroup.CyclicOptional.PlcToRob.JointPosition.Active) {
        Telegram.PlcToRob.CyclicOptional.JointPosition.J1 = AxesGroup.CyclicOptional.PlcToRob.JointPosition.J1;
        Telegram.PlcToRob.CyclicOptional.JointPosition.J2 = AxesGroup.CyclicOptional.PlcToRob.JointPosition.J2;
        Telegram.PlcToRob.CyclicOptional.JointPosition.J3 = AxesGroup.CyclicOptional.PlcToRob.JointPosition.J3;
        Telegram.PlcToRob.CyclicOptional.JointPosition.J4 = AxesGroup.CyclicOptional.PlcToRob.JointPosition.J4;
        Telegram.PlcToRob.CyclicOptional.JointPosition.J5 = AxesGroup.CyclicOptional.PlcToRob.JointPosition.J5;
        Telegram.PlcToRob.CyclicOptional.JointPosition.J6 = AxesGroup.CyclicOptional.PlcToRob.JointPosition.J6;
        Telegram.PlcToRob.CyclicOptional.JointPosition.E1 = AxesGroup.CyclicOptional.PlcToRob.JointPosition.E1;
    }

    // }}}
    // AxesGroup.CyclicOptional.PlcToRob.JointPositionExt {{{
    if (AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.Active) {
        Telegram.PlcToRob.CyclicOptional.JointPositionExt.E2 = AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.E2;
        Telegram.PlcToRob.CyclicOptional.JointPositionExt.E3 = AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.E3;
        Telegram.PlcToRob.CyclicOptional.JointPositionExt.E4 = AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.E4;
        Telegram.PlcToRob.CyclicOptional.JointPositionExt.E5 = AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.E5;
        Telegram.PlcToRob.CyclicOptional.JointPositionExt.E6 = AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.E6;
    }

    // }}}
    // AxesGroup.CyclicOptional.PlcToRob.Force {{{
    if (AxesGroup.CyclicOptional.PlcToRob.Force.Active) {
        Telegram.PlcToRob.CyclicOptional.Force.X = AxesGroup.CyclicOptional.PlcToRob.Force.X;
        Telegram.PlcToRob.CyclicOptional.Force.Y = AxesGroup.CyclicOptional.PlcToRob.Force.Y;
        Telegram.PlcToRob.CyclicOptional.Force.Z = AxesGroup.CyclicOptional.PlcToRob.Force.Z;
        Telegram.PlcToRob.CyclicOptional.Force.Rx = AxesGroup.CyclicOptional.PlcToRob.Force.Rx;
        Telegram.PlcToRob.CyclicOptional.Force.Ry = AxesGroup.CyclicOptional.PlcToRob.Force.Ry;
        Telegram.PlcToRob.CyclicOptional.Force.Rz = AxesGroup.CyclicOptional.PlcToRob.Force.Rz;
    }

    // }}}
    // AxesGroup.CyclicOptional.PlcToRob.ForceExt {{{
    if (AxesGroup.CyclicOptional.PlcToRob.ForceExt.Active) {
        Telegram.PlcToRob.CyclicOptional.ForceExt.E1 = AxesGroup.CyclicOptional.PlcToRob.ForceExt.E1;
        Telegram.PlcToRob.CyclicOptional.ForceExt.E2 = AxesGroup.CyclicOptional.PlcToRob.ForceExt.E2;
        Telegram.PlcToRob.CyclicOptional.ForceExt.E3 = AxesGroup.CyclicOptional.PlcToRob.ForceExt.E3;
        Telegram.PlcToRob.CyclicOptional.ForceExt.E4 = AxesGroup.CyclicOptional.PlcToRob.ForceExt.E4;
        Telegram.PlcToRob.CyclicOptional.ForceExt.E5 = AxesGroup.CyclicOptional.PlcToRob.ForceExt.E5;
        Telegram.PlcToRob.CyclicOptional.ForceExt.E6 = AxesGroup.CyclicOptional.PlcToRob.ForceExt.E6;
    }
    // }}}
    return AxesGroupToTelegramCyclicOptional;
}

DINT MC_RobotTaskFB::AxesGroupToTelegramFooter(::srci::AxesGroup& AxesGroup) {
    DINT AxesGroupToTelegramFooter = 0;
    Telegram.PlcToRob.Footer.LifeSign = GetHalfeByteLo(Telegram.PlcToRob.Header.FastStop_LifeSign);
    return AxesGroupToTelegramFooter;
}

DINT MC_RobotTaskFB::AxesGroupToTelegramHeader(::srci::AxesGroup& AxesGroup) {
    DINT AxesGroupToTelegramHeader = 0;
    Telegram.PlcToRob.Header.SRCIVersion = VersionToByte(AxesGroup.Cyclic.PlcToRob.SRCIVersion);
    Telegram.PlcToRob.Header.FastStop_LifeSign = static_cast<BYTE>(CombineHalfBytes(AxesGroup.Cyclic.PlcToRob.FastStop, AxesGroup.Cyclic.PlcToRob.LifeSign));
    Telegram.PlcToRob.Header.TelegramLengthPlcToRob = ParCfg.Com.TelegramLengthPlcToRob;
    Telegram.PlcToRob.Header.TelegramLengthRobToPlc = ParCfg.Com.TelegramLengthRobToPlc;
    Telegram.PlcToRob.Header.AxesGroupID_Control = static_cast<BYTE>(CombineHalfBytes(AxesGroup.Cyclic.PlcToRob.AxesGroupID, static_cast<BYTE>(AxesGroup.Cyclic.PlcToRob.Control)));
    Telegram.PlcToRob.Header.Reserved = 0;
    Telegram.PlcToRob.Header.TelegramNumberPlcToRob = PlcOptionalCyclicToUint(AxesGroup.Parameter.Plc.OptionalCyclic);
    Telegram.PlcToRob.Header.TelegramNumberRobToPlc = RobOptionalCyclicToUint(AxesGroup.Parameter.Rob.OptionalCyclic);
    Telegram.PlcToRob.Header.ClientDate = AxesGroup.Cyclic.PlcToRob.ClientDate;
    Telegram.PlcToRob.Header.ClientTime = AxesGroup.Cyclic.PlcToRob.ClientTime;
    return AxesGroupToTelegramHeader;
}

DINT MC_RobotTaskFB::AxesGroupToTelegramLogging(::srci::AxesGroup& AxesGroup) {
    DINT AxesGroupToTelegramLogging = 0;
    // internal sequence index
    DINT _seqIdx = 0;
    // internal fragment index
    DINT _fragIdx = 0;
    {
        const LINT end_1 = AxesGroup.State.SequenceCountSend;
        for (_seqIdx = 0; _seqIdx <= end_1; ++_seqIdx) {
            // check new data ?
            if (AxesGroup.State.NewSEQ[_seqIdx]) {
                if (Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength > 0) {
                    // Create log entry
                    this->CreateLogMessagePara4(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SendData: SEQ = {1}, added Sequence [{2}] with PayloadLength = {3}, HeaderLength = {4}", INT_TO_STRING(Telegram.PlcToRob.Sequence[_seqIdx].Header.SEQ_ACK), INT_TO_STRING(_seqIdx), INT_TO_STRING(Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength), INT_TO_STRING(UDINT(sizeof(TelegramPlcToRobSequenceHeader))));
                }

                {
                    const LINT end_2 = AxesGroup.State.FragmentCountSend[_seqIdx];
                    for (_fragIdx = 0; _fragIdx <= end_2; ++_fragIdx) {
                        if (Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength > 0) {
                            // Create log entry
                            this->CreateLogMessagePara6(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SendData: added Fragment [{1}] with PayloadLength = {2}, HeaderLength = {3}, CmdID <{4}>, Cmd <{5}> Fragment-Action Bits:{6}", INT_TO_STRING(_fragIdx), INT_TO_STRING(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength), INT_TO_STRING(UDINT(sizeof(TelegramPlcToRobFragmentHeader))), INT_TO_STRING(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.CmdID), CMD_TYPE_TO_STRING(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.CmdType), FRAGMENT_ACTION_TO_STRING(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.FragmentAction));

                            // Create log entry
                            this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SendData: added Fragment [{1}] will be executed with ExecMode = [{2}]", INT_TO_STRING(_fragIdx), EXECUTION_MODE_TO_STRING(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode));
                        }
                    }
                }
            }
        }
    }
    return AxesGroupToTelegramLogging;
}

DINT MC_RobotTaskFB::AxesGroupToTelegramSequence(::srci::AxesGroup& AxesGroup) {
    DINT AxesGroupToTelegramSequence = 0;
    // internal index
    DINT _idx = 0;
    // internal sequence index
    DINT _seqIdx = 0;
    // Amount of sequences
    DINT _seqCount = 0;
    // internal fragment index
    DINT _fragIdx = 0;
    // internal register index
    DINT _regIdx = 0;
    // internal execution order list index
    DINT _listIdx = 1;
    // internal payload pointer
    DWORD _payLoadPtr = 0;
    // internal fragment action
    FragmentAction _fragmentAction = FragmentAction();
    // internal fragment action as string
    STRING<80> _fragmentActionString = STRING<80>();
    // maximount amount of bytes per sequence
    UDINT SEQUENCE_MAX_PAYLOAD_SIZE = 0;
    // current length of telegram
    UINT _telegramLengthCurrent = 0;
    // Check 2nd sequence active ?
    // remaining space for acyclic data at least 1 byte behind the sequence header
    if (this->CalculateSequencePayloadMax(AxesGroup, ComDirection::PLC_TO_ROB, SequenceFlag::PRIMARY_SEQUENCE) < (4 + 1)) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_ACYCLIC_AREA_TO_SMALL_PLC_TO_ROB), false);
        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Telegram PLC -> RC: no space left for acyclic data");
        return AxesGroupToTelegramSequence;
    }
    if (this->CalculateSequencePayloadMax(AxesGroup, ComDirection::ROB_TO_PLC, SequenceFlag::PRIMARY_SEQUENCE) < (4 + 1)) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_ACYCLIC_AREA_TO_SMALL_ROB_TO_PLC), false);
        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Telegram RC -> PLC: no space left for acyclic data");
        return AxesGroupToTelegramSequence;
    }

    // SEQUENCE_MAX_PAYLOAD_SIZE per sequence, see below
    if (_parCfg.Com.TwoSequences) {
        // inc sequence counter
        _seqCount = static_cast<DINT>(LINT(_seqCount) + 1);
    }

    {
        const LINT end_1 = _seqCount;
        for (_seqOrderIdx = 0; _seqOrderIdx <= end_1; ++_seqOrderIdx) {
            // fill the sequence with the lower Seq number first (it is processed first)
            if (_seqOrderIdx == 0) {
                _seqIdx = _seqSendFirst;
            } else {
                _seqIdx = static_cast<DINT>(1 - LINT(_seqSendFirst));
            }
            // set current SEQ / ACk index
            Telegram.PlcToRob.Sequence[_seqIdx].Header.SEQ_ACK = AxesGroup.State.CurrentSEQ[_seqIdx];

            // only update telegram content if a new sequence SEQ is set
            if (AxesGroup.State.NewSEQ[_seqIdx]) {
                // only reset counters in case of new telegram to send
                // each telegram sequence has its own data area (Fig. 5-205) and starts empty
                if (_seqIdx == PRIMARY_SEQUENCE) {
                    SEQUENCE_MAX_PAYLOAD_SIZE = static_cast<UDINT>(this->CalculateSequencePayloadMax(AxesGroup, ComDirection::PLC_TO_ROB, SequenceFlag::PRIMARY_SEQUENCE));
                } else {
                    SEQUENCE_MAX_PAYLOAD_SIZE = static_cast<UDINT>(this->CalculateSequencePayloadMax(AxesGroup, ComDirection::PLC_TO_ROB, SequenceFlag::SECONDARY_SEQUENCE));
                }
                Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength = 0;
                {
                    const LINT end_2 = RobotLibraryParameter::FRAGMENT_MAX;
                    for (_idx = 0; _idx <= end_2; ++_idx) {
                        Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_idx].Header.PayloadLength = 0;
                    }
                }
                _fragIdx = 0;
                _listIdx = 1;
                AxesGroup.State.FragmentCountSend[_seqIdx] = 0;

                // calc current telegram payload length
                _telegramLengthCurrent = static_cast<UINT>(4 + Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength);  // sequence header + payload

                // Bedingung anpassen und TWO_SEQUENCES berücksichtigen
                while (((_telegramLengthCurrent + LINT(FRAGMENT_HEADER_SIZE)) + LINT(MIN_PAYLOAD_SIZE)) <= LINT(SEQUENCE_MAX_PAYLOAD_SIZE)) {
                    // Check command in Execution-Order-List available ?
                    if (AxesGroup.Acyclic.ActiveCommandRegister.ExecutionOrderList[_listIdx] > EMPTY_EOL_ENTRY) {
                        // set current SEQ / ACk index
                        Telegram.PlcToRob.Sequence[_seqIdx].Header.SEQ_ACK = AxesGroup.State.CurrentSEQ[_seqIdx];

                        // get active command register index
                        _regIdx = AxesGroup.Acyclic.ActiveCommandRegister.ExecutionOrderList[_listIdx];

                        // check State of the current ACR entry ?
                        if ((AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].State >= BufferStateCmd::CREATED) && (AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].State <= BufferStateCmd::SENDING)) {
                            // add size of fragement header
                            Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength = static_cast<UINT>(Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength + LINT(UDINT(sizeof(TelegramPlcToRobFragmentHeader))));

                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.CmdID = AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].UniqueID;
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.Reserve = 0;
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.FragmentAction = 0;  // will be set below
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadPointer = AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr;

                            // The 1st message resets the ACR entry on the server side
                            _fragmentAction.Reset = (AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].State == BufferStateCmd::CREATED) && (AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr == 0);

                            // Update messages must clear the ACR entry on the server side
                            _fragmentAction.Clear = (AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].State == BufferStateCmd::UPDATE_AVAILABLE) && (AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr == 0);

                            // fill telegramm header - just for later debugging ( the header is part of the command payload itselfy ) {{{
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.CmdType = static_cast<CmdType>(CombineBytesToUint(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[0], AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[1]));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode, 0, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[2], 0));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode, 1, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[2], 1));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode, 2, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[2], 2));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ExecMode, 3, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[2], 3));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio, 0, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 0));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio, 1, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 1));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio, 2, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 2));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.Prio, 3, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 3));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence, 0, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 4));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence, 1, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 5));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence, 2, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 6));
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence = set_bit(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSequence, 3, bit(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[3], 7));
                            // }}}
                            // loop through the payload
                            {
                                const LINT end_3 = LINT(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayloadLen) - 1;
                                for (_payLoadPtr = static_cast<DWORD>(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr); _payLoadPtr <= end_3; ++_payLoadPtr) {
                                    // copy payload
                                    Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload[_payLoadPtr] = AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].Payload[_payLoadPtr];

                                    // inc current sequence payload length
                                    Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength = static_cast<UINT>(Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength + 1);

                                    // inc current fragment payload length
                                    Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength = static_cast<UINT>(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength + 1);

                                    // inc payload pointer in active command register
                                    AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr = static_cast<UINT>(AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr + 1);

                                    // set command state
                                    if (AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr >= AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayloadLen) {
                                        AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].State = BufferStateCmd::PROCESSED;
                                    } else {
                                        AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].State = BufferStateCmd::SENDING;
                                    }

                                    // calc current telegram payload length
                                    _telegramLengthCurrent = static_cast<UINT>(4 + Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength);  // sequence header + payload

                                    // check limit reached ?
                                    if (_telegramLengthCurrent >= SEQUENCE_MAX_PAYLOAD_SIZE) {
                                        break;  // -> abort for loop
                                    }
                                }
                            }

                            // check payload complete ?
                            _fragmentAction.Complete = AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayLoadPtr >= AxesGroup.Acyclic.ActiveCommandRegister.Register[_regIdx].Command[ACTIVE_CMD].PayloadLen;

                            // just for brakepoint
                            if (_fragmentAction.Complete) {
                                _fragmentAction.Complete = _fragmentAction.Complete;
                            }

                            // set fragment action
                            Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.FragmentAction = FragmentActionToByte(_fragmentAction);
                        }
                    }

                    // inc execution order list index
                    _listIdx = static_cast<DINT>(LINT(_listIdx) + 1);
                    // inc fragment index
                    _fragIdx = static_cast<DINT>(LINT(_fragIdx) + 1);

                    // check abort conditions
                    // Payload limit reached
                    // Max fragment limit reached
                    // No entry in ExecutionOrderList left
                    if (((_telegramLengthCurrent >= SEQUENCE_MAX_PAYLOAD_SIZE) || (_fragIdx >= RobotLibraryParameter::FRAGMENT_MAX)) || (AxesGroup.Acyclic.ActiveCommandRegister.ExecutionOrderList[_listIdx] == EMPTY_EOL_ENTRY)) {
                        break;  // -> Abort while loop
                    }
                }

                AxesGroup.State.SequenceCountSend = _seqCount;
                AxesGroup.State.FragmentCountSend[_seqIdx] = _fragIdx;
            }
        }
    }
    return AxesGroupToTelegramSequence;
}

UINT MC_RobotTaskFB::CalculateCyclicDataLength(::srci::AxesGroup& AxesGroup, ComDirection Direction) {
    UINT CalculateCyclicDataLength = 0;
    // Size of the header
    const UINT ROB_TO_PLC_HEADER_SIZE = 10;
    // ------------------------------------
    // PLC -> ROB
    // ------------------------------------
    if (Direction == ComDirection::PLC_TO_ROB) {
        // Add Header size
        CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobHeader))));
        // Add Cyclic size (only with Cartesian Position RC -> PLC)
        if (AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active) {
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicData))));
        }

        // Check SubProgramData active ?
        if (AxesGroup.CyclicOptional.PlcToRob.SubProgramData.Active) {
            // Add SubProgramData size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicOptionalSubProgramData))));
        }

        // Check CartesianPosition active ?
        if (AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Active) {
            // Add CartesianPosition size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicOptionalCartesianPosition))));
        }

        // Check JointPosition active ?
        if (AxesGroup.CyclicOptional.PlcToRob.JointPosition.Active) {
            // Add JointPosition size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicOptionalJointPosition))));
        }

        // Check Force active ?
        if (AxesGroup.CyclicOptional.PlcToRob.Force.Active) {
            // Add Force size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicOptionalForce))));
        }

        // Check CartesianPositionExt acive ?
        if (AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.Active) {
            // Add CartesianPositionExt size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicOptionalCartesianPositionExt))));
        }

        // Check JointPositionExt active ?
        if (AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.Active) {
            // Add JointPositionExt size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicOptionalJointPositionExt))));
        }

        // Check ForceExt active ?
        if (AxesGroup.CyclicOptional.PlcToRob.ForceExt.Active) {
            // Add ForceExt size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobCyclicOptionalForceExt))));
        }
    }

    // ------------------------------------
    // ROB -> PLC
    // ------------------------------------
    if (Direction == ComDirection::ROB_TO_PLC) {
        // Add Header size
        CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + ROB_TO_PLC_HEADER_SIZE);

        // a constant, because SIZEOF(Telegram.RobToPlc.Header) counts the VersionStruct instead of one byte
        // Check SubProgramData active ?
        if (AxesGroup.CyclicOptional.RobToPlc.SubProgramData.Active) {
            // Add SubProgramData size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalSubProgramData))));
        }

        // Check CartesianPosition active ?
        if (AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active) {
            // Add CartesianPosition size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalCartesianPosition))));
        }

        // Check JointPosition active ?
        if (AxesGroup.CyclicOptional.RobToPlc.JointPosition.Active) {
            // Add JointPosition size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalJointPosition))));
        }

        // Check Force active ?
        if (AxesGroup.CyclicOptional.RobToPlc.Force.Active) {
            // Add Force size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalForce))));
        }

        // Check Current acive ?
        if (AxesGroup.CyclicOptional.RobToPlc.Current.Active) {
            // Add Current size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalCurrent))));
        }

        // Check CartesianPositionExt acive ?
        if (AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.Active) {
            // Add CartesianPositionExt size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalCartesianPositionExt))));
        }

        // Check JointPositionExt active ?
        if (AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.Active) {
            // Add JointPositionExt size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalJointPositionExt))));
        }

        // Check ForceExt active ?
        if (AxesGroup.CyclicOptional.RobToPlc.ForceExt.Active) {
            // Add ForceExt size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalCurrentExt))));
        }

        // Check CurrentExt active ?
        if (AxesGroup.CyclicOptional.RobToPlc.CurrentExt.Active) {
            // Add CurrentExt size
            CalculateCyclicDataLength = static_cast<UINT>(CalculateCyclicDataLength + LINT(UDINT(sizeof(TelegramRobToPlcCyclicOptionalCurrentExt))));
        }
    }
    return CalculateCyclicDataLength;
}

UINT MC_RobotTaskFB::CalculateSequencePayloadMax(::srci::AxesGroup& AxesGroup, ComDirection Direction, SequenceFlag Sequence) {
    UINT CalculateSequencePayloadMax = 0;
    // Length of the cyclic header
    UINT _cyclicDataLength = 0;
    // Acyclic area
    UDINT _area = 0;
    // calculate cyclic header length
    _cyclicDataLength = this->CalculateCyclicDataLength(AxesGroup, Direction);

    // acyclic area without the footer, halved for two sequences (spec Fig. 5-205)
    if (Direction == ComDirection::PLC_TO_ROB) {
        _area = static_cast<UDINT>((LINT(convert<UDINT>(_parCfg.Com.TelegramLengthPlcToRob)) - LINT(convert<UDINT>(_cyclicDataLength))) - LINT(FOOTER_SIZE));
    } else {
        _area = static_cast<UDINT>((LINT(convert<UDINT>(_parCfg.Com.TelegramLengthRobToPlc)) - LINT(convert<UDINT>(_cyclicDataLength))) - LINT(FOOTER_SIZE));
    }

    if (!_parCfg.Com.TwoSequences) {
        if (Sequence == SequenceFlag::PRIMARY_SEQUENCE) {
            CalculateSequencePayloadMax = convert<UINT>(_area);
        } else {
            CalculateSequencePayloadMax = 0;
        }
    } else if (Sequence == SequenceFlag::PRIMARY_SEQUENCE) {
        CalculateSequencePayloadMax = convert<UINT>(idiv(_area, 2));
    } else {
        CalculateSequencePayloadMax = convert<UINT>(LINT(_area) - idiv(_area, 2));
    }
    return CalculateSequencePayloadMax;
}

UINT MC_RobotTaskFB::CalculateSequencePayloadStartAdr(::srci::AxesGroup& AxesGroup, ComDirection Direction, SequenceFlag Sequence) {
    UINT CalculateSequencePayloadStartAdr = 0;
    // Length of the cyclic header
    UINT _cyclicDataLength = 0;
    // Length of the sequnce payload
    UINT _sequencePayloadLength = 0;
    // calculate cyclic header length
    _cyclicDataLength = this->CalculateCyclicDataLength(AxesGroup, Direction);

    switch (Sequence) {

        case SequenceFlag::PRIMARY_SEQUENCE: {
            // return start address
            CalculateSequencePayloadStartAdr = _cyclicDataLength;
            break;
        }

        case SequenceFlag::SECONDARY_SEQUENCE: {
            // calculate sequence payload max
            _sequencePayloadLength = this->CalculateSequencePayloadMax(AxesGroup, Direction, SequenceFlag::PRIMARY_SEQUENCE);  // behind the area of the 1st sequence

            // return start address
            CalculateSequencePayloadStartAdr = static_cast<UINT>(_cyclicDataLength + _sequencePayloadLength);
            break;
        }
        default: {
            break;
        }
    }
    return CalculateSequencePayloadStartAdr;
}

UINT MC_RobotTaskFB::CalculateTelegramLengthPlcToRob(::srci::AxesGroup& AxesGroup) {
    UINT CalculateTelegramLengthPlcToRob = 0;
    // length of the cyclic data block
    UINT _cyclicDataLength = 0;
    _cyclicDataLength = this->CalculateCyclicDataLength(AxesGroup, ComDirection::PLC_TO_ROB);

    if (_parCfg.Com.TwoSequences) {
        CalculateTelegramLengthPlcToRob = static_cast<UINT>(((((_cyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobSequenceHeader)))) + Telegram.PlcToRob.Sequence[PRIMARY_SEQUENCE].Header.PayloadLength) + LINT(UDINT(sizeof(TelegramPlcToRobSequenceHeader)))) + Telegram.PlcToRob.Sequence[SECONDARY_SEQUENCE].Header.PayloadLength) + LINT(UDINT(sizeof(TelegramPlcToRobFooter))));
    } else {
        CalculateTelegramLengthPlcToRob = static_cast<UINT>(((_cyclicDataLength + LINT(UDINT(sizeof(TelegramPlcToRobSequenceHeader)))) + Telegram.PlcToRob.Sequence[PRIMARY_SEQUENCE].Header.PayloadLength) + LINT(UDINT(sizeof(TelegramPlcToRobFooter))));
    }
    return CalculateTelegramLengthPlcToRob;
}

BOOL MC_RobotTaskFB::CheckAssignmentValid(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotInData, ArrayRef<BYTE> RobotOutData) {
    BOOL CheckAssignmentValid = false;
    // Loop index over the entries
    DINT _idx = 0;
    // Entry of this instance
    DINT _own = 0;
    // First free entry
    DINT _free = 0;
    // Address of RobotInData
    BYTE* _inAdr = nullptr;
    // Address of RobotOutData
    BYTE* _outAdr = nullptr;
    CheckAssignmentValid = false;

    // AxesGroup used by another RobotTask ?
    if ((AxesGroup.State.RobotTaskId != 0U) && (AxesGroup.State.RobotTaskId != _instanceId)) {
        if (ErrorID != to_int(RobotLibraryErrorIdEnum::ERR_AXESGROUP_INVALID)) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_AXESGROUP_INVALID), true);
            // Create log entry
            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "AxesGroup is already used by RobotTask {1}", INT_TO_STRING(AxesGroup.State.RobotTaskId));
        }
        return CheckAssignmentValid;
    }

    // telegram buffers used by another RobotTask ?
    _inAdr = adr(&RobotInData[ROBOT_IN_DATA_MIN]);
    _outAdr = adr(&RobotOutData[ROBOT_OUT_DATA_MIN]);
    _own = 0;
    _free = 0;
    {
        const LINT end_1 = PERIPHERY_ENTRIES;
        for (_idx = 1; _idx <= end_1; ++_idx) {
            if (_peripheryOwner[_idx] == _instanceId) {
                _own = _idx;
            } else if (_peripheryOwner[_idx] == 0U) {
                if (_free == 0) {
                    _free = _idx;
                }
            } else if ((static_cast<const void*>(_peripheryInAdr[_idx]) == static_cast<const void*>(_inAdr)) || (static_cast<const void*>(_peripheryOutAdr[_idx]) == static_cast<const void*>(_outAdr))) {
                if (ErrorID != to_int(RobotLibraryErrorIdEnum::ERR_PERIPHERY_INVALID)) {
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_PERIPHERY_INVALID), true);
                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Telegram buffers are already used by RobotTask {1}", INT_TO_STRING(_peripheryOwner[_idx]));
                }
                return CheckAssignmentValid;
            }
        }
    }

    // register this instance (the addresses can change after an online change)
    if (_own == 0) {
        _own = _free;
    }
    if (_own > 0) {
        _peripheryOwner[_own] = _instanceId;
        _peripheryInAdr[_own] = _inAdr;
        _peripheryOutAdr[_own] = _outAdr;
    }
    AxesGroup.State.RobotTaskId = _instanceId;

    CheckAssignmentValid = true;
    return CheckAssignmentValid;
}

BOOL MC_RobotTaskFB::CheckParameterChanged(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterChanged = false;
    // internal index for loops
    DINT _idx = 0;
    // Check initialization is already done ?
    if (!Initialized) {
        CheckParameterChanged = false;
        return CheckParameterChanged;
    }

    // compare memory
    CheckParameterChanged = SysDepMemCmp(adr(&ParCfg), adr(&_parCfg), UDINT(sizeof(RobotTaskParCfg))) != RobotLibraryConstants::OK;

    {
        const LINT end_1 = to_int(SyncTime::AFTER_START_UP);
        for (_idx = static_cast<DINT>(SyncTime::DURING_START_UP); _idx <= end_1; ++_idx) {
            // Check Tool SyncMode changed ?
            if (_parCfg.Plc.Parameter.SynchronizationModes.Tool[_idx] != ParCfg.Plc.Parameter.SynchronizationModes.Tool[_idx]) {
                // Set info
                this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CHANGE_TOOL_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED), true);

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "SyncMode.Tool[{1}] changed from {2} to {3}, but this is only allowed at PLC start", SYNC_TIME_TO_STRING(static_cast<SyncTime>(_idx)), SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Tool[_idx]), SYNC_MODE_TO_STRING(_parCfg.Plc.Parameter.SynchronizationModes.Tool[_idx]));
            }

            // Check Frame SyncMode changed ?
            if (_parCfg.Plc.Parameter.SynchronizationModes.Frame[_idx] != ParCfg.Plc.Parameter.SynchronizationModes.Frame[_idx]) {
                // Set info
                this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CHANGE_FRAME_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED), true);

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "SyncMode.Frame[{1}] changed from {2} to {3}, but this is only allowed at PLC start", SYNC_TIME_TO_STRING(static_cast<SyncTime>(_idx)), SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Frame[_idx]), SYNC_MODE_TO_STRING(_parCfg.Plc.Parameter.SynchronizationModes.Frame[_idx]));
            }

            // Check Load SyncMode changed ?
            if (_parCfg.Plc.Parameter.SynchronizationModes.Load[_idx] != ParCfg.Plc.Parameter.SynchronizationModes.Load[_idx]) {
                // Set info
                this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CHANGE_LOAD_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED), true);

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "SyncMode.Load[{1}] changed from {2} to {3}, but this is only allowed at PLC start", SYNC_TIME_TO_STRING(static_cast<SyncTime>(_idx)), SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Load[_idx]), SYNC_MODE_TO_STRING(_parCfg.Plc.Parameter.SynchronizationModes.Load[_idx]));
            }

            // Check WorkAreas SyncMode changed ?
            if (_parCfg.Plc.Parameter.SynchronizationModes.WorkAreas[_idx] != ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[_idx]) {
                // Set info
                this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CHANGE_WORK_AREA_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED), true);

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "SyncMode.WorkAreas[{1}] changed from {2} to {3}, but this is only allowed at PLC start", SYNC_TIME_TO_STRING(static_cast<SyncTime>(_idx)), SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[_idx]), SYNC_MODE_TO_STRING(_parCfg.Plc.Parameter.SynchronizationModes.WorkAreas[_idx]));
            }

            // Check SWLimits SyncMode changed ?
            if (_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[_idx] != ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[_idx]) {
                // Set info
                this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CHANGE_SWLIMITS_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED), true);

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "SyncMode.SWLimits[{1}] changed from {2} to {3}, but this is only allowed at PLC start", SYNC_TIME_TO_STRING(static_cast<SyncTime>(_idx)), SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[_idx]), SYNC_MODE_TO_STRING(_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[_idx]));
            }

            // Check DefaultDynamics SyncMode changed ?
            if (_parCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[_idx] != ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[_idx]) {
                // Set info
                this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CHANGE_DEFAULT_DYNAMICS_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED), true);

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "SyncMode.DefaultDynamics[{1}] changed from {2} to {3}, but this is only allowed at PLC start", SYNC_TIME_TO_STRING(static_cast<SyncTime>(_idx)), SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[_idx]), SYNC_MODE_TO_STRING(_parCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[_idx]));
            }

            // Check ReferenceDynamics SyncMode changed ?
            if (_parCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[_idx] != ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[_idx]) {
                // Set info
                this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_CHANGE_REFERENCE_DYNAMICS_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED), true);

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "SyncMode.ReferenceDynamics[{1}] changed from {2} to {3}, but this is only allowed at PLC start", SYNC_TIME_TO_STRING(static_cast<SyncTime>(_idx)), SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[_idx]), SYNC_MODE_TO_STRING(_parCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[_idx]));
            }
        }
    }

    // Check Plc.OptionalCyclic changed ?
    if (PlcOptionalCyclicToUint(_parCfg.Plc.OptionalCyclic) != PlcOptionalCyclicToUint(ParCfg.Plc.OptionalCyclic)) {
        // Set error
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TELEGRAM_NO_CHANGED_DURING_OPERATION), true);

        // Create log entry
        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::WARNING, 0, "ParCfg.Plc.OptionalCyclic changed after initialization from {1} to {2} -> Reinitialize by disabling and enabling the RobotTask", WORD_TO_STRING_BIN(static_cast<WORD>(PlcOptionalCyclicToUint(_parCfg.Plc.OptionalCyclic))), WORD_TO_STRING_BIN(static_cast<WORD>(PlcOptionalCyclicToUint(ParCfg.Plc.OptionalCyclic))));
    }

    // Check Rob.OptionalCyclic changed ?
    if (RobOptionalCyclicToUint(_parCfg.Rob.OptionalCyclic) != RobOptionalCyclicToUint(ParCfg.Rob.OptionalCyclic)) {
        // Set error
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TELEGRAM_NO_CHANGED_DURING_OPERATION), true);

        // Create log entry
        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::WARNING, 0, "ParCfg.Rob.OptionalCyclic changed after initialization from {1} to {2} -> Reinitialize by disabling and enabling the RobotTask", WORD_TO_STRING_BIN(static_cast<WORD>(RobOptionalCyclicToUint(_parCfg.Rob.OptionalCyclic))), WORD_TO_STRING_BIN(static_cast<WORD>(RobOptionalCyclicToUint(ParCfg.Rob.OptionalCyclic))));
    }
    return CheckParameterChanged;
}

BOOL MC_RobotTaskFB::CheckParameterValid(::srci::AxesGroup& AxesGroup) {
    BOOL CheckParameterValid = false;
    // init return value
    CheckParameterValid = true;

    // Check ParCfg.Com.TelegramLengthPlcToRob
    if (ParCfg.Com.TelegramLengthPlcToRob < 128) {
        // Set Warning
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_ACYCLIC_RANGE_PLC_TO_ROB_VERY_SMALL), true);
    }

    // Check ParCfg.Com.TelegramLengthRobToPlc
    if (ParCfg.Com.TelegramLengthRobToPlc < 128) {
        // Set Warning
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_ACYCLIC_RANGE_ROB_TO_PLC_VERY_SMALL), true);
    }

    // Region ParCfg.Com {{{
    // Check LifeSignTimeout
    if (ParCfg.Com.LifeSignTimeOut < 10U) {
        // set to valid min value
        ParCfg.Com.LifeSignTimeOut = 10;

        // Set info
        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_LIFESIGN_TIMEOUT_TO_SMALL_AND_SET_TO_10MS), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "LifeSignTimeout to small and set from {1}ms to 10ms", TIME_TO_STRING(ParCfg.Com.LifeSignTimeOut));
    }

    // Check ParCfg.Com.TelegramLengthPlcToRob
    if ((ParCfg.Com.TelegramLengthPlcToRob < 64) || (ParCfg.Com.TelegramLengthPlcToRob > ROBOT_OUT_DATA_SIZE)) {
        // parameter(s) not valid
        CheckParameterValid = false;

        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TELEGRAM_LENGTH_MISMATCH_0x80A3), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Com.TelegramLengthPlcToRob {1} invalid", INT_TO_STRING(ParCfg.Com.TelegramLengthPlcToRob));
        // no further validation
        return CheckParameterValid;
    }

    // Check ParCfg.Com.TelegramLengthRobToPlc
    if ((ParCfg.Com.TelegramLengthRobToPlc < 64) || (ParCfg.Com.TelegramLengthRobToPlc > ROBOT_IN_DATA_SIZE)) {
        // parameter(s) not valid
        CheckParameterValid = false;

        // Set error
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TELEGRAM_LENGTH_MISMATCH_0x80A3), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Com.TelegramLengthRobToPlc {1} invalid", INT_TO_STRING(ParCfg.Com.TelegramLengthRobToPlc));
        // no further validation
        return CheckParameterValid;
    }
    // two telegram sequences must be activated in both directions and for the layout
    if ((ParCfg.Plc.OptionalCyclic.UseTwoSequences != ParCfg.Rob.OptionalCyclic.UseTwoSequences) || (ParCfg.Plc.OptionalCyclic.UseTwoSequences != ParCfg.Com.TwoSequences)) {
        CheckParameterValid = false;
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TELEGRAM_NUMBER_INVALID_0x80AB), true);
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::ERROR, 0, "TwoSequences must be set in Com and in Plc/Rob.OptionalCyclic");
        return CheckParameterValid;
    }

    // EndRegion }}}
    // Region ParCfg.Rob.OptionalCyclic {{{
    // Check configuration if optional cyclic CartesianPosition valid ?
    // the extended cartesian position cannot be used without the cartesian position ->
    // the cartesian position is activated automatically (spec 6.4.2 and InfoID 16#6002, table 7-6);
    // before: both together were rejected and the extended position was switched off
    if (ParCfg.Rob.OptionalCyclic.UseCartesianPositionExt && (!ParCfg.Rob.OptionalCyclic.UseCartesianPosition)) {
        // set to valid configuration
        ParCfg.Rob.OptionalCyclic.UseCartesianPosition = true;

        // Set info
        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_RECV_EXT_CART_POS_NOT_USABLE_WITH_RECV_CART_POS), true);

        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::INFO, 0, "UseCartesianPositionExt cannot be used without UseCartesianPosition -> UseCartesianPosition is automatically activated");
    }

    // Check configuration if optional cyclic JointPosition valid ?
    // the extended joint position cannot be used without the joint position -> the joint
    // position is activated automatically (spec 6.4.2 and InfoID 16#6003, table 7-6); before: the check
    // (both together rejected) was switched off with AND FALSE
    if (ParCfg.Rob.OptionalCyclic.UseJointPositionExt && (!ParCfg.Rob.OptionalCyclic.UseJointPosition)) {
        // set to valid configuration
        ParCfg.Rob.OptionalCyclic.UseJointPosition = true;

        // Set info
        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_RECV_EXT_JOINT_POS_NOT_USABLE_WITH_RECV_JOINT_POS), true);

        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::INFO, 0, "UseJointPositionExt cannot be used without UseJointPosition -> UseJointPosition is automatically activated");
    }

    // EndRegion }}}
    // Region ParCfg.Parameter.SynchronizationModes {{{
    // Check ToolData synchronisation mode during startup
    // Automatic is not allowed during startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)] >= SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_DATA_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.Tool[SyncTime.DURING_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)]));
    }

    // Check ToolData synchronisation mode after startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)] > SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_DATA_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.Tool[SyncTime.AFTER_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]));
    }

    // Check FrameData synchronisation mode during startup
    // Automatic is not allowed during startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)] >= SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_DATA_SYNC_MODE_INVALID), false);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.Frame[SyncTime.DURING_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)]));
    }

    // Check FrameData synchronisation mode after startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)] > SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_DATA_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.Frame[SyncTime.AFTER_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]));
    }

    // Check LoadData synchronisation mode during startup
    // Automatic is not allowed during startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)] >= SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_DATA_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.Load[SyncTime.DURING_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)]));
    }

    // Check LoadData synchronisation mode after startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)] > SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_DATA_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.Load[SyncTime.AFTER_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]));
    }

    // Check WorkAreas synchronisation mode during startup
    // Automatic is not allowed during startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)] >= SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[SyncTime.DURING_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)]));
    }

    // Check WorkAreas synchronisation mode after startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)] > SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[SyncTime.AFTER_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]));
    }

    // Check SWLimits synchronisation mode during startup
    // Automatic is not allowed during startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)] >= SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[SyncTime.DURING_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)]));
    }

    // Check SWLimits synchronisation mode after startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)] > SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[SyncTime.AFTER_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]));
    }

    // Check DefaultDynamics synchronisation mode during startup
    // Automatic is not allowed during startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)] >= SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[SyncTime.DURING_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)]));
    }

    // Check DefaultDynamics synchronisation mode after startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)] > SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[SyncTime.AFTER_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]));
    }

    // Check ReferenceDynamics synchronisation mode during startup
    // Automatic is not allowed during startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)] >= SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[SyncTime.DURING_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)]));
    }

    // Check ReferenceDynamics synchronisation mode after startup
    if ((ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)] < SyncMode::NO_SYNCHRONIZATION) || (ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)] > SyncMode::AUTOMATIC)) {
        // only the warning of the data set (spec: no error); the RobotTask is initialized,
        // the data set is not synchronized (SyncModesValid in the HandleSync... methods)
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_MODE_INVALID), true);

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[SyncTime.AFTER_START_UP] invalid SyncMode {1}", SYNC_MODE_TO_STRING(ParCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]));
    }
    // EndRegion }}}
    return CheckParameterValid;
}

DINT MC_RobotTaskFB::CreateSendPayload(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotOutData) {
    DINT CreateSendPayload = 0;
    // ------------------------------------
    // Fill SendData
    // ------------------------------------
    // Call SendData FB, update payload and size
    SendData.Payload = ptr_cast<BYTE>(RobotOutData.data);
    SendData.PayLoadSize = ROBOT_OUT_DATA_SIZE;
    SendData();
    // reset all variables and payload
    SendData.Reset();

    this->CreateSendPayloadHeader(AxesGroup);
    this->CreateSendPayloadCyclic(AxesGroup);
    this->CreateSendPayloadCyclicOptional(AxesGroup);
    this->CreateSendPayloadSequence(AxesGroup);
    this->CreateSendPayloadFooter(AxesGroup);
    this->CreateSendPayloadLogging(AxesGroup);

    // reset NewSEQ flag
    AxesGroup.State.NewSEQ[0] = false;
    AxesGroup.State.NewSEQ[1] = false;  // 2nd sequence was rebuilt in every cycle
    return CreateSendPayload;
}

DINT MC_RobotTaskFB::CreateSendPayloadCyclic(::srci::AxesGroup& AxesGroup) {
    DINT CreateSendPayloadCyclic = 0;
    // ToolNo/FrameNo only with Cartesian Position RC -> PLC (spec table 5-88 bit 1)
    if (AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active) {
        SendData.AddByte(Telegram.PlcToRob.Cyclic.ToolNo);
        SendData.AddByte(Telegram.PlcToRob.Cyclic.FrameNo);
    }
    return CreateSendPayloadCyclic;
}

DINT MC_RobotTaskFB::CreateSendPayloadCyclicOptional(::srci::AxesGroup& AxesGroup) {
    DINT CreateSendPayloadCyclicOptional = 0;
    // temporary byte
    BYTE _tmpByte = 0;
    // Telegram.PlcToRob.CyclicOptional.SubProgramData {{{
    if (AxesGroup.CyclicOptional.PlcToRob.SubProgramData.Active) {
        SendData.AddDataBlock(adr(&Telegram.PlcToRob.CyclicOptional.SubProgramData.Data), UDINT(sizeof(ARRAY<0, 25, BYTE>)));
    }

    // }}}
    // Telegram.PlcToRob.CyclicOptional.CartesianPos {{{
    if (AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Active) {
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPosition.X);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Y);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Z);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Rx);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Ry);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Rz);

        _tmpByte = 0;
        _tmpByte = set_bit(_tmpByte, 0, bit(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Config, 0));
        _tmpByte = set_bit(_tmpByte, 1, bit(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Config, 1));
        _tmpByte = set_bit(_tmpByte, 2, bit(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Config, 2));

        SendData.AddByte(_tmpByte);
        SendData.AddByte(0);  // Config is 2 bytes (spec table 5-97)

        SendData.AddByte(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_J2_J1);
        SendData.AddByte(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_J4_J3);
        SendData.AddByte(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_J6_J5);
        SendData.AddByte(Telegram.PlcToRob.CyclicOptional.CartesianPosition.Turns_E1);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPosition.E1);
    }

    // }}}
    // Telegram.PlcToRob.CyclicOptional.JointPosition {{{
    if (AxesGroup.CyclicOptional.PlcToRob.JointPosition.Active) {
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPosition.J1);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPosition.J2);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPosition.J3);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPosition.J4);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPosition.J5);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPosition.J6);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPosition.E1);
    }

    // }}}
    // Telegram.PlcToRob.CyclicOptional.Force {{{
    if (AxesGroup.CyclicOptional.PlcToRob.Force.Active) {
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.Force.X);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.Force.Y);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.Force.Z);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.Force.Rx);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.Force.Ry);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.Force.Rz);
    }

    // }}}
    // Telegram.PlcToRob.CyclicOptional.TwoSequences {{{
    // }}}
    // AxesGroup.OptionalCyclic.PlcToRob.CartesianPosExt {{{
    if (AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.Active) {
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E2);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E3);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E4);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E5);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.CartesianPositionExt.E6);
    }

    // }}}
    // AxesGroup.OptionalCyclic.PlcToRob.JointPositionExt {{{
    if (AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.Active) {
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPositionExt.E2);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPositionExt.E3);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPositionExt.E4);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPositionExt.E5);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.JointPositionExt.E6);
    }

    // }}}
    // Telegram.PlcToRob.CyclicOptional..CartesianForceExt {{{
    if (AxesGroup.CyclicOptional.PlcToRob.ForceExt.Active) {
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.ForceExt.E1);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.ForceExt.E2);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.ForceExt.E3);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.ForceExt.E4);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.ForceExt.E5);
        SendData.AddReal(Telegram.PlcToRob.CyclicOptional.ForceExt.E6);
    }
    // }}}
    return CreateSendPayloadCyclicOptional;
}

DINT MC_RobotTaskFB::CreateSendPayloadFooter(::srci::AxesGroup& AxesGroup) {
    DINT CreateSendPayloadFooter = 0;
    SendData.SetLifeSignFooter(AxesGroup.Cyclic.PlcToRob.LifeSign);
    return CreateSendPayloadFooter;
}

DINT MC_RobotTaskFB::CreateSendPayloadHeader(::srci::AxesGroup& AxesGroup) {
    DINT CreateSendPayloadHeader = 0;
    SendData.AddByte(Telegram.PlcToRob.Header.SRCIVersion);
    SendData.AddByte(Telegram.PlcToRob.Header.FastStop_LifeSign);
    SendData.AddUint(Telegram.PlcToRob.Header.TelegramLengthPlcToRob);
    SendData.AddUint(Telegram.PlcToRob.Header.TelegramLengthRobToPlc);
    SendData.AddByte(Telegram.PlcToRob.Header.AxesGroupID_Control);
    SendData.AddByte(Telegram.PlcToRob.Header.Reserved);
    SendData.AddUint(Telegram.PlcToRob.Header.TelegramNumberPlcToRob);
    SendData.AddUint(Telegram.PlcToRob.Header.TelegramNumberRobToPlc);
    SendData.AddUint(Telegram.PlcToRob.Header.ClientDate);
    SendData.AddTime(Telegram.PlcToRob.Header.ClientTime);
    return CreateSendPayloadHeader;
}

DINT MC_RobotTaskFB::CreateSendPayloadLogging(::srci::AxesGroup& AxesGroup) {
    DINT CreateSendPayloadLogging = 0;
    if (((Telegram.PlcToRob.Sequence[0].Header.PayloadLength > 0) && AxesGroup.State.NewSEQ[0]) || ((Telegram.PlcToRob.Sequence[1].Header.PayloadLength > 0) && AxesGroup.State.NewSEQ[1])) {
        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SendData: Bytes send in total: {1}", INT_TO_STRING(SendData.PayloadLen));
    }
    return CreateSendPayloadLogging;
}

DINT MC_RobotTaskFB::CreateSendPayloadSequence(::srci::AxesGroup& AxesGroup) {
    DINT CreateSendPayloadSequence = 0;
    // internal sequence index
    DINT _seqIdx = 0;
    // internal fragment index
    DINT _fragIdx = 0;
    {
        const LINT end_1 = AxesGroup.State.SequenceCountSend;
        for (_seqIdx = 0; _seqIdx <= end_1; ++_seqIdx) {
            // every telegram sequence starts at its own address (Fig. 5-205); before, the
            // 1st sequence ran into the area of the 2nd one and the 2nd header was sent only sometimes
            if (_seqIdx == PRIMARY_SEQUENCE) {
                SendData.PayloadPtr = static_cast<UDINT>(this->CalculateSequencePayloadStartAdr(AxesGroup, ComDirection::PLC_TO_ROB, SequenceFlag::PRIMARY_SEQUENCE));
            } else {
                SendData.PayloadPtr = static_cast<UDINT>(this->CalculateSequencePayloadStartAdr(AxesGroup, ComDirection::PLC_TO_ROB, SequenceFlag::SECONDARY_SEQUENCE));
            }

            // Telegram.PlcToRob.Sequence[x].Header {{{
            SendData.AddUint(Telegram.PlcToRob.Sequence[_seqIdx].Header.SEQ_ACK);
            SendData.AddUint(Telegram.PlcToRob.Sequence[_seqIdx].Header.PayloadLength);

            // }}}
            // check limit reachted ?
            if ((LINT(SendData.PayloadPtr) + LINT(FOOTER_SIZE)) >= Telegram.PlcToRob.Header.TelegramLengthPlcToRob) {
                break;
            }

            // PlcToRob.Sequence[x].Fragment[x] {{{
            {
                const LINT end_2 = AxesGroup.State.FragmentCountSend[_seqIdx];
                for (_fragIdx = 0; _fragIdx <= end_2; ++_fragIdx) {
                    if (Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength > 0) {
                        // PlcToRob.Sequence[x].Fragment[x].Header {{{
                        SendData.AddUint(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.CmdID);
                        SendData.AddByte(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.Reserve);
                        SendData.AddByte(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.FragmentAction);
                        SendData.AddUint(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadPointer);
                        SendData.AddUint(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength);

                        // }}}
                        // PlcToRob.Sequence[x].Fragment[x].Command {{{
                        // Hint: the command header is part of the fragment payload
                        if (Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength > 0) {
                            SendData.AddDataBlock(adr(&Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload) + Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadPointer, static_cast<UDINT>(Telegram.PlcToRob.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength));
                        }

                        if (SendData.PayloadLen == 232U) {
                            SendData.PayloadLen = SendData.PayloadLen;
                        }
                    }
                    // }}}
                }
            }
            // }}}
        }
    }
    return CreateSendPayloadSequence;
}

BOOL MC_RobotTaskFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("MC_RobotTaskFB");

    // identification of this instance (an online change keeps the old value)
    if (!bInCopyCode) {
        _instanceCount = static_cast<UDINT>(LINT(_instanceCount) + 1);
        _instanceId = _instanceCount;
    }

    // Create log entry
    this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "PLC started / restarted");
    return FB_init;
}

void MC_RobotTaskFB::HandleAliveBit(BYTE LifeSign) {
    if (_HandleAliveBit_First && (LifeSign > 0)) {
        // init alive value
        _aliveValue = LifeSign;
        // reset first flag
        _HandleAliveBit_First = false;
    }

    // only while enabled
    _aliveCheck.IN = Enable && (_aliveValue == LifeSign);
    _aliveCheck.PT = static_cast<TIME>(LINT(ParCfg.Com.LifeSignTimeOut) + LINT(ParCfg.Plc.CycleTime));
    _aliveCheck();
    _alive_R.CLK = _aliveBit;
    _alive_R();
    _alive_F.CLK = _aliveBit;
    _alive_F();

    if (_aliveValue != LifeSign) {
        _aliveValue = LifeSign;
        _aliveBit = true;
    }

    if (_aliveCheck.Q) {
        _aliveBit = false;
    }

    if (_alive_R.Q) {
        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::INFO, 0, "Data Exchange is running (Alive-Bit)");
    }

    if (_alive_F.Q) {
        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::INFO, 0, "Data Exchange has stopped (Alive-Bit)");
    }
}

void MC_RobotTaskFB::HandleAxesGroup(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData, ArrayRef<Frame> FrameData, ArrayRef<Load> LoadData, ArrayRef<RobotWorkArea> WorkAreas, ::srci::SWLimits& SWLimits, ::srci::DefaultDynamics& DefaultDynamics, ::srci::ReferenceDynamics& ReferenceDynamics) {
    this->HandleAxesGroupAcyclic(AxesGroup);
    this->HandleAxesGroupCyclic(AxesGroup);
    this->HandleAxesGroupCyclicOptional(AxesGroup);
    this->HandleAxesGroupMessageLog(AxesGroup);
    this->HandleAxesGroupParameter(AxesGroup);
    this->HandleAxesGroupState(AxesGroup);
    this->HandleAxesGroupSystemData(AxesGroup, ToolData, FrameData, LoadData, WorkAreas, SWLimits, DefaultDynamics, ReferenceDynamics);
}

void MC_RobotTaskFB::HandleAxesGroupAcyclic(::srci::AxesGroup& AxesGroup) {
    // Call active command register FB
    AxesGroup.Acyclic.ActiveCommandRegister.SystemTime = SystemTime;
    AxesGroup.Acyclic.ActiveCommandRegister.RegisterSize = static_cast<DINT>(MIN<LINT>(RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, AxesGroup.Parameter.Rob.Parameter.LengthACR));
    AxesGroup.Acyclic.ActiveCommandRegister.InternalLogger = &AxesGroup.MessageLog;
    AxesGroup.Acyclic.ActiveCommandRegister.ExternalLogger = AxesGroup.MessageLog.ExternalLogger;
    AxesGroup.Acyclic.ActiveCommandRegister.LogLevel = AxesGroup.MessageLog.LogLevel;
    AxesGroup.Acyclic.ActiveCommandRegister();
}

void MC_RobotTaskFB::HandleAxesGroupCyclic(::srci::AxesGroup& AxesGroup) {
    // set instance AxesGroupID
    AxesGroup.Cyclic.PlcToRob.AxesGroupID = AxesGroupID;
    // Set Version
    AxesGroup.Cyclic.PlcToRob.SRCIVersion = RobotLibraryConstants::SRCIVersion;

    AxesGroup.Cyclic.PlcToRob.TelegramLengthPlcToRob = _parCfg.Com.TelegramLengthPlcToRob;
    AxesGroup.Cyclic.PlcToRob.TelegramLengthRobToPlc = _parCfg.Com.TelegramLengthRobToPlc;

    AxesGroup.Cyclic.PlcToRob.TelegramNumberPlcToRob = PlcOptionalCyclicToUint(AxesGroup.Parameter.Plc.OptionalCyclic);
    AxesGroup.Cyclic.PlcToRob.TelegramNumberRobToPlc = RobOptionalCyclicToUint(AxesGroup.Parameter.Rob.OptionalCyclic);

    // Set Date + Time
    AxesGroup.Cyclic.PlcToRob.ClientDate = DATE_TO_IEC_DATE(SystemTime.SystemDate);
    AxesGroup.Cyclic.PlcToRob.ClientTime = TIME_TO_IEC_TIME(SystemTime.SystemTime_);
}

void MC_RobotTaskFB::HandleAxesGroupCyclicOptional(::srci::AxesGroup& AxesGroup) {
    // PlcToRob {{{
    AxesGroup.CyclicOptional.PlcToRob.SubProgramData.Active = AxesGroup.Parameter.Plc.OptionalCyclic.UseCallSubprogram;
    AxesGroup.CyclicOptional.PlcToRob.CartesianPosition.Active = AxesGroup.Parameter.Plc.OptionalCyclic.UseCartesianPosition;
    AxesGroup.CyclicOptional.PlcToRob.JointPosition.Active = AxesGroup.Parameter.Plc.OptionalCyclic.UseJointPosition;
    AxesGroup.CyclicOptional.PlcToRob.Force.Active = AxesGroup.Parameter.Plc.OptionalCyclic.UseForce;
    AxesGroup.CyclicOptional.PlcToRob.CartesianPositionExt.Active = AxesGroup.Parameter.Plc.OptionalCyclic.UseCartesianPositionExt;
    AxesGroup.CyclicOptional.PlcToRob.JointPositionExt.Active = AxesGroup.Parameter.Plc.OptionalCyclic.UseJointPositionExt;

    // }}}
    // RobToPlc {{{
    AxesGroup.CyclicOptional.RobToPlc.SubProgramData.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseCallSubprogram;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseCartesianPosition;
    AxesGroup.CyclicOptional.RobToPlc.JointPosition.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseJointPosition;
    AxesGroup.CyclicOptional.RobToPlc.Force.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseForce;
    AxesGroup.CyclicOptional.RobToPlc.Current.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseCurrent;
    AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseCartesianPositionExt;
    AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseJointPositionExt;
    AxesGroup.CyclicOptional.RobToPlc.ForceExt.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseForceExt;
    AxesGroup.CyclicOptional.RobToPlc.CurrentExt.Active = AxesGroup.Parameter.Rob.OptionalCyclic.UseCurrentExt;
    // }}}
}

void MC_RobotTaskFB::HandleAxesGroupMessageLog(::srci::AxesGroup& AxesGroup) {
    // Set External logger
    AxesGroup.MessageLog.ExternalLogger = ExternalLogger;
    AxesGroup.MessageLog.LogLevel = LogLevel;

    if (AxesGroup.State.GroupReset_R.Q) {
        AxesGroup.MessageLog.DeleteMessages();
        AxesGroup.MessageLog.DeleteSystemLogs();
    }
}

void MC_RobotTaskFB::HandleAxesGroupParameter(::srci::AxesGroup& AxesGroup) {
    if (_exchangeConfiguration.Enabled) {
        AxesGroup.Parameter.Plc.Parameter = _parCfg.Plc.Parameter;
        AxesGroup.Parameter.Plc.OptionalCyclic = _parCfg.Plc.OptionalCyclic;
        AxesGroup.Parameter.Rob.OptionalCyclic = _parCfg.Rob.OptionalCyclic;

        AxesGroup.Parameter.Rob.Parameter.LengthACR = _exchangeConfiguration.OutCmd.LengthACR;
        AxesGroup.Parameter.Rob.Parameter.HighestToolIndex = _exchangeConfiguration.OutCmd.HighestToolIndex;
        AxesGroup.Parameter.Rob.Parameter.HighestFrameIndex = _exchangeConfiguration.OutCmd.HighestFrameIndex;
        AxesGroup.Parameter.Rob.Parameter.HighestLoadIndex = _exchangeConfiguration.OutCmd.HighestLoadIndex;
        AxesGroup.Parameter.Rob.Parameter.HighestWorkAreaIndex = _exchangeConfiguration.OutCmd.HighestWorkAreaIndex;
        AxesGroup.Parameter.Rob.Parameter.DataInSync = _exchangeConfiguration.OutCmd.DataInSync;
        AxesGroup.Parameter.Rob.Parameter.ChangeIndexTool = _exchangeConfiguration.OutCmd.ChangeIndexTool;
        AxesGroup.Parameter.Rob.Parameter.ChangeIndexFrame = _exchangeConfiguration.OutCmd.ChangeIndexFrame;
        AxesGroup.Parameter.Rob.Parameter.ChangeIndexLoad = _exchangeConfiguration.OutCmd.ChangeIndexLoad;
        AxesGroup.Parameter.Rob.Parameter.ChangeIndexWorkArea = _exchangeConfiguration.OutCmd.ChangeIndexWorkArea;
        AxesGroup.Parameter.Rob.Parameter.RAWorkingHours = _exchangeConfiguration.OutCmd.RAWorkingHours;
        AxesGroup.Parameter.Rob.Parameter.BrakeTestRequired = _exchangeConfiguration.OutCmd.BrakeTestRequired;
        AxesGroup.Parameter.Rob.Parameter.StepModeExactStopActive = _exchangeConfiguration.OutCmd.StepModeExactStopActive;
        AxesGroup.Parameter.Rob.Parameter.StepModeBlendingActive = _exchangeConfiguration.OutCmd.StepModeBlendingActive;
        AxesGroup.Parameter.Rob.Parameter.PathAccuracyMode = _exchangeConfiguration.OutCmd.PathAccuracyMode;
        AxesGroup.Parameter.Rob.Parameter.AvoidSingularity = _exchangeConfiguration.OutCmd.AvoidSingularity;
        AxesGroup.Parameter.Rob.Parameter.CollisionDetectionEnabled = _exchangeConfiguration.OutCmd.CollisionDetectionEnabled;
        AxesGroup.Parameter.Rob.Parameter.AcceleratingSupported = _exchangeConfiguration.OutCmd.AcceleratingSupported;
        AxesGroup.Parameter.Rob.Parameter.DecceleratingSupported = _exchangeConfiguration.OutCmd.DecceleratingSupported;
        AxesGroup.Parameter.Rob.Parameter.ConstantVelocitySupported = _exchangeConfiguration.OutCmd.ConstantVelocitySupported;
        AxesGroup.Parameter.Rob.Parameter.SafeReferencingRequired = _exchangeConfiguration.OutCmd.SafeReferencingRequired;
        AxesGroup.Parameter.Rob.Parameter.SafeReferencingRequiredSoon = _exchangeConfiguration.OutCmd.SafeReferencingRequiredSoon;
        AxesGroup.Parameter.Rob.Parameter.RCWorkingHours = _exchangeConfiguration.OutCmd.RCWorkingHours;
    } else if (_stepCmd > 0) {
        // while the RobotTask initializes, use the configuration taken at the enable
        // (_parCfg, including the corrections of CheckParameterValid); the input ParCfg is
        // written again by the caller in every cycle and would change the telegram number during the start-up
        AxesGroup.Parameter.Plc.Parameter = _parCfg.Plc.Parameter;
        AxesGroup.Parameter.Plc.OptionalCyclic = _parCfg.Plc.OptionalCyclic;
        AxesGroup.Parameter.Rob.OptionalCyclic = _parCfg.Rob.OptionalCyclic;
    } else {
        AxesGroup.Parameter.Plc.Parameter = ParCfg.Plc.Parameter;
        AxesGroup.Parameter.Plc.OptionalCyclic = ParCfg.Plc.OptionalCyclic;
        AxesGroup.Parameter.Rob.OptionalCyclic = ParCfg.Rob.OptionalCyclic;
    }
}

void MC_RobotTaskFB::HandleAxesGroupState(::srci::AxesGroup& AxesGroup) {
    // internal index for loops
    DINT _idx = 0;
    AxesGroup.State.AliveOk = _aliveBit;
    AxesGroup.State.Initialized = Initialized && AxesGroup.State.AliveOk;
    AxesGroup.State.Synchronized = Synchronized && AxesGroup.State.AliveOk;
    AxesGroup.State.CMDsEnabled = AxesGroup.State.Initialized || AxesGroup.State.Synchronized;

    AxesGroup.State.StatusRobotArm = AxesGroup.Cyclic.RobToPlc.StatusRobotArm;
    AxesGroup.State.ConfigExchanged = _exchangeConfiguration.Enabled;

    AxesGroup.State.UnifiedFrameIndex = convert<USINT>(MIN<LINT>(MIN<LINT>(AxesGroup.SystemData.FrameDataMax, LINT(RobotLibraryParameter::FRAME_MAX) - 1), _exchangeConfiguration.OutCmd.HighestFrameIndex));
    AxesGroup.State.UnifiedToolIndex = convert<USINT>(MIN<LINT>(MIN<LINT>(AxesGroup.SystemData.ToolDataMax, LINT(RobotLibraryParameter::TOOL_MAX) - 1), _exchangeConfiguration.OutCmd.HighestToolIndex));
    AxesGroup.State.UnifiedLoadIndex = convert<USINT>(MIN<LINT>(MIN<LINT>(AxesGroup.SystemData.LoadDataMax, LINT(RobotLibraryParameter::LOAD_MAX) - 1), _exchangeConfiguration.OutCmd.HighestLoadIndex));
    AxesGroup.State.UnifiedWorkAreaIndex = convert<USINT>(MIN<LINT>(MIN<LINT>(AxesGroup.SystemData.WorkAreasMax, LINT(RobotLibraryParameter::WORK_AREAS_MAX) - 1), _exchangeConfiguration.OutCmd.HighestWorkAreaIndex));

    AxesGroup.State.DataEnableSync = _exchangeConfiguration.ParCmd.DataEnableSync;
    AxesGroup.State.SyncStateRc.InSync.Frame = _exchangeConfiguration.OutCmd.DataInSync.FramesInSync;
    AxesGroup.State.SyncStateRc.InSync.Tool = _exchangeConfiguration.OutCmd.DataInSync.ToolsInSync;
    AxesGroup.State.SyncStateRc.InSync.Load = _exchangeConfiguration.OutCmd.DataInSync.LoadsInSync;
    AxesGroup.State.SyncStateRc.InSync.WorkArea = _exchangeConfiguration.OutCmd.DataInSync.WorkAreasInSync;
    AxesGroup.State.SyncStateRc.InSync.SwLimits = _exchangeConfiguration.OutCmd.DataInSync.SoftwareLimitsInSync;
    AxesGroup.State.SyncStateRc.InSync.DefaultDynamics = _exchangeConfiguration.OutCmd.DataInSync.DefaultDynamicsInSync;
    AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics = _exchangeConfiguration.OutCmd.DataInSync.ReferenceDynamicsInSync;

    AxesGroup.State.SyncStateRc.UnSyncNo.Frame = _exchangeConfiguration.OutCmd.ChangeIndexFrame;
    AxesGroup.State.SyncStateRc.UnSyncNo.Tool = _exchangeConfiguration.OutCmd.ChangeIndexTool;
    AxesGroup.State.SyncStateRc.UnSyncNo.Load = _exchangeConfiguration.OutCmd.ChangeIndexLoad;
    AxesGroup.State.SyncStateRc.UnSyncNo.WorkArea = _exchangeConfiguration.OutCmd.ChangeIndexWorkArea;

    // Update internal data
    AxesGroup.State.SystemTime = SystemTime;
    AxesGroup.State.OnlineChange = OnlineChange;
    AxesGroup.State.Initialized = Initialized;

    // Create rising and falling edges for Online Change
    AxesGroup.State.OnlineChange_R.CLK = OnlineChange;
    AxesGroup.State.OnlineChange_R();
    AxesGroup.State.OnlineChange_F.CLK = OnlineChange;
    AxesGroup.State.OnlineChange_F();

    // Create rising and falling edges for GroupReset
    AxesGroup.State.GroupReset_R.CLK = AxesGroup.State.GroupReset;
    AxesGroup.State.GroupReset_R();
    AxesGroup.State.GroupReset_F.CLK = AxesGroup.State.GroupReset;
    AxesGroup.State.GroupReset_F();

    // Copy function block results
    AxesGroup.State.RobotData = _readRobotData.OutCmd;
    AxesGroup.State.ConfigurationData = _exchangeConfiguration.OutCmd;
}

void MC_RobotTaskFB::HandleAxesGroupSystemData(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData, ArrayRef<Frame> FrameData, ArrayRef<Load> LoadData, ArrayRef<RobotWorkArea> WorkAreas, ::srci::SWLimits& SWLimits, ::srci::DefaultDynamics& DefaultDynamics, ::srci::ReferenceDynamics& ReferenceDynamics) {
    // Update ToolData
    AxesGroup.SystemData.ToolDataPtr = ptr_cast<Tool>(ToolData.data);
    AxesGroup.SystemData.ToolDataMin = DINT(ToolData.lower());
    AxesGroup.SystemData.ToolDataMax = DINT(ToolData.upper());
    AxesGroup.SystemData.ToolDataCount = convert<UDINT>((1 + LINT(AxesGroup.SystemData.ToolDataMax)) - LINT(AxesGroup.SystemData.ToolDataMin));

    // Update LoadData
    AxesGroup.SystemData.LoadDataPtr = ptr_cast<Load>(LoadData.data);
    AxesGroup.SystemData.LoadDataMin = DINT(LoadData.lower());
    AxesGroup.SystemData.LoadDataMax = DINT(LoadData.upper());
    AxesGroup.SystemData.LoadDataCount = convert<UDINT>((1 + LINT(AxesGroup.SystemData.LoadDataMax)) - LINT(AxesGroup.SystemData.LoadDataMin));

    // Update FrameData
    AxesGroup.SystemData.FrameDataPtr = ptr_cast<Frame>(FrameData.data);
    AxesGroup.SystemData.FrameDataMin = DINT(FrameData.lower());
    AxesGroup.SystemData.FrameDataMax = DINT(FrameData.upper());
    AxesGroup.SystemData.FrameDataCount = convert<UDINT>((1 + LINT(AxesGroup.SystemData.FrameDataMax)) - LINT(AxesGroup.SystemData.FrameDataMin));

    // Update WorkAreas
    AxesGroup.SystemData.WorkAreasPtr = ptr_cast<RobotWorkArea>(WorkAreas.data);
    AxesGroup.SystemData.WorkAreasMin = DINT(WorkAreas.lower());
    AxesGroup.SystemData.WorkAreasMax = DINT(WorkAreas.upper());
    AxesGroup.SystemData.WorkAreasCount = convert<UDINT>((1 + LINT(AxesGroup.SystemData.WorkAreasMax)) - LINT(AxesGroup.SystemData.WorkAreasMin));

    // Update SoftwareLimits
    AxesGroup.SystemData.SWLimits = &SWLimits;
    // Update DefaultDynamics
    AxesGroup.SystemData.DefaultDynamics = &DefaultDynamics;
    // Update ReferenceDynamics
    AxesGroup.SystemData.ReferenceDynamics = &ReferenceDynamics;
}

void MC_RobotTaskFB::HandleInvalidFrames(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotInData) {
    // Value of lifesign in header
    BYTE _lifeSignHeader = 0;
    // Value of lifesign in footer
    BYTE _lifeSignFooter = 0;
    if (AxesGroup.Cyclic.RobToPlc.TelegramState == TelegramState::INITIALIZED) {
        // Get lifesign values
        _lifeSignHeader = GetHalfeByteHi(RobotInData[LINT(ROBOT_IN_DATA_MIN) + 1]);
        _lifeSignFooter = GetHalfeByteHi(RobotInData[MIN<LINT>((LINT(ROBOT_IN_DATA_MIN) + _parCfg.Com.TelegramLengthRobToPlc) - 1, ROBOT_IN_DATA_MAX)]);  // last byte of the telegram
    }

    // Timer for invalid frame(s) message
    _HandleInvalidFrames__invalidFrameCounterCheck_D.IN = true;
    _HandleInvalidFrames__invalidFrameCounterCheck_D.PT = RobotLibraryParameter::INVALID_FRAMES_CHECK_TIMEOUT;
    _HandleInvalidFrames__invalidFrameCounterCheck_D();

    // Check Frame is valid :
    // ----------------------
    // an invalid frame is counted and not processed (spec 5.6.6.2)
    _frameInvalid = _lifeSignHeader != _lifeSignFooter;
    if (_frameInvalid) {
        AxesGroup.State.InvalidFrames = static_cast<UDINT>(LINT(AxesGroup.State.InvalidFrames) + 1);
    }

    // Check timeout for invalid frame message
    if (_HandleInvalidFrames__invalidFrameCounterCheck_D.Q) {
        // reset timer
        _HandleInvalidFrames__invalidFrameCounterCheck_D.IN = false;
        _HandleInvalidFrames__invalidFrameCounterCheck_D();

        // compare invalid frame(s) counter
        if (AxesGroup.State.InvalidFrames != _HandleInvalidFrames__lastInvalidFrames) {
            // store last invalid frame(s) counter value
            _HandleInvalidFrames__lastInvalidFrames = AxesGroup.State.InvalidFrames;
            // Create log entry
            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::WARNING, 0, "Detected invalid frames {1} in total", INT_TO_STRING(AxesGroup.State.InvalidFrames));
        }
    }

    // Reset invalid frames counter with rising edge of group reset
    if (AxesGroup.State.GroupReset_R.Q) {
        AxesGroup.State.InvalidFrames = 0;
        _HandleInvalidFrames__lastInvalidFrames = 0;

        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::INFO, 0, "Reset invalid frames counter by executing GroupReset");
    }
}

void MC_RobotTaskFB::HandleLifeSign(::srci::AxesGroup& AxesGroup) {
    if (_HandleLifeSign__first || (!Enable)) {
        // init LifeSign
        AxesGroup.Cyclic.PlcToRob.LifeSign = 0;
        // reset first flag
        _HandleLifeSign__first = false;
        // prevent inc LifeSign in the 1st cycle (Code below)
        return;
    }

    AxesGroup.Cyclic.PlcToRob.LifeSign = static_cast<BYTE>(AxesGroup.Cyclic.PlcToRob.LifeSign + 1);

    if (AxesGroup.Cyclic.PlcToRob.LifeSign > 15) {
        AxesGroup.Cyclic.PlcToRob.LifeSign = 1;  // 0 is only in the very 1st cycle to indicate the system start in logging
    }

    if (Enable && _alive_F.Q) {
        // Reset initialized flag
        Initialized = false;
        // Reset Synchronized flag
        Synchronized = false;

        // Set error
        // lifesign timeout, table 7-2
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_LIFESIGN_TIMEOUT_0x80A5), true);
        // Create log entry
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::FATAL_ERROR, 0, "LifeSign timeout -> Reinitialization required !");
    }

    // Reset connection lost error
    // lifesign timeout, table 7-2
    if (((!Enable) && _aliveBit) && (ErrorID == to_int(RobotLibraryErrorIdEnum::ERR_LIFESIGN_TIMEOUT_0x80A5))) {
        ErrorID = 0;
    }
}

void MC_RobotTaskFB::HandleLogMessagesAck(::srci::AxesGroup& AxesGroup) {
    if (_readMessages.Enabled) {
        // Set Message ID as Acknowlege ID
        _readMessages.ParCmd.MsgID = _readMessages.OutCmd.MsgId;
    } else {
        // Reset Acknowlege ID
        _readMessages.ParCmd.MsgID = 0;
    }
    // IF (( _readMessages.Enabled           ) AND
    //     ( _readMessages.OutCmd.MsgId > 0  ))
    // THEN
    //   // Check if message has been entered into the message log ?
    //   IF ( AxesGroup.MessageLog.CheckMessageCodePresent(_readMessages.OutCmd.ErrorCode ))
    //   THEN
    //     // Set Message ID as Acknowlege ID
    //    _readMessages.ParCmd.MsgID := _readMessages.OutCmd.MsgId;
    // 	END_IF
    // END_IF
}

void MC_RobotTaskFB::HandleSeqAck(::srci::AxesGroup& AxesGroup) {
    // internal index for loops
    DINT _idx = 0;
    // Seq/Ack of one or two telegram sequences (spec 5.6.5.3, Fig. 5-206 ... 5-208):
    // - two sequences start with the Seq numbers 0 and 1
    // - the sequence with the lower Ack is handled first; its next Seq number is the number of the
    // other sequence + 1 (one common counter, the sequences alternate)
    // - 254 -> 1, 0 only on the first exchange
    if (_parCfg.Com.TwoSequences) {
        AxesGroup.State.SequenceCountSend = 1;
    } else {
        AxesGroup.State.SequenceCountSend = 0;
    }

    if (!Enable) {
        AxesGroup.State.CurrentSEQ[0] = 0;
        AxesGroup.State.CurrentSEQ[1] = convert<UINT>(AxesGroup.State.SequenceCountSend);
    }

    {
        const LINT end_1 = AxesGroup.State.SequenceCountSend;
        for (_idx = 0; _idx <= end_1; ++_idx) {
            AxesGroup.State.CurrentACK[_idx] = Telegram.RobToPlc.Sequence[_idx].Header.SEQ_ACK;
        }
    }

    // the sequence with the lower number first (Fig. 5-207/5-208), numbers wrap 254 -> 1
    _seqSendFirst = 0;
    if (AxesGroup.State.SequenceCountSend == 1) {
        _seqDiff = static_cast<DINT>(LINT(convert<DINT>(AxesGroup.State.CurrentACK[0])) - LINT(convert<DINT>(AxesGroup.State.CurrentACK[1])));
        if (_seqDiff < 0) {
            _seqDiff = static_cast<DINT>(LINT(_seqDiff) + 254);
        }
        if ((_seqDiff > 0) && (_seqDiff < 127)) {
            _seqSendFirst = 1;
        }
    }

    {
        const LINT end_2 = AxesGroup.State.SequenceCountSend;
        for (_seqOrderIdx = 0; _seqOrderIdx <= end_2; ++_seqOrderIdx) {
            if (_seqOrderIdx == 0) {
                _idx = _seqSendFirst;
            } else {
                _idx = static_cast<DINT>(1 - LINT(_seqSendFirst));
            }

            // Check Seq/Ack :
            // ----------------------
            if (AxesGroup.State.CurrentACK[_idx] == AxesGroup.State.CurrentSEQ[_idx]) {
                _seqNext = static_cast<UINT>(AxesGroup.State.CurrentSEQ[LINT(AxesGroup.State.SequenceCountSend) - LINT(_idx)] + 1);
                if (_seqNext >= 255) {
                    _seqNext = 1;
                }
                AxesGroup.State.CurrentSEQ[_idx] = _seqNext;
                AxesGroup.State.NewSEQ[_idx] = true;
            }
        }
    }

    // order in which the sequences are filled: lower Seq number first
    // the sequence with the lower number first (Fig. 5-207/5-208), numbers wrap 254 -> 1
    _seqSendFirst = 0;
    if (AxesGroup.State.SequenceCountSend == 1) {
        _seqDiff = static_cast<DINT>(LINT(convert<DINT>(AxesGroup.State.CurrentSEQ[0])) - LINT(convert<DINT>(AxesGroup.State.CurrentSEQ[1])));
        if (_seqDiff < 0) {
            _seqDiff = static_cast<DINT>(LINT(_seqDiff) + 254);
        }
        if ((_seqDiff > 0) && (_seqDiff < 127)) {
            _seqSendFirst = 1;
        }
    }

    // telegram sequence timeout (spec 5.6.5.3/5.6.6.2: no new Seq number for
    // 4 x LifeSignTimeOut while initialized) -> 16#80A8, reinitialization required
    _seqAckTimeout.IN = Initialized && (!(AxesGroup.State.NewSEQ[0] || AxesGroup.State.NewSEQ[1]));
    _seqAckTimeout.PT = static_cast<TIME>((4 * LINT(ParCfg.Com.LifeSignTimeOut)) + LINT(ParCfg.Plc.CycleTime));
    _seqAckTimeout();
    if (_seqAckTimeout.Q) {
        Initialized = false;
        Synchronized = false;
        // correct name
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TELEGRAM_SEQ_TIMEOUT_0x80A8), true);
        this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::FATAL_ERROR, 0, "Telegram sequence timeout -> Reinitialization required !");
    }
}

void MC_RobotTaskFB::HandleSync(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData, ArrayRef<Frame> FrameData, ArrayRef<Load> LoadData, ArrayRef<RobotWorkArea> WorkAreas, ::srci::SWLimits& SWLimits, ::srci::DefaultDynamics& DefaultDynamics, ::srci::ReferenceDynamics& ReferenceDynamics) {
    // flag that indicates at least any iten has enabled synchronisation
    BOOL _dataEnableSyncAny = false;
    // flag that indicates that the frame datas are synchronized or deactivated
    BOOL _inSyncFrameOk = false;
    // flag that indicates that the tool datas are synchronized or deactivated
    BOOL _inSyncToolOk = false;
    // flag that indicates that the load datas are synchronized or deactivated
    BOOL _inSyncLoadOk = false;
    // flag that indicates that the work areas are synchronized or deactivated
    BOOL _inSyncWorkAreaOk = false;
    // flag that indicates that the SW limits are synchronized or deactivated
    BOOL _inSyncSwLimitsOk = false;
    // flag that indicates that the default dynamice are synchronized or deactivated
    BOOL _inSyncDefaultDynamicOk = false;
    // flag that indicates that the reference dynamice are synchronized or deactivated
    BOOL _InSyncReferenceDynamicOk = false;
    // index 0 of tools and frames is fixed on the RC (flange / world, see) and is never
    // synchronized -> available as soon as the RobotTask is initialized or synchronized
    if (AxesGroup.State.Initialized || AxesGroup.State.Synchronized) {
        // set tool available
        if (DINT(ToolData.lower()) == 0) {
            ToolData[0].Available = true;
        }
        // set frame available
        if (DINT(FrameData.lower()) == 0) {
            FrameData[0].Available = true;
        }
    }

    this->HandleSyncToolData(AxesGroup, ToolData);
    this->HandleSyncFrameData(AxesGroup, FrameData);
    this->HandleSyncLoadData(AxesGroup, LoadData);
    this->HandleSyncRobotDefaultDynamics(AxesGroup, DefaultDynamics);
    this->HandleSyncRobotReferenceDynamics(AxesGroup, ReferenceDynamics);
    this->HandleSyncRobotSWLimits(AxesGroup, SWLimits);
    // HandleSyncToolData was called a second time here
    this->HandleSyncWorkArea(AxesGroup, WorkAreas);

    // check any synchronisation activated ?
    _dataEnableSyncAny = ((((((AxesGroup.State.DataEnableSync.EnableSyncFrame && (AxesGroup.State.RobotData.RCSupportedFunctions.ReadFrameData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteFrameData)) || (AxesGroup.State.DataEnableSync.EnableSyncTool && (AxesGroup.State.RobotData.RCSupportedFunctions.ReadToolData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteToolData))) || (AxesGroup.State.DataEnableSync.EnableSyncLoad && (AxesGroup.State.RobotData.RCSupportedFunctions.ReadLoadData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteLoadData))) || (AxesGroup.State.DataEnableSync.EnableSyncWorkArea && (AxesGroup.State.RobotData.RCSupportedFunctions.ReadWorkArea && AxesGroup.State.RobotData.RCSupportedFunctions.WriteWorkArea))) || (AxesGroup.State.DataEnableSync.EnableSyncSWLimits && (AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotSWLimits && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotSWLimits))) || (AxesGroup.State.DataEnableSync.EnableSyncDefaultDynamics && (AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotDefaultDynamics && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotDefaultDynamics))) || (AxesGroup.State.DataEnableSync.EnableSyncReferenceDynamics && (AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotReferenceDynamics && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotReferenceDynamics));  // only data sets the RC supports (spec 5.6.7.1)

    // not supported by the RC
    _inSyncFrameOk = ((AxesGroup.State.SyncStatePlc.InSync.Frame && AxesGroup.State.SyncStateRc.InSync.Frame) || (!AxesGroup.State.DataEnableSync.EnableSyncFrame)) || (AxesGroup.State.Initialized && (!(AxesGroup.State.RobotData.RCSupportedFunctions.ReadFrameData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteFrameData)));

    // not supported by the RC
    _inSyncToolOk = ((AxesGroup.State.SyncStatePlc.InSync.Tool && AxesGroup.State.SyncStateRc.InSync.Tool) || (!AxesGroup.State.DataEnableSync.EnableSyncTool)) || (AxesGroup.State.Initialized && (!(AxesGroup.State.RobotData.RCSupportedFunctions.ReadToolData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteToolData)));

    // not supported by the RC
    _inSyncLoadOk = ((AxesGroup.State.SyncStatePlc.InSync.Load && AxesGroup.State.SyncStateRc.InSync.Load) || (!AxesGroup.State.DataEnableSync.EnableSyncLoad)) || (AxesGroup.State.Initialized && (!(AxesGroup.State.RobotData.RCSupportedFunctions.ReadLoadData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteLoadData)));

    // not supported by the RC
    _inSyncWorkAreaOk = ((AxesGroup.State.SyncStatePlc.InSync.WorkArea && AxesGroup.State.SyncStateRc.InSync.WorkArea) || (!AxesGroup.State.DataEnableSync.EnableSyncWorkArea)) || (AxesGroup.State.Initialized && (!(AxesGroup.State.RobotData.RCSupportedFunctions.ReadWorkArea && AxesGroup.State.RobotData.RCSupportedFunctions.WriteWorkArea)));

    // not supported by the RC
    _inSyncSwLimitsOk = ((AxesGroup.State.SyncStatePlc.InSync.SwLimits && AxesGroup.State.SyncStateRc.InSync.SwLimits) || (!AxesGroup.State.DataEnableSync.EnableSyncSWLimits)) || (AxesGroup.State.Initialized && (!(AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotSWLimits && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotSWLimits)));

    // not supported by the RC
    _inSyncDefaultDynamicOk = ((AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics && AxesGroup.State.SyncStateRc.InSync.DefaultDynamics) || (!AxesGroup.State.DataEnableSync.EnableSyncDefaultDynamics)) || (AxesGroup.State.Initialized && (!(AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotDefaultDynamics && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotDefaultDynamics)));

    // not supported by the RC
    _InSyncReferenceDynamicOk = ((AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics && AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics) || (!AxesGroup.State.DataEnableSync.EnableSyncReferenceDynamics)) || (AxesGroup.State.Initialized && (!(AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotReferenceDynamics && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotReferenceDynamics)));

    Synchronized = ((((((_inSyncFrameOk && _inSyncToolOk) && _inSyncLoadOk) && _inSyncWorkAreaOk) && _inSyncSwLimitsOk) && _inSyncDefaultDynamicOk) && _InSyncReferenceDynamicOk) && _dataEnableSyncAny;

    // Update exchange configuration parameter
    _exchangeConfiguration.ParCmd.DataInSync.FramesInSync = AxesGroup.State.SyncStatePlc.InSync.Frame;  // OR ( NOT AxesGroup.State.DataEnableSync.EnableSyncFrame );
    _exchangeConfiguration.ParCmd.DataInSync.ToolsInSync = AxesGroup.State.SyncStatePlc.InSync.Tool;  // OR ( NOT AxesGroup.State.DataEnableSync.EnableSyncTool );
    _exchangeConfiguration.ParCmd.DataInSync.LoadsInSync = AxesGroup.State.SyncStatePlc.InSync.Load;  // OR ( NOT AxesGroup.State.DataEnableSync.EnableSyncLoad );
    _exchangeConfiguration.ParCmd.DataInSync.WorkAreasInSync = AxesGroup.State.SyncStatePlc.InSync.WorkArea;  // OR ( NOT AxesGroup.State.DataEnableSync.EnableSyncWorkArea );
    _exchangeConfiguration.ParCmd.DataInSync.SoftwareLimitsInSync = AxesGroup.State.SyncStatePlc.InSync.SwLimits;  // OR ( NOT AxesGroup.State.DataEnableSync.EnableSyncSWLimits );
    _exchangeConfiguration.ParCmd.DataInSync.DefaultDynamicsInSync = AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics;  // OR ( NOT AxesGroup.State.DataEnableSync.EnableSyncDefaultDynamics );
    _exchangeConfiguration.ParCmd.DataInSync.ReferenceDynamicsInSync = AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics;  // OR ( NOT AxesGroup.State.DataEnableSync.EnableSyncReferenceDynamics);
}

void MC_RobotTaskFB::HandleSyncFrameData(::srci::AxesGroup& AxesGroup, ArrayRef<Frame> FrameData) {
    // Internal step counter name
    STRING<80> _stepName = STRING<80>();
    // Internal reference to step counter
    Ref<DINT> _rStep = Ref<DINT>();
    // Internal reference to timer
    TON* _rTimer = nullptr;
    // Internal reference to timeout
    Ref<TIME> _rTimeout = Ref<TIME>();
    // Internal reference to synchroniztion index
    Ref<USINT> _rSyncIdx = Ref<USINT>();
    // internal bit for condition found
    BOOL _found = false;
    // empty data set to reset all DataChanged bits
    AxesGroupStateDataChanged _dataChangedNone = AxesGroupStateDataChanged();
    // internal index for loops
    DINT _idx = 0;
    // Set internal references
    _stepName = "_stepSyncFrameData = ";
    _rStep = Ref<DINT>(&_stepSyncFrameData);
    _rTimer = &_timerSyncFrameData;
    _rTimeout = Ref<TIME>(&_timeoutSyncFrameData);
    _rSyncIdx = Ref<USINT>(&_syncIdxFrameData);

    switch (_rStep.get()) {
        case 0: {
            // an invalid sync mode (warning of CheckParameterValid) -> no synchronization of the data set
            if (Both{(_parCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION) && (_parCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)] == SyncMode::NO_SYNCHRONIZATION), !this->SyncModesValid(_parCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)], _parCfg.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)])}.any()) {
                return;
            }

            // wait for initialisation done
            if (((AxesGroup.State.RobotData.RCSupportedFunctions.ReadFrameData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteFrameData) && AxesGroup.State.Initialized) && (!Error)) {
                // count check after the initialization (HighestXIndex of this connection)
                // Check More Data on RC than on PLC -> Synchronization not possible
                if (AxesGroup.State.ConfigurationData.HighestFrameIndex > AxesGroup.SystemData.FrameDataCount) {
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SYNC_FRAME_COUNT_RC_HIGHER_THAN_PLC), false);
                    return;
                }
                // Check PLC frames < RC frames and SyncFrame enabled ?
                if ((AxesGroup.State.DataEnableSync.EnableSyncFrame == true) && (AxesGroup.Parameter.Rob.Parameter.HighestFrameIndex > LINT(AxesGroup.SystemData.FrameDataMax))) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_DATA_ARRAY_TOO_SHORT), true);
                }

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Start initial reading of FrameData from RC", "");

                // init frame number
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.FrameDataMin), AxesGroup.State.UnifiedFrameIndex)));  // index 0 is fixed on the RC
                // init count of unsynchronized elements
                AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = 0;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            }
            break;
        }

        // Start read FrameData
        case 1: {
            if (((!_readFrameData.Busy) && (!_readFrameData.Error)) && (!_readFrameData.Done)) {
                // set command parameter
                _readFrameData.ParCmd.FrameNo = static_cast<INT>(_rSyncIdx.get());
                // execute command
                _readFrameData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readFrameData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), false);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }

        // Wait Framedata read
        case 2: {
            if (((!_readFrameData.Busy) && (!_readFrameData.Error)) && _readFrameData.Done) {
                // reset execution
                _readFrameData.Execute = false;
                // set available bit
                _frameData[_rSyncIdx.get()].Available = true;
                FrameData[_rSyncIdx.get()].Available = true;
                // Copy data
                _frameData[_rSyncIdx.get()].Data = _readFrameData.OutCmd.FrameData;

                // Check frame data is equal ?
                if (!IsFrameDataEqual(_frameData[_rSyncIdx.get()].Data, FrameData[_rSyncIdx.get()].Data, true)) {
                    // Reset plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.Frame = false;
                    // Set data changed flag
                    AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()] = true;
                    // inc count of unsynchronised plc frames
                    AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Frame + 1);

                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Detected a difference in Frame[{1}] between PLC and RC", INT_TO_STRING(_rSyncIdx.get()));

                    // Check synchronisation is enabled ?
                    if (!AxesGroup.State.DataEnableSync.EnableSyncFrame) {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_SYNC_FRAME_DATA_DISABLED), false);
                    }

                    // Check user interaction needed ?
                    if (AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.Frame) {
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_NUMBER_SYNC_ERROR), false);
                    }
                }

                // Check all frames read ?
                if (_rSyncIdx.get() < AxesGroup.State.UnifiedFrameIndex) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc frame index
                    _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1));
                    // dec step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 1));
                } else {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
                }
            } else {
                // check error ?
                if (_readFrameData.Error) {
                    // Set warning
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    FrameData[_rSyncIdx.get()].Available = false;
                    _frameData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }

        // Check synchronisation state ?
        case 3: {
            if ((AxesGroup.State.SyncStatePlc.UnSyncNo.Frame == 0) || (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION)) {
                // Update bit for data in sync
                AxesGroup.State.SyncStatePlc.InSync.Frame = AxesGroup.State.SyncStatePlc.UnSyncNo.Frame == 0;
                // synchronization of the start-up phase finished
                AxesGroup.State.Synchronizing.Frame = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization Startup Phase done", "");
            } else {
                // Check user interaction needed ?
                if (!AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.Frame) {
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)]) {

                        case SyncMode::SERVER_TO_CLIENT: {
                            {
                                const LINT end_1 = MIN<LINT>(AxesGroup.SystemData.FrameDataMax, LINT(RobotLibraryParameter::FRAME_MAX) - 1);
                                for (_idx = AxesGroup.SystemData.FrameDataMin; _idx <= end_1; ++_idx) {
                                    // Overwrite PLC data with RC data
                                    FrameData[_idx] = _frameData[_idx];
                                }
                            }

                            // Reset data changed flags
                            AxesGroup.State.DataChanged.Frame = _dataChangedNone.Frame;
                            // Reset Synchronizing flag
                            AxesGroup.State.Synchronizing.Frame = false;
                            // Set plc in sync flag
                            AxesGroup.State.SyncStatePlc.InSync.Frame = true;
                            // Reset count of unsynchronised plc frames
                            AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = 0;
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(10);  // -> jump to after startup

                            // Create log entry
                            this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frames triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            // Create log entry
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Applied the initial read frame data from RC", "");
                            break;
                        }

                        case SyncMode::CLIENT_TO_SERVER: {

                            // Check conflicts to solve ?
                            // index 0 is fixed on the RC
                            {
                                const LINT end_2 = AxesGroup.State.UnifiedFrameIndex;
                                for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_2; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                                    if (AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()]) {
                                        _found = true;
                                        break;
                                    }
                                }
                            }

                            if (_found) {
                                // Reset plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.Frame = false;
                                // Set Synchronizing flag
                                AxesGroup.State.Synchronizing.Frame = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));  // -> write PLC data to RC
                                // Create log entry
                                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frame[{1}] triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            } else {
                                // Reset data changed flags
                                AxesGroup.State.DataChanged.Frame = _dataChangedNone.Frame;
                                // Reset Synchronizing flag
                                AxesGroup.State.Synchronizing.Frame = false;
                                // Set plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.Frame = true;
                                // Reset count of unsynchronised frames
                                AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = 0;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(10);  // -> jump to after startup
                            }
                            break;
                        }
                        default: {
                            // invalid sync mode for startup
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_DATA_SYNC_MODE_INVALID), true);  // warning instead of the own error
                            break;
                        }
                    }
                } else {
                    // the user resolves the conflict with the write / read functions - read the RC data again
                    if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                        AxesGroup.State.DataChanged.Frame = _dataChangedNone.Frame;
                        SetTimeout(_rTimeout.get(), _rTimer);
                        _rStep.set(0);  // -> read the RC data and compare again
                    }
                }
            }
            break;
        }

        // Start write frame data
        case 4: {
            if ((!_writeFrameData.Busy) && (!_writeFrameData.Error)) {
                // set command parameter
                _writeFrameData.ParCmd.FrameNo = _rSyncIdx.get();
                _writeFrameData.ParCmd.FrameData = FrameData[_rSyncIdx.get()].Data;
                // execute command
                _writeFrameData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeFrameData.Error) {
                    ErrorID = _writeFrameData.ErrorID;
                    ErrorAddTxt = _writeFrameData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }

        // Wait frame data written ?
        case 5: {
            if (((!_writeFrameData.Busy) && (!_writeFrameData.Error)) && _writeFrameData.Done) {
                // execute command
                _writeFrameData.Execute = false;
                // apply frame data to internal frame data
                _frameData[_rSyncIdx.get()] = FrameData[_rSyncIdx.get()];
                // reset data changed bit
                AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()] = false;
                // dec count of unsynchronised frames
                AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Frame - 1);
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // dec step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
            } else {
                // check error ?
                if (_writeFrameData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // refused by the RC -> warning, go on with the next entry
                    _writeFrameData.Execute = false;
                    _frameData[_rSyncIdx.get()] = FrameData[_rSyncIdx.get()];
                    AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()] = false;
                    AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Frame - 1);
                    SetTimeout(_rTimeout.get(), _rTimer);
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }

        // --------------------------------------------
        // SyncMode after startup :
        // --------------------------------------------
        case 10: {
            // compare also with NO_SYNCHRONIZATION (no transfer, see the CASE below)
            // reset count of unsynchronised frames
            AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = 0;

            // Check all frame datas
            // index 0 is fixed on the RC
            {
                const LINT end_3 = AxesGroup.State.UnifiedFrameIndex;
                for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_3; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                    // compare frame data
                    AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()] = !IsFrameDataEqual(FrameData[_rSyncIdx.get()].Data, _frameData[_rSyncIdx.get()].Data, true);

                    // Check Frame data changed ?
                    if (AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()]) {
                        // inc count of unsynchronised plc frames
                        AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Frame + 1);
                        // Create log entry
                        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Detected a local change of Frame[{1}] on PLC, SyncTime = {2}", INT_TO_STRING(_rSyncIdx.get()), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                    }

                    // Update plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.Frame = AxesGroup.State.SyncStatePlc.UnSyncNo.Frame == 0;
                }
            }

            // Check synchronization is needed ?
            if ((!AxesGroup.State.SyncStatePlc.InSync.Frame) != (!AxesGroup.State.SyncStateRc.InSync.Frame)) {
                switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]) {
                    // NO_SYNCHRONIZATION
                    case SyncMode::NO_SYNCHRONIZATION: {
                        break;
                    }

                    // CLIENT_TO_SERVER
                    case SyncMode::CLIENT_TO_SERVER: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(11);
                        break;
                    }

                    // SERVER_TO_CLIENT
                    case SyncMode::SERVER_TO_CLIENT: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(12);
                        break;
                    }

                    // AUTOMATIC
                    case SyncMode::AUTOMATIC: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(13);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            } else {
                // datas changeḍ on both sides ? -> Warning
                if ((!AxesGroup.State.SyncStatePlc.InSync.Frame) && (!AxesGroup.State.SyncStateRc.InSync.Frame)) {
                    // CLIENT_TO_SERVER / SERVER_TO_CLIENT decide the direction also if both sides changed
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]) {
                        case SyncMode::CLIENT_TO_SERVER: {
                            _rStep.set(11);
                            break;
                        }
                        case SyncMode::SERVER_TO_CLIENT: {
                            _rStep.set(12);
                            break;
                        }
                        default: {
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_SYNC_BOTH_SIDES_CHANGED), true);
                            break;
                        }
                    }
                }
            }
            break;
        }

        // ------------------------------------------
        // SyncMode : CLIENT_TO_SERVER
        // ------------------------------------------
        case 11: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Frame) {
                // search for changed index
                // index 0 is fixed on the RC
                {
                    const LINT end_4 = AxesGroup.State.UnifiedFrameIndex;
                    for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_4; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frame[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Frame) {
                // get changed index
                // index 0 is fixed on the RC
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Frame, AxesGroup.State.UnifiedFrameIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frame[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : SERVER_TO_CLIENT
        // ------------------------------------------
        case 12: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Frame) {
                // search for changed index
                // index 0 is fixed on the RC
                {
                    const LINT end_5 = AxesGroup.State.UnifiedFrameIndex;
                    for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_5; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(20);  // -> read RC data and write it to PLC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frame[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Frame) {
                // get changed index
                // index 0 is fixed on the RC
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Frame, AxesGroup.State.UnifiedFrameIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frame[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : AUTOMATIC
        // ------------------------------------------
        case 13: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Frame) {
                // search for changed index
                // index 0 is fixed on the RC
                {
                    const LINT end_6 = AxesGroup.State.UnifiedFrameIndex;
                    for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_6; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Frame[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frame[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Frame) {
                // get changed index
                // index 0 is fixed on the RC
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Frame, AxesGroup.State.UnifiedFrameIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data an write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncFrameData: Synchronization of Frame[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);  // was commented out
            break;
        }

        // ------------------------------------------
        // Read Data from RC and write it to PLC
        // ------------------------------------------
        case 20: {
            if ((!_readFrameData.Busy) && (!_readFrameData.Error)) {
                // set command parameter
                _readFrameData.ParCmd.FrameNo = static_cast<INT>(_rSyncIdx.get());
                // execute command
                _readFrameData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readFrameData.Error) {
                    ErrorID = _readFrameData.ErrorID;
                    ErrorAddTxt = _readFrameData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }

        case 21: {
            if (((!_readFrameData.Busy) && (!_readFrameData.Error)) && _readFrameData.Done) {
                // reset execution
                _readFrameData.Execute = false;
                // AUTOMATIC - the PLC data were changed while the RC data were read: the PLC
                // change is the most recent one and is written to the RC instead of being overwritten
                if ((AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Frame[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC) && (!IsFrameDataEqual(FrameData[_rSyncIdx.get()].Data, _frameData[_rSyncIdx.get()].Data, true))) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // -> write PLC data to RC
                    _rStep.set(30);
                    return;
                }
                // update internal frame data
                FrameData[_rSyncIdx.get()].Data = _readFrameData.OutCmd.FrameData;
                _frameData[_rSyncIdx.get()].Data = _readFrameData.OutCmd.FrameData;
                // set available bit
                FrameData[_rSyncIdx.get()].Available = true;
                _frameData[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                // write the RC data back to reset DataChanged on the RC (spec 5.6.7.4.2)
                if (AxesGroup.State.RobotData.RCSupportedFunctions.WriteFrameData) {  // -> jump to after startup
                    _rStep.set(30);
                } else {
                    _rStep.set(10);
                }
            } else {
                // check error ?
                if (_readFrameData.Error) {
                    ErrorID = _readFrameData.ErrorID;
                    ErrorAddTxt = _readFrameData.ErrorAddTxt;
                    // reset available bit
                    FrameData[_rSyncIdx.get()].Available = false;
                    _frameData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }

        // ------------------------------------------
        // Write data from PLC to RC
        // ------------------------------------------
        case 30: {
            if ((!_writeFrameData.Busy) && (!_writeFrameData.Error)) {
                // set command parameter
                _writeFrameData.ParCmd.FrameNo = _rSyncIdx.get();
                _writeFrameData.ParCmd.FrameData = FrameData[_rSyncIdx.get()].Data;
                // execute command
                _writeFrameData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeFrameData.Error) {
                    ErrorID = _writeFrameData.ErrorID;
                    ErrorAddTxt = _writeFrameData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }

        case 31: {
            if (((!_writeFrameData.Busy) && (!_writeFrameData.Error)) && _writeFrameData.Done) {
                // execute command
                _writeFrameData.Execute = false;
                // update internal frame data
                _frameData[_rSyncIdx.get()] = FrameData[_rSyncIdx.get()];
                // set available bit
                FrameData[_rSyncIdx.get()].Available = true;
                _frameData[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup;
            } else {
                // check error ?
                if (_writeFrameData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    FrameData[_rSyncIdx.get()].Available = false;
                    _frameData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD), false);
                }
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_stepCmd));
            break;
        }
    }
}

void MC_RobotTaskFB::HandleSyncLoadData(::srci::AxesGroup& AxesGroup, ArrayRef<Load> LoadData) {
    // Internal step counter name
    STRING<80> _stepName = STRING<80>();
    // Internal reference to step counter
    Ref<DINT> _rStep = Ref<DINT>();
    // Internal reference to timer
    TON* _rTimer = nullptr;
    // Internal reference to timeout
    Ref<TIME> _rTimeout = Ref<TIME>();
    // Internal reference to synchroniztion index
    Ref<USINT> _rSyncIdx = Ref<USINT>();
    // internal bit for condition found
    BOOL _found = false;
    // empty data set to reset all DataChanged bits
    AxesGroupStateDataChanged _dataChangedNone = AxesGroupStateDataChanged();
    // internal index for loops
    DINT _idx = 0;
    // internal Start index for loops
    USINT _idxStart = 0;
    // Set internal references
    _stepName = "_stepSyncLoadData = ";
    _rStep = Ref<DINT>(&_stepSyncLoadData);
    _rTimer = &_timerSyncLoadData;
    _rTimeout = Ref<TIME>(&_timeoutSyncLoadData);
    _rSyncIdx = Ref<USINT>(&_syncIdxLoadData);

    switch (_rStep.get()) {
        case 0: {
            // an invalid sync mode (warning of CheckParameterValid) -> no synchronization of the data set
            if (Both{(_parCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION) && (_parCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)] == SyncMode::NO_SYNCHRONIZATION), !this->SyncModesValid(_parCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)], _parCfg.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)])}.any()) {
                return;
            }

            // wait for initialisation done
            if (((AxesGroup.State.RobotData.RCSupportedFunctions.ReadLoadData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteLoadData) && AxesGroup.State.Initialized) && (!Error)) {
                // count check after the initialization (HighestXIndex of this connection)
                // Check More Data on RC than on PLC -> Synchronization not possible
                if (AxesGroup.State.ConfigurationData.HighestLoadIndex > AxesGroup.SystemData.LoadDataCount) {
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SYNC_LOAD_COUNT_RC_HIGHER_THAN_PLC), false);
                    return;
                }
                // Check PLC loads < RC Loads and SyncLoad enabled ?
                if ((AxesGroup.State.DataEnableSync.EnableSyncLoad == true) && (AxesGroup.Parameter.Rob.Parameter.HighestLoadIndex > LINT(AxesGroup.SystemData.LoadDataMax))) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_DATA_ARRAY_TOO_SHORT), true);
                }

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Start initial reading of LoadData from RC", "");

                // calculate start index !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.LoadDataMin), AxesGroup.State.UnifiedLoadIndex)));
                // init count of unsynchronized elements
                AxesGroup.State.SyncStatePlc.UnSyncNo.Load = 0;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            }
            break;
        }

        // Start read LoadData
        case 1: {
            if (((!_readLoadData.Busy) && (!_readLoadData.Error)) && (!_readLoadData.Done)) {
                // set command parameter
                _readLoadData.ParCmd.LoadNo = static_cast<INT>(_rSyncIdx.get());
                // execute command
                _readLoadData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readLoadData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), false);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait Loaddata read
        case 2: {
            if (((!_readLoadData.Busy) && (!_readLoadData.Error)) && _readLoadData.Done) {
                // reset execution
                _readLoadData.Execute = false;
                // set available bit
                _loadData[_rSyncIdx.get()].Available = true;
                LoadData[_rSyncIdx.get()].Available = true;
                // Copy data
                _loadData[_rSyncIdx.get()].Data = _readLoadData.OutCmd.LoadData;

                // Check Load data is equal ?
                if (!IsLoadDataEqual(_loadData[_rSyncIdx.get()].Data, LoadData[_rSyncIdx.get()].Data, true)) {
                    // Reset plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.Load = false;
                    // Set data changed flag
                    AxesGroup.State.DataChanged.Load[_rSyncIdx.get()] = true;
                    // inc count of unsynchronised plc Loads
                    AxesGroup.State.SyncStatePlc.UnSyncNo.Load = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Load + 1);

                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Detected a difference in Load[{1}] between PLC and RC", INT_TO_STRING(_rSyncIdx.get()));

                    // Check synchronisation is enabled ?
                    if (!AxesGroup.State.DataEnableSync.EnableSyncLoad) {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_SYNC_LOAD_DATA_DISABLED), false);
                    }

                    // Check user interaction needed ?
                    if (AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.Load) {
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_NUMBER_SYNC_ERROR), false);
                    }
                }

                // Check all Loads read ?
                if (_rSyncIdx.get() < AxesGroup.State.UnifiedLoadIndex) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc Load index
                    _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1));
                    // dec step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 1));
                } else {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
                }
            } else {
                // check error ?
                if (_readLoadData.Error) {
                    // Set warning
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    LoadData[_rSyncIdx.get()].Available = false;
                    _loadData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Check synchronisation state ?
        case 3: {
            if ((AxesGroup.State.SyncStatePlc.UnSyncNo.Load == 0) || (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION)) {
                // Update bit for data in sync
                AxesGroup.State.SyncStatePlc.InSync.Load = AxesGroup.State.SyncStatePlc.UnSyncNo.Load == 0;
                // synchronization of the start-up phase finished
                AxesGroup.State.Synchronizing.Load = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization Startup Phase done", "");
            } else {
                // Check user interaction needed ?
                if (!AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.Load) {
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)]) {

                        case SyncMode::SERVER_TO_CLIENT: {
                            // Overwrite PLC data with RC data
                            {
                                const LINT end_1 = MIN<LINT>(AxesGroup.SystemData.LoadDataMax, LINT(RobotLibraryParameter::LOAD_MAX) - 1);
                                for (_idx = AxesGroup.SystemData.LoadDataMin; _idx <= end_1; ++_idx) {
                                    // Overwrite PLC data with RC data
                                    LoadData[_idx] = _loadData[_idx];
                                }
                            }

                            // Reset data changed flags
                            AxesGroup.State.DataChanged.Load = _dataChangedNone.Load;
                            // Reset Synchronizing flag
                            AxesGroup.State.Synchronizing.Load = false;
                            // Set plc in sync flag
                            AxesGroup.State.SyncStatePlc.InSync.Load = true;
                            // Reset count of unsynchronised plc Loads
                            AxesGroup.State.SyncStatePlc.UnSyncNo.Load = 0;
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(10);  // -> jump to after startup

                            // Create log entry
                            this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Loads triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            // Create log entry
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Applied the initial read Load data from RC", "");
                            break;
                        }

                        case SyncMode::CLIENT_TO_SERVER: {

                            // calculate start index
                            _idxStart = static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.LoadDataMin), AxesGroup.State.UnifiedLoadIndex));

                            // Check conflicts to solve ?
                            // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                            {
                                const LINT end_2 = AxesGroup.State.UnifiedLoadIndex;
                                for (_rSyncIdx.set(_idxStart); _rSyncIdx.get() <= end_2; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                                    if (AxesGroup.State.DataChanged.Load[_rSyncIdx.get()]) {
                                        _found = true;
                                        break;
                                    }
                                }
                            }

                            if (_found) {
                                // Reset plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.Load = false;
                                // Set Synchronizing flag
                                AxesGroup.State.Synchronizing.Load = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));  // -> write PLC data to RC
                                // Create log entry
                                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Load[{1}] triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            } else {
                                // Reset data changed flags
                                AxesGroup.State.DataChanged.Load = _dataChangedNone.Load;
                                // Reset Synchronizing flag
                                AxesGroup.State.Synchronizing.Load = false;
                                // Set plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.Load = true;
                                // Reset count of unsynchronised Loads
                                AxesGroup.State.SyncStatePlc.UnSyncNo.Load = 0;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(10);  // -> jump to after startup
                            }
                            break;
                        }
                        default: {
                            // invalid sync mode for startup
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_DATA_SYNC_MODE_INVALID), true);  // warning instead of the own error
                            break;
                        }
                    }
                } else {
                    // the user resolves the conflict with the write / read functions - read the RC data again
                    if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                        AxesGroup.State.DataChanged.Load = _dataChangedNone.Load;
                        SetTimeout(_rTimeout.get(), _rTimer);
                        _rStep.set(0);  // -> read the RC data and compare again
                    }
                }
            }
            break;
        }

        // Start write Load data
        case 4: {
            if ((!_writeLoadData.Busy) && (!_writeLoadData.Error)) {
                // set command parameter
                _writeLoadData.ParCmd.LoadNo = _rSyncIdx.get();
                _writeLoadData.ParCmd.LoadData = LoadData[_rSyncIdx.get()].Data;
                // execute command
                _writeLoadData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeLoadData.Error) {
                    ErrorID = _writeLoadData.ErrorID;
                    ErrorAddTxt = _writeLoadData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait Load data written ?
        case 5: {
            if (((!_writeLoadData.Busy) && (!_writeLoadData.Error)) && _writeLoadData.Done) {
                // execute command
                _writeLoadData.Execute = false;
                // apply Load data to internal Load data
                _loadData[_rSyncIdx.get()] = LoadData[_rSyncIdx.get()];
                // reset data changed bit
                AxesGroup.State.DataChanged.Load[_rSyncIdx.get()] = false;
                // dec count of unsynchronised Loads
                AxesGroup.State.SyncStatePlc.UnSyncNo.Load = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Load - 1);
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // dec step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
            } else {
                // check error ?
                if (_writeLoadData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // refused by the RC -> warning, go on with the next entry
                    _writeLoadData.Execute = false;
                    _loadData[_rSyncIdx.get()] = LoadData[_rSyncIdx.get()];
                    AxesGroup.State.DataChanged.Load[_rSyncIdx.get()] = false;
                    AxesGroup.State.SyncStatePlc.UnSyncNo.Load = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Load - 1);
                    SetTimeout(_rTimeout.get(), _rTimer);
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // --------------------------------------------
        // SyncMode after startup :
        // --------------------------------------------
        case 10: {
            // compare also with NO_SYNCHRONIZATION (no transfer, see the CASE below)
            // reset count of unsynchronised Loads
            AxesGroup.State.SyncStatePlc.UnSyncNo.Load = 0;

            // calculate start index
            _idxStart = static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.LoadDataMin), AxesGroup.State.UnifiedLoadIndex));

            // Check all Load datas
            // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
            {
                const LINT end_3 = AxesGroup.State.UnifiedLoadIndex;
                for (_rSyncIdx.set(_idxStart); _rSyncIdx.get() <= end_3; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                    // compare Load data
                    AxesGroup.State.DataChanged.Load[_rSyncIdx.get()] = !IsLoadDataEqual(LoadData[_rSyncIdx.get()].Data, _loadData[_rSyncIdx.get()].Data, true);

                    // Check Load data changed ?
                    if (AxesGroup.State.DataChanged.Load[_rSyncIdx.get()]) {
                        // inc count of unsynchronised plc Loads
                        AxesGroup.State.SyncStatePlc.UnSyncNo.Load = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Load + 1);
                        // Create log entry
                        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Detected a local change of Load[{1}] on PLC, SyncTime = {2}", INT_TO_STRING(_rSyncIdx.get()), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                    }

                    // Update plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.Load = AxesGroup.State.SyncStatePlc.UnSyncNo.Load == 0;
                }
            }

            // Check synchronization is needed ?
            if ((!AxesGroup.State.SyncStatePlc.InSync.Load) != (!AxesGroup.State.SyncStateRc.InSync.Load)) {
                switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]) {
                    // NO_SYNCHRONIZATION
                    case SyncMode::NO_SYNCHRONIZATION: {
                        break;
                    }

                    // CLIENT_TO_SERVER
                    case SyncMode::CLIENT_TO_SERVER: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(11);
                        break;
                    }

                    // SERVER_TO_CLIENT
                    case SyncMode::SERVER_TO_CLIENT: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(12);
                        break;
                    }

                    // AUTOMATIC
                    case SyncMode::AUTOMATIC: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(13);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            } else {
                // datas changeḍ on both sides ? -> Warning
                if ((!AxesGroup.State.SyncStatePlc.InSync.Load) && (!AxesGroup.State.SyncStateRc.InSync.Load)) {
                    // CLIENT_TO_SERVER / SERVER_TO_CLIENT decide the direction also if both sides changed
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]) {
                        case SyncMode::CLIENT_TO_SERVER: {
                            _rStep.set(11);
                            break;
                        }
                        case SyncMode::SERVER_TO_CLIENT: {
                            _rStep.set(12);
                            break;
                        }
                        default: {
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_SYNC_BOTH_SIDES_CHANGED), true);
                            break;
                        }
                    }
                }
            }
            break;
        }

        // ------------------------------------------
        // SyncMode : CLIENT_TO_SERVER
        // ------------------------------------------
        case 11: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Load) {
                // calculate start index
                _idxStart = static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.LoadDataMin), AxesGroup.State.UnifiedLoadIndex));

                // search for changed index
                // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                {
                    const LINT end_4 = AxesGroup.State.UnifiedLoadIndex;
                    for (_rSyncIdx.set(_idxStart); _rSyncIdx.get() <= end_4; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Load[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Load[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Load) {
                // get changed index
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Load, AxesGroup.State.UnifiedLoadIndex)));  // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Load[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : SERVER_TO_CLIENT
        // ------------------------------------------
        case 12: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Load) {
                // calculate start index
                _idxStart = static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.LoadDataMin), AxesGroup.State.UnifiedLoadIndex));

                // search for changed index
                // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                {
                    const LINT end_5 = AxesGroup.State.UnifiedLoadIndex;
                    for (_rSyncIdx.set(_idxStart); _rSyncIdx.get() <= end_5; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Load[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(20);  // -> read RC data and write it to PLC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Load[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Load) {
                // get changed index
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Load, AxesGroup.State.UnifiedLoadIndex)));  // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Load[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : AUTOMATIC
        // ------------------------------------------
        case 13: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Load) {
                // calculate start index
                _idxStart = static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.LoadDataMin), AxesGroup.State.UnifiedLoadIndex));

                // search for changed index
                // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                {
                    const LINT end_6 = AxesGroup.State.UnifiedLoadIndex;
                    for (_rSyncIdx.set(_idxStart); _rSyncIdx.get() <= end_6; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Load[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Load[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Load) {
                // get changed index
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Load, AxesGroup.State.UnifiedLoadIndex)));  // !!! Attention : 0 is not allowed - LoadData starts with 1 !!!
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data an write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncLoadData: Synchronization of Load[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);  // was commented out
            break;
        }

        // ------------------------------------------
        // Read Data from RC and write it to PLC
        // ------------------------------------------
        case 20: {
            if ((!_readLoadData.Busy) && (!_readLoadData.Error)) {
                // set command parameter
                _readLoadData.ParCmd.LoadNo = static_cast<INT>(_rSyncIdx.get());
                // execute command
                _readLoadData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readLoadData.Error) {
                    ErrorID = _readLoadData.ErrorID;
                    ErrorAddTxt = _readLoadData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 21: {
            if (((!_readLoadData.Busy) && (!_readLoadData.Error)) && _readLoadData.Done) {
                // reset execution
                _readLoadData.Execute = false;
                // AUTOMATIC - the PLC data were changed while the RC data were read: the PLC
                // change is the most recent one and is written to the RC instead of being overwritten
                if ((AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Load[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC) && (!IsLoadDataEqual(LoadData[_rSyncIdx.get()].Data, _loadData[_rSyncIdx.get()].Data, true))) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // -> write PLC data to RC
                    _rStep.set(30);
                    return;
                }
                // update internal Load data
                LoadData[_rSyncIdx.get()].Data = _readLoadData.OutCmd.LoadData;
                _loadData[_rSyncIdx.get()].Data = _readLoadData.OutCmd.LoadData;
                // set available bit
                LoadData[_rSyncIdx.get()].Available = true;
                _loadData[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                // write the RC data back to reset DataChanged on the RC (spec 5.6.7.4.2)
                if (AxesGroup.State.RobotData.RCSupportedFunctions.WriteLoadData) {  // -> jump to after startup
                    _rStep.set(30);
                } else {
                    _rStep.set(10);
                }
            } else {
                // check error ?
                if (_readLoadData.Error) {
                    ErrorID = _readLoadData.ErrorID;
                    ErrorAddTxt = _readLoadData.ErrorAddTxt;
                    // reset available bit
                    LoadData[_rSyncIdx.get()].Available = false;
                    _loadData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // ------------------------------------------
        // Write data from PLC to RC
        // ------------------------------------------
        case 30: {
            if ((!_writeLoadData.Busy) && (!_writeLoadData.Error)) {
                // set command parameter
                _writeLoadData.ParCmd.LoadNo = _rSyncIdx.get();
                _writeLoadData.ParCmd.LoadData = LoadData[_rSyncIdx.get()].Data;
                // execute command
                _writeLoadData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeLoadData.Error) {
                    ErrorID = _writeLoadData.ErrorID;
                    ErrorAddTxt = _writeLoadData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 31: {
            if (((!_writeLoadData.Busy) && (!_writeLoadData.Error)) && _writeLoadData.Done) {
                // execute command
                _writeLoadData.Execute = false;
                // update internal Load data
                _loadData[_rSyncIdx.get()] = LoadData[_rSyncIdx.get()];
                // set available bit
                LoadData[_rSyncIdx.get()].Available = true;
                _loadData[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup;
            } else {
                // check error ?
                if (_writeLoadData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    LoadData[_rSyncIdx.get()].Available = false;
                    _loadData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_stepCmd));
            break;
        }
    }
}

void MC_RobotTaskFB::HandleSyncRobotDefaultDynamics(::srci::AxesGroup& AxesGroup, ::srci::DefaultDynamics& DefaultDynamics) {
    // Internal step counter name
    STRING<80> _stepName = STRING<80>();
    // Internal reference to step counter
    Ref<DINT> _rStep = Ref<DINT>();
    // Internal reference to timer
    TON* _rTimer = nullptr;
    // Internal reference to timeout
    Ref<TIME> _rTimeout = Ref<TIME>();
    // Internal reference to synchroniztion index
    Ref<USINT> _rSyncIdx = Ref<USINT>();
    // internal bit for condition found
    BOOL _found = false;
    // empty data set to reset all DataChanged bits
    AxesGroupStateDataChanged _dataChangedNone = AxesGroupStateDataChanged();
    // Set internal references
    _stepName = "_stepSyncDefaultDynamics = ";
    _rStep = Ref<DINT>(&_stepSyncDefaultDynamics);
    _rTimer = &_timerSyncDefaultDynamics;
    _rTimeout = Ref<TIME>(&_timeoutSyncDefaultDynamics);

    switch (_rStep.get()) {
        case 0: {
            // an invalid sync mode (warning of CheckParameterValid) -> no synchronization of the data set
            if (Both{(_parCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION) && (_parCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)] == SyncMode::NO_SYNCHRONIZATION), !this->SyncModesValid(_parCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)], _parCfg.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)])}.any()) {
                return;
            }

            // wait for initialisation done
            if (((AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotDefaultDynamics && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotDefaultDynamics) && AxesGroup.State.Initialized) && (!Error)) {
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Start initial reading of DefaultDynamics from RC", "");

                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            }
            break;
        }

        // Start read DefaultDynamics
        case 1: {
            if (((!_readRobotDefaultDynamics.Busy) && (!_readRobotDefaultDynamics.Error)) && (!_readRobotDefaultDynamics.Done)) {
                // execute command
                _readRobotDefaultDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readRobotDefaultDynamics.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), false);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait DefaultDynamics read
        case 2: {
            if (((!_readRobotDefaultDynamics.Busy) && (!_readRobotDefaultDynamics.Error)) && _readRobotDefaultDynamics.Done) {
                // reset execution
                _readRobotDefaultDynamics.Execute = false;
                // Copy data
                _defaultDynamics = _readRobotDefaultDynamics.OutCmd.DynamicValues;
                // Set plc in sync flag
                AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = true;
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));

                // Check DefaultDynamics data is equal ?
                if (!IsDefaultDynamicsEqual(_defaultDynamics, DefaultDynamics, true)) {
                    // Reset plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = false;
                    // Set data changed flag
                    AxesGroup.State.DataChanged.DefaultDynamics = true;
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);

                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Detected a difference in DefaultDynamics between PLC and RC", "");

                    // Check synchronisation is enabled ?
                    if (!AxesGroup.State.DataEnableSync.EnableSyncDefaultDynamics) {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_SYNC_DEFAULT_DYNAMICS_DISABLED), false);
                    }

                    // Check user interaction needed ?
                    if (AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.DefaultDynamics) {
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_ERROR), false);
                    }
                }
            } else {
                // check error ?
                if (_readRobotDefaultDynamics.Error) {
                    // Set warning
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Check synchronisation state ?
        case 3: {
            if ((!AxesGroup.State.DataChanged.DefaultDynamics) || (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION)) {
                // Update bit for data in sync
                AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = !AxesGroup.State.DataChanged.DefaultDynamics;
                // synchronization of the start-up phase finished
                AxesGroup.State.Synchronizing.DefaultDynamics = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization Startup Phase done", "");
            } else {
                // Check user interaction needed ?
                if (!AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.DefaultDynamics) {
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)]) {

                        case SyncMode::SERVER_TO_CLIENT: {
                            // Overwrite PLC data with RC data
                            DefaultDynamics = _defaultDynamics;
                            // Reset data changed flags
                            AxesGroup.State.DataChanged.DefaultDynamics = _dataChangedNone.DefaultDynamics;
                            // Reset Synchronizing flag
                            AxesGroup.State.Synchronizing.DefaultDynamics = false;
                            // Set plc in sync flag
                            AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = true;
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(10);  // -> jump to after startup

                            // Create log entry
                            this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by StartUp-Compare, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            // Create log entry
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Applied the initial read DefaultDynamics from RC", "");
                            break;
                        }

                        case SyncMode::CLIENT_TO_SERVER: {

                            if (AxesGroup.State.DataChanged.DefaultDynamics) {
                                // Reset plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = false;
                                // Set Synchronizing flag
                                AxesGroup.State.Synchronizing.DefaultDynamics = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));  // -> write PLC data to RC
                                // Create log entry
                                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by StartUp-Compare, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            } else {
                                // Reset data changed flags
                                AxesGroup.State.DataChanged.DefaultDynamics = _dataChangedNone.DefaultDynamics;
                                // Reset Synchronizing flag
                                AxesGroup.State.Synchronizing.DefaultDynamics = false;
                                // Set plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(10);  // -> jump to after startup
                            }
                            break;
                        }
                        default: {
                            // invalid sync mode for startup
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_MODE_INVALID), true);  // warning instead of the own error
                            break;
                        }
                    }
                } else {
                    // the user resolves the conflict with the write / read functions - read the RC data again
                    if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                        AxesGroup.State.DataChanged.DefaultDynamics = _dataChangedNone.DefaultDynamics;
                        SetTimeout(_rTimeout.get(), _rTimer);
                        _rStep.set(0);  // -> read the RC data and compare again
                    }
                }
            }
            break;
        }

        // Start write DefaultDynamics data
        case 4: {
            if ((!_writeRobotDefaultDynamics.Busy) && (!_writeRobotDefaultDynamics.Error)) {
                // set command parameter
                _writeRobotDefaultDynamics.ParCmd.DynamicValues = DefaultDynamics;
                // execute command
                _writeRobotDefaultDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeRobotDefaultDynamics.Error) {
                    ErrorID = _writeRobotDefaultDynamics.ErrorID;
                    ErrorAddTxt = _writeRobotDefaultDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait DefaultDynamics data written ?
        case 5: {
            if (((!_writeRobotDefaultDynamics.Busy) && (!_writeRobotDefaultDynamics.Error)) && _writeRobotDefaultDynamics.Done) {
                // execute command
                _writeRobotDefaultDynamics.Execute = false;
                // apply DefaultDynamics data to internal DefaultDynamics data
                _defaultDynamics = DefaultDynamics;
                // reset data changed bit
                AxesGroup.State.DataChanged.DefaultDynamics = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // dec step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
            } else {
                // check error ?
                if (_writeRobotDefaultDynamics.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // refused by the RC -> warning, go on with the next entry
                    _writeRobotDefaultDynamics.Execute = false;
                    _defaultDynamics = DefaultDynamics;
                    AxesGroup.State.DataChanged.DefaultDynamics = false;
                    SetTimeout(_rTimeout.get(), _rTimer);
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // --------------------------------------------
        // SyncMode after startup :
        // --------------------------------------------
        case 10: {
            // compare also with NO_SYNCHRONIZATION (no transfer, see the CASE below)
            // compare DefaultDynamics data
            AxesGroup.State.DataChanged.DefaultDynamics = !IsDefaultDynamicsEqual(DefaultDynamics, _defaultDynamics, true);

            // Check DefaultDynamics data changed ?
            if (AxesGroup.State.DataChanged.DefaultDynamics) {
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Detected a local change of DefaultDynamics on PLC, SyncTime = {1}", SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
            }

            // Update plc in sync flag
            AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = !AxesGroup.State.DataChanged.DefaultDynamics;

            // Check synchronization is needed ?
            if ((!AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics) != (!AxesGroup.State.SyncStateRc.InSync.DefaultDynamics)) {
                switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]) {
                    // NO_SYNCHRONIZATION
                    case SyncMode::NO_SYNCHRONIZATION: {
                        break;
                    }

                    // CLIENT_TO_SERVER
                    case SyncMode::CLIENT_TO_SERVER: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(11);
                        break;
                    }

                    // SERVER_TO_CLIENT
                    case SyncMode::SERVER_TO_CLIENT: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(12);
                        break;
                    }

                    // AUTOMATIC
                    case SyncMode::AUTOMATIC: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(13);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            } else {
                // datas changeḍ on both sides ? -> Warning
                if ((!AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics) && (!AxesGroup.State.SyncStateRc.InSync.DefaultDynamics)) {
                    // CLIENT_TO_SERVER / SERVER_TO_CLIENT decide the direction also if both sides changed
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]) {
                        case SyncMode::CLIENT_TO_SERVER: {
                            _rStep.set(11);
                            break;
                        }
                        case SyncMode::SERVER_TO_CLIENT: {
                            _rStep.set(12);
                            break;
                        }
                        default: {
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_BOTH_SIDES_CHANGED), true);
                            break;
                        }
                    }
                }
            }
            break;
        }

        // ------------------------------------------
        // SyncMode : CLIENT_TO_SERVER
        // ------------------------------------------
        case 11: {
            if (!AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.DefaultDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : SERVER_TO_CLIENT
        // ------------------------------------------
        case 12: {
            if (!AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.DefaultDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : AUTOMATIC
        // ------------------------------------------
        case 13: {
            if (!AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.DefaultDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data an write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncDefaultDynamics: Synchronization of DefaultDynamics triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);  // was commented out
            break;
        }

        // ------------------------------------------
        // Read Data from RC and write it to PLC
        // ------------------------------------------
        case 20: {
            if ((!_readRobotDefaultDynamics.Busy) && (!_readRobotDefaultDynamics.Error)) {
                // execute command
                _readRobotDefaultDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readRobotDefaultDynamics.Error) {
                    ErrorID = _readRobotDefaultDynamics.ErrorID;
                    ErrorAddTxt = _readRobotDefaultDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 21: {
            if (((!_readRobotDefaultDynamics.Busy) && (!_readRobotDefaultDynamics.Error)) && _readRobotDefaultDynamics.Done) {
                // reset execution
                _readRobotDefaultDynamics.Execute = false;
                // AUTOMATIC - the PLC data were changed while the RC data were read: the PLC
                // change is the most recent one and is written to the RC instead of being overwritten
                if ((AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC) && (!IsDefaultDynamicsEqual(DefaultDynamics, _defaultDynamics, true))) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // -> write PLC data to RC
                    _rStep.set(30);
                    return;
                }
                // update internal DefaultDynamics data
                DefaultDynamics = _readRobotDefaultDynamics.OutCmd.DynamicValues;
                _defaultDynamics = _readRobotDefaultDynamics.OutCmd.DynamicValues;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                // write the RC data back to reset DataChanged on the RC (spec 5.6.7.4.2)
                if (AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotDefaultDynamics) {  // -> jump to after startup
                    _rStep.set(30);
                } else {
                    _rStep.set(10);
                }
            } else {
                // check error ?
                if (_readRobotDefaultDynamics.Error) {
                    ErrorID = _readRobotDefaultDynamics.ErrorID;
                    ErrorAddTxt = _readRobotDefaultDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // ------------------------------------------
        // Write data from PLC to RC
        // ------------------------------------------
        case 30: {
            if ((!_writeRobotDefaultDynamics.Busy) && (!_writeRobotDefaultDynamics.Error)) {
                // set command parameter
                _writeRobotDefaultDynamics.ParCmd.DynamicValues = DefaultDynamics;
                // execute command
                _writeRobotDefaultDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeRobotDefaultDynamics.Error) {
                    ErrorID = _writeRobotDefaultDynamics.ErrorID;
                    ErrorAddTxt = _writeRobotDefaultDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 31: {
            if (((!_writeRobotDefaultDynamics.Busy) && (!_writeRobotDefaultDynamics.Error)) && _writeRobotDefaultDynamics.Done) {
                // execute command
                _writeRobotDefaultDynamics.Execute = false;
                // update internal DefaultDynamics data
                _defaultDynamics = DefaultDynamics;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup;
            } else {
                // check error ?
                if (_writeRobotDefaultDynamics.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_DEFAULT_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_stepCmd));
            break;
        }
    }
}

void MC_RobotTaskFB::HandleSyncRobotReferenceDynamics(::srci::AxesGroup& AxesGroup, ::srci::ReferenceDynamics& ReferenceDynamics) {
    // Internal step counter name
    STRING<80> _stepName = STRING<80>();
    // Internal reference to step counter
    Ref<DINT> _rStep = Ref<DINT>();
    // Internal reference to timer
    TON* _rTimer = nullptr;
    // Internal reference to timeout
    Ref<TIME> _rTimeout = Ref<TIME>();
    // Internal reference to synchroniztion index
    Ref<USINT> _rSyncIdx = Ref<USINT>();
    // internal bit for condition found
    BOOL _found = false;
    // empty data set to reset all DataChanged bits
    AxesGroupStateDataChanged _dataChangedNone = AxesGroupStateDataChanged();
    // Set internal references
    _stepName = "_stepSyncReferenceDynamics = ";
    _rStep = Ref<DINT>(&_stepSyncReferenceDynamics);
    _rTimer = &_timerSyncReferenceDynamics;
    _rTimeout = Ref<TIME>(&_timeoutSyncReferenceDynamics);

    switch (_rStep.get()) {
        case 0: {
            // an invalid sync mode (warning of CheckParameterValid) -> no synchronization of the data set
            if (Both{(_parCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION) && (_parCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)] == SyncMode::NO_SYNCHRONIZATION), !this->SyncModesValid(_parCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)], _parCfg.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)])}.any()) {
                return;
            }

            // wait for initialisation done
            if (((AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotReferenceDynamics && AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotReferenceDynamics) && AxesGroup.State.Initialized) && (!Error)) {
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Start initial reading of ReferenceDynamics from RC", "");

                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            }
            break;
        }

        // Start read ReferenceDynamics
        case 1: {
            if (((!_readRobotReferenceDynamics.Busy) && (!_readRobotReferenceDynamics.Error)) && (!_readRobotReferenceDynamics.Done)) {
                // execute command
                _readRobotReferenceDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readRobotReferenceDynamics.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), false);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait ReferenceDynamics read
        case 2: {
            if (((!_readRobotReferenceDynamics.Busy) && (!_readRobotReferenceDynamics.Error)) && _readRobotReferenceDynamics.Done) {
                // reset execution
                _readRobotReferenceDynamics.Execute = false;
                // Copy data
                _referenceDynamics = _readRobotReferenceDynamics.OutCmd.DynamicValues;
                // Set plc in sync flag
                AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = true;
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));

                // Check ReferenceDynamics data is equal ?
                if (!IsReferenceDynamicsEqual(_referenceDynamics, ReferenceDynamics, true)) {
                    // Reset plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = false;
                    // Set data changed flag
                    AxesGroup.State.DataChanged.ReferenceDynamics = true;
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);

                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Detected a difference in ReferenceDynamics between PLC and RC", "");

                    // Check synchronisation is enabled ?
                    if (!AxesGroup.State.DataEnableSync.EnableSyncReferenceDynamics) {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_SYNC_REFERENCE_DYNAMICS_DISABLED), false);
                    }

                    // Check user interaction needed ?
                    if (AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.ReferenceDynamics) {
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_ERROR), false);
                    }
                }
            } else {
                // check error ?
                if (_readRobotReferenceDynamics.Error) {
                    // Set warning
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Check synchronisation state ?
        case 3: {
            if ((!AxesGroup.State.DataChanged.ReferenceDynamics) || (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION)) {
                // Update bit for data in sync
                AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = !AxesGroup.State.DataChanged.ReferenceDynamics;
                // synchronization of the start-up phase finished
                AxesGroup.State.Synchronizing.ReferenceDynamics = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization Startup Phase done", "");
            } else {
                // Check user interaction needed ?
                if (!AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.ReferenceDynamics) {
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)]) {

                        case SyncMode::SERVER_TO_CLIENT: {
                            // Overwrite PLC data with RC data
                            ReferenceDynamics = _referenceDynamics;
                            // Reset data changed flags
                            AxesGroup.State.DataChanged.ReferenceDynamics = _dataChangedNone.ReferenceDynamics;
                            // Reset Synchronizing flag
                            AxesGroup.State.Synchronizing.ReferenceDynamics = false;
                            // Set plc in sync flag
                            AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = true;
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(10);  // -> jump to after startup

                            // Create log entry
                            this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by StartUp-Compare, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            // Create log entry
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Applied the initial read ReferenceDynamics from RC", "");
                            break;
                        }

                        case SyncMode::CLIENT_TO_SERVER: {

                            if (AxesGroup.State.DataChanged.ReferenceDynamics) {
                                // Reset plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = false;
                                // Set Synchronizing flag
                                AxesGroup.State.Synchronizing.ReferenceDynamics = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));  // -> write PLC data to RC
                                // Create log entry
                                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by StartUp-Compare, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            } else {
                                // Reset data changed flags
                                AxesGroup.State.DataChanged.ReferenceDynamics = _dataChangedNone.ReferenceDynamics;
                                // Reset Synchronizing flag
                                AxesGroup.State.Synchronizing.ReferenceDynamics = false;
                                // Set plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(10);  // -> jump to after startup
                            }
                            break;
                        }
                        default: {
                            // invalid sync mode for startup
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_MODE_INVALID), true);  // warning instead of the own error
                            break;
                        }
                    }
                } else {
                    // the user resolves the conflict with the write / read functions - read the RC data again
                    if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                        AxesGroup.State.DataChanged.ReferenceDynamics = _dataChangedNone.ReferenceDynamics;
                        SetTimeout(_rTimeout.get(), _rTimer);
                        _rStep.set(0);  // -> read the RC data and compare again
                    }
                }
            }
            break;
        }

        // Start write ReferenceDynamics data
        case 4: {
            if ((!_writeRobotReferenceDynamics.Busy) && (!_writeRobotReferenceDynamics.Error)) {
                // set command parameter
                _writeRobotReferenceDynamics.ParCmd.DynamicValues = ReferenceDynamics;
                // execute command
                _writeRobotReferenceDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeRobotReferenceDynamics.Error) {
                    ErrorID = _writeRobotReferenceDynamics.ErrorID;
                    ErrorAddTxt = _writeRobotReferenceDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait ReferenceDynamics data written ?
        case 5: {
            if (((!_writeRobotReferenceDynamics.Busy) && (!_writeRobotReferenceDynamics.Error)) && _writeRobotReferenceDynamics.Done) {
                // execute command
                _writeRobotReferenceDynamics.Execute = false;
                // apply ReferenceDynamics data to internal ReferenceDynamics data
                _referenceDynamics = ReferenceDynamics;
                // reset data changed bit
                AxesGroup.State.DataChanged.ReferenceDynamics = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // dec step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
            } else {
                // check error ?
                if (_writeRobotReferenceDynamics.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // refused by the RC -> warning, go on with the next entry
                    _writeRobotReferenceDynamics.Execute = false;
                    _referenceDynamics = ReferenceDynamics;
                    AxesGroup.State.DataChanged.ReferenceDynamics = false;
                    SetTimeout(_rTimeout.get(), _rTimer);
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // --------------------------------------------
        // SyncMode after startup :
        // --------------------------------------------
        case 10: {
            // compare also with NO_SYNCHRONIZATION (no transfer, see the CASE below)
            // compare ReferenceDynamics data
            AxesGroup.State.DataChanged.ReferenceDynamics = !IsReferenceDynamicsEqual(ReferenceDynamics, _referenceDynamics, true);

            // Check ReferenceDynamics data changed ?
            if (AxesGroup.State.DataChanged.ReferenceDynamics) {
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Detected a local change of ReferenceDynamics on PLC, SyncTime = {1}", SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
            }

            // Update plc in sync flag
            AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = !AxesGroup.State.DataChanged.ReferenceDynamics;

            // Check synchronization is needed ?
            if ((!AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics) != (!AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics)) {
                switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]) {
                    // NO_SYNCHRONIZATION
                    case SyncMode::NO_SYNCHRONIZATION: {
                        break;
                    }

                    // CLIENT_TO_SERVER
                    case SyncMode::CLIENT_TO_SERVER: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(11);
                        break;
                    }

                    // SERVER_TO_CLIENT
                    case SyncMode::SERVER_TO_CLIENT: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(12);
                        break;
                    }

                    // AUTOMATIC
                    case SyncMode::AUTOMATIC: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(13);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            } else {
                // datas changeḍ on both sides ? -> Warning
                if ((!AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics) && (!AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics)) {
                    // CLIENT_TO_SERVER / SERVER_TO_CLIENT decide the direction also if both sides changed
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]) {
                        case SyncMode::CLIENT_TO_SERVER: {
                            _rStep.set(11);
                            break;
                        }
                        case SyncMode::SERVER_TO_CLIENT: {
                            _rStep.set(12);
                            break;
                        }
                        default: {
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_BOTH_SIDES_CHANGED), true);
                            break;
                        }
                    }
                }
            }
            break;
        }

        // ------------------------------------------
        // SyncMode : CLIENT_TO_SERVER
        // ------------------------------------------
        case 11: {
            if (!AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : SERVER_TO_CLIENT
        // ------------------------------------------
        case 12: {
            if (!AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : AUTOMATIC
        // ------------------------------------------
        case 13: {
            if (!AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data an write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncReferenceDynamics: Synchronization of ReferenceDynamics triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);  // was commented out
            break;
        }

        // ------------------------------------------
        // Read Data from RC and write it to PLC
        // ------------------------------------------
        case 20: {
            if ((!_readRobotReferenceDynamics.Busy) && (!_readRobotReferenceDynamics.Error)) {
                // execute command
                _readRobotReferenceDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readRobotReferenceDynamics.Error) {
                    ErrorID = _readRobotReferenceDynamics.ErrorID;
                    ErrorAddTxt = _readRobotReferenceDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 21: {
            if (((!_readRobotReferenceDynamics.Busy) && (!_readRobotReferenceDynamics.Error)) && _readRobotReferenceDynamics.Done) {
                // reset execution
                _readRobotReferenceDynamics.Execute = false;
                // AUTOMATIC - the PLC data were changed while the RC data were read: the PLC
                // change is the most recent one and is written to the RC instead of being overwritten
                if ((AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC) && (!IsReferenceDynamicsEqual(ReferenceDynamics, _referenceDynamics, true))) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // -> write PLC data to RC
                    _rStep.set(30);
                    return;
                }
                // update internal ReferenceDynamics data
                ReferenceDynamics = _readRobotReferenceDynamics.OutCmd.DynamicValues;
                _referenceDynamics = _readRobotReferenceDynamics.OutCmd.DynamicValues;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                // write the RC data back to reset DataChanged on the RC (spec 5.6.7.4.2)
                if (AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotReferenceDynamics) {  // -> jump to after startup
                    _rStep.set(30);
                } else {
                    _rStep.set(10);
                }
            } else {
                // check error ?
                if (_readRobotReferenceDynamics.Error) {
                    ErrorID = _readRobotReferenceDynamics.ErrorID;
                    ErrorAddTxt = _readRobotReferenceDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // ------------------------------------------
        // Write data from PLC to RC
        // ------------------------------------------
        case 30: {
            if ((!_writeRobotReferenceDynamics.Busy) && (!_writeRobotReferenceDynamics.Error)) {
                // set command parameter
                _writeRobotReferenceDynamics.ParCmd.DynamicValues = ReferenceDynamics;
                // execute command
                _writeRobotReferenceDynamics.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeRobotReferenceDynamics.Error) {
                    ErrorID = _writeRobotReferenceDynamics.ErrorID;
                    ErrorAddTxt = _writeRobotReferenceDynamics.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 31: {
            if (((!_writeRobotReferenceDynamics.Busy) && (!_writeRobotReferenceDynamics.Error)) && _writeRobotReferenceDynamics.Done) {
                // execute command
                _writeRobotReferenceDynamics.Execute = false;
                // update internal ReferenceDynamics data
                _referenceDynamics = ReferenceDynamics;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup;
            } else {
                // check error ?
                if (_writeRobotReferenceDynamics.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_REFERENCE_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_stepCmd));
            break;
        }
    }
}

void MC_RobotTaskFB::HandleSyncRobotSWLimits(::srci::AxesGroup& AxesGroup, ::srci::SWLimits& SWLimits) {
    // Internal step counter name
    STRING<80> _stepName = STRING<80>();
    // Internal reference to step counter
    Ref<DINT> _rStep = Ref<DINT>();
    // Internal reference to timer
    TON* _rTimer = nullptr;
    // Internal reference to timeout
    Ref<TIME> _rTimeout = Ref<TIME>();
    // empty data set to reset all DataChanged bits
    AxesGroupStateDataChanged _dataChangedNone = AxesGroupStateDataChanged();
    // Set internal references
    _stepName = "_stepSyncSWLimits = ";
    _rStep = Ref<DINT>(&_stepSyncSWLimits);
    _rTimer = &_timerSyncSWLimits;
    _rTimeout = Ref<TIME>(&_timeoutSyncSWLimits);

    switch (_rStep.get()) {
        case 0: {
            // an invalid sync mode (warning of CheckParameterValid) -> no synchronization of the data set
            if (Both{(_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION) && (_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)] == SyncMode::NO_SYNCHRONIZATION), !this->SyncModesValid(_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)], _parCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)])}.any()) {
                return;
            }

            // Check RC function for sync mode is available ?
            if (((AxesGroup.State.Initialized == true) && (AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotSWLimits == false)) && (((_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)] == SyncMode::CLIENT_TO_SERVER) || (_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)] == SyncMode::CLIENT_TO_SERVER)) || (_parCfg.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC))) {
                this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_MODE_INVALID), false);  // warning instead of the own error
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "HandleSyncRobotSWLimits: SyncMode needs WriteRobotSWLimits function which is not available on RC", "");
                return;
            }

            // wait for initialisation done
            // ReadRobotSwLimits is mandatory
            // (     AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotSWLimits ) AND // WriteRobotSwLimits is optional
            if ((AxesGroup.State.RobotData.RCSupportedFunctions.ReadRobotSWLimits && AxesGroup.State.Initialized) && (!Error)) {
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Start initial reading of SwLimits from RC", "");

                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            }
            break;
        }

        // Start read SwLimits
        case 1: {
            if (((!_readRobotSWLimits.Busy) && (!_readRobotSWLimits.Error)) && (!_readRobotSWLimits.Done)) {
                // execute command
                _readRobotSWLimits.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readRobotSWLimits.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), false);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait SwLimits read
        case 2: {
            if (((!_readRobotSWLimits.Busy) && (!_readRobotSWLimits.Error)) && _readRobotSWLimits.Done) {
                // reset execution
                _readRobotSWLimits.Execute = false;
                // Copy data
                _swLimits = _readRobotSWLimits.OutCmd.LimitValues;
                // Set plc in sync flag
                AxesGroup.State.SyncStatePlc.InSync.SwLimits = true;
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));

                // Check SwLimits data is equal ?
                if (!IsSwLimitsEqual(_swLimits, SWLimits, true)) {
                    // Reset plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.SwLimits = false;
                    // Set data changed flag
                    AxesGroup.State.DataChanged.SwLimits = true;
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);

                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Detected a difference in SwLimits between PLC and RC", "");

                    // Check synchronisation is enabled ?
                    if (!AxesGroup.State.DataEnableSync.EnableSyncSWLimits) {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_SYNC_SWLIMIT_DISABLED), false);
                    }

                    // Check user interaction needed ?
                    if (AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.SWLimits) {
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_ERROR), false);
                    }
                }
            } else {
                // check error ?
                if (_readRobotSWLimits.Error) {
                    // Set warning
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Check synchronisation state ?
        case 3: {
            if ((!AxesGroup.State.DataChanged.SwLimits) || (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION)) {
                // Update bit for data in sync
                AxesGroup.State.SyncStatePlc.InSync.SwLimits = !AxesGroup.State.DataChanged.SwLimits;
                // synchronization of the start-up phase finished
                AxesGroup.State.Synchronizing.SwLimits = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization Startup Phase done", "");
            } else {
                // Check user interaction needed ?
                if (!AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.SWLimits) {
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)]) {

                        case SyncMode::SERVER_TO_CLIENT: {
                            // Overwrite PLC data with RC data
                            SWLimits = _swLimits;
                            // Reset data changed flags
                            AxesGroup.State.DataChanged.SwLimits = _dataChangedNone.SwLimits;
                            // Reset Synchronizing flag
                            AxesGroup.State.Synchronizing.SwLimits = false;
                            // Set plc in sync flag
                            AxesGroup.State.SyncStatePlc.InSync.SwLimits = true;
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(10);  // -> jump to after startup

                            // Create log entry
                            this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by StartUp-Compare, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            // Create log entry
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Applied the initial read SwLimits from RC", "");
                            break;
                        }

                        case SyncMode::CLIENT_TO_SERVER: {

                            if (AxesGroup.State.DataChanged.SwLimits) {
                                // Reset plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.SwLimits = false;
                                // Set Synchronizing flag
                                AxesGroup.State.Synchronizing.SwLimits = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));  // -> write PLC data to RC
                                // Create log entry
                                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by StartUp-Compare, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            } else {
                                // Reset data changed flags
                                AxesGroup.State.DataChanged.SwLimits = _dataChangedNone.SwLimits;
                                // Reset Synchronizing flag
                                AxesGroup.State.Synchronizing.SwLimits = false;
                                // Set plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.SwLimits = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(10);  // -> jump to after startup
                            }
                            break;
                        }
                        default: {
                            // invalid sync mode for startup
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_MODE_INVALID), true);  // warning instead of the own error
                            break;
                        }
                    }
                } else {
                    // the user resolves the conflict with the write / read functions - read the RC data again
                    if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                        AxesGroup.State.DataChanged.SwLimits = _dataChangedNone.SwLimits;
                        SetTimeout(_rTimeout.get(), _rTimer);
                        _rStep.set(0);  // -> read the RC data and compare again
                    }
                }
            }
            break;
        }

        // Start write SwLimits data
        case 4: {
            if ((!_writeRobotSWLimits.Busy) && (!_writeRobotSWLimits.Error)) {
                // set command parameter
                _writeRobotSWLimits.ParCmd.LimitValues = SWLimits;
                _writeRobotSWLimits.ParCmd.ResetToFactoryDefaults = false;
                // execute command
                _writeRobotSWLimits.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeRobotSWLimits.Error) {
                    ErrorID = _writeRobotSWLimits.ErrorID;
                    ErrorAddTxt = _writeRobotSWLimits.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait SwLimits data written ?
        case 5: {
            if (((!_writeRobotSWLimits.Busy) && (!_writeRobotSWLimits.Error)) && _writeRobotSWLimits.Done) {
                // execute command
                _writeRobotSWLimits.Execute = false;
                // apply SwLimits data to internal SwLimits data
                _swLimits = SWLimits;
                // reset data changed bit
                AxesGroup.State.DataChanged.SwLimits = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // dec step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
            } else {
                // check error ?
                if (_writeRobotSWLimits.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // refused by the RC -> warning, go on with the next entry
                    _writeRobotSWLimits.Execute = false;
                    _swLimits = SWLimits;
                    AxesGroup.State.DataChanged.SwLimits = false;
                    SetTimeout(_rTimeout.get(), _rTimer);
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // --------------------------------------------
        // SyncMode after startup :
        // --------------------------------------------
        case 10: {
            // compare also with NO_SYNCHRONIZATION (no transfer, see the CASE below)
            // compare SwLimits data
            AxesGroup.State.DataChanged.SwLimits = !IsSwLimitsEqual(SWLimits, _swLimits, true);

            // Check SwLimits data changed ?
            if (AxesGroup.State.DataChanged.SwLimits) {
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Detected a local change of SwLimits on PLC, SyncTime = {1}", SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
            }

            // Update plc in sync flag
            AxesGroup.State.SyncStatePlc.InSync.SwLimits = !AxesGroup.State.DataChanged.SwLimits;

            // Check synchronization is needed ?
            if ((!AxesGroup.State.SyncStatePlc.InSync.SwLimits) != (!AxesGroup.State.SyncStateRc.InSync.SwLimits)) {
                switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]) {
                    // NO_SYNCHRONIZATION
                    case SyncMode::NO_SYNCHRONIZATION: {
                        break;
                    }

                    // CLIENT_TO_SERVER
                    case SyncMode::CLIENT_TO_SERVER: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(11);
                        break;
                    }

                    // SERVER_TO_CLIENT
                    case SyncMode::SERVER_TO_CLIENT: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(12);
                        break;
                    }

                    // AUTOMATIC
                    case SyncMode::AUTOMATIC: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(13);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            } else {
                // datas changeḍ on both sides ? -> Warning
                if ((!AxesGroup.State.SyncStatePlc.InSync.SwLimits) && (!AxesGroup.State.SyncStateRc.InSync.SwLimits)) {
                    // CLIENT_TO_SERVER / SERVER_TO_CLIENT decide the direction also if both sides changed
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]) {
                        case SyncMode::CLIENT_TO_SERVER: {
                            _rStep.set(11);
                            break;
                        }
                        case SyncMode::SERVER_TO_CLIENT: {
                            _rStep.set(12);
                            break;
                        }
                        default: {
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_BOTH_SIDES_CHANGED), true);
                            break;
                        }
                    }
                }
            }
            break;
        }

        // ------------------------------------------
        // SyncMode : CLIENT_TO_SERVER
        // ------------------------------------------
        case 11: {
            if (!AxesGroup.State.SyncStatePlc.InSync.SwLimits) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.SwLimits) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : SERVER_TO_CLIENT
        // ------------------------------------------
        case 12: {
            if (!AxesGroup.State.SyncStatePlc.InSync.SwLimits) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.SwLimits) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : AUTOMATIC
        // ------------------------------------------
        case 13: {
            if (!AxesGroup.State.SyncStatePlc.InSync.SwLimits) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by PLC, SyncMode = {1}, SyncTime = {2}, SyncDirection = PLC -> RC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.SwLimits) {
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data an write it to PLC

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncSwLimits: Synchronization of SwLimits triggered by RC, SyncMode = {1}, SyncTime = {2}, SyncDirection = RC -> PLC", SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);  // was commented out
            break;
        }

        // ------------------------------------------
        // Read Data from RC and write it to PLC
        // ------------------------------------------
        case 20: {
            if ((!_readRobotSWLimits.Busy) && (!_readRobotSWLimits.Error)) {
                // execute command
                _readRobotSWLimits.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readRobotSWLimits.Error) {
                    ErrorID = _readRobotSWLimits.ErrorID;
                    ErrorAddTxt = _readRobotSWLimits.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 21: {
            if (((!_readRobotSWLimits.Busy) && (!_readRobotSWLimits.Error)) && _readRobotSWLimits.Done) {
                // reset execution
                _readRobotSWLimits.Execute = false;
                // AUTOMATIC - the PLC data were changed while the RC data were read: the PLC
                // change is the most recent one and is written to the RC instead of being overwritten
                if ((AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.SWLimits[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC) && (!IsSwLimitsEqual(SWLimits, _swLimits, true))) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // -> write PLC data to RC
                    _rStep.set(30);
                    return;
                }
                // update internal SwLimits data
                SWLimits = _readRobotSWLimits.OutCmd.LimitValues;
                _swLimits = _readRobotSWLimits.OutCmd.LimitValues;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                // write the RC data back to reset DataChanged on the RC (spec 5.6.7.4.2)
                if (AxesGroup.State.RobotData.RCSupportedFunctions.WriteRobotSWLimits) {  // -> jump to after startup
                    _rStep.set(30);
                } else {
                    _rStep.set(10);
                }
            } else {
                // check error ?
                if (_readRobotSWLimits.Error) {
                    ErrorID = _readRobotSWLimits.ErrorID;
                    ErrorAddTxt = _readRobotSWLimits.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // ------------------------------------------
        // Write data from PLC to RC
        // ------------------------------------------
        case 30: {
            if ((!_writeRobotSWLimits.Busy) && (!_writeRobotSWLimits.Error)) {
                // set command parameter
                _writeRobotSWLimits.ParCmd.ResetToFactoryDefaults = false;
                _writeRobotSWLimits.ParCmd.LimitValues = SWLimits;
                // execute command
                _writeRobotSWLimits.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeRobotSWLimits.Error) {
                    ErrorID = _writeRobotSWLimits.ErrorID;
                    ErrorAddTxt = _writeRobotSWLimits.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 31: {
            if (((!_writeRobotSWLimits.Busy) && (!_writeRobotSWLimits.Error)) && _writeRobotSWLimits.Done) {
                // execute command
                _writeRobotSWLimits.Execute = false;
                // update internal SwLimits data
                _swLimits = SWLimits;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup;
            } else {
                // check error ?
                if (_writeRobotSWLimits.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SW_LIMITS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_stepCmd));
            break;
        }
    }
}

void MC_RobotTaskFB::HandleSyncToolData(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData) {
    // Internal step counter name
    STRING<80> _stepName = STRING<80>();
    // Internal reference to step counter
    Ref<DINT> _rStep = Ref<DINT>();
    // Internal reference to timer
    TON* _rTimer = nullptr;
    // Internal reference to timeout
    Ref<TIME> _rTimeout = Ref<TIME>();
    // Internal reference to synchroniztion index
    Ref<USINT> _rSyncIdx = Ref<USINT>();
    // internal bit for condition found
    BOOL _found = false;
    // empty data set to reset all DataChanged bits
    AxesGroupStateDataChanged _dataChangedNone = AxesGroupStateDataChanged();
    // internal index for loops
    DINT _idx = 0;
    // Set internal references
    _stepName = "_stepSyncToolData = ";
    _rStep = Ref<DINT>(&_stepSyncToolData);
    _rTimer = &_timerSyncToolData;
    _rTimeout = Ref<TIME>(&_timeoutSyncToolData);
    _rSyncIdx = Ref<USINT>(&_syncIdxToolData);

    switch (_rStep.get()) {
        case 0: {
            // an invalid sync mode (warning of CheckParameterValid) -> no synchronization of the data set
            if (Both{(_parCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION) && (_parCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)] == SyncMode::NO_SYNCHRONIZATION), !this->SyncModesValid(_parCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)], _parCfg.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)])}.any()) {
                return;
            }

            // wait for initialisation done
            if (((AxesGroup.State.RobotData.RCSupportedFunctions.ReadToolData && AxesGroup.State.RobotData.RCSupportedFunctions.WriteToolData) && AxesGroup.State.Initialized) && (!Error)) {
                // count check after the initialization (HighestXIndex of this connection)
                // Check More Data on RC than on PLC -> Synchronization not possible
                if (AxesGroup.State.ConfigurationData.HighestToolIndex > AxesGroup.SystemData.ToolDataCount) {
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SYNC_TOOL_COUNT_RC_HIGHER_THAN_PLC), false);
                    return;
                }
                // Check PLC tools < RC tools and SyncTool enabled ?
                if ((AxesGroup.State.DataEnableSync.EnableSyncTool == true) && (AxesGroup.Parameter.Rob.Parameter.HighestToolIndex > LINT(AxesGroup.SystemData.ToolDataMax))) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_DATA_ARRAY_TOO_SHORT), true);
                }

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Start initial reading of ToolData from RC", "");

                // init tool number
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, convert<USINT>(AxesGroup.SystemData.ToolDataMin), AxesGroup.State.UnifiedToolIndex)));  // index 0 is fixed on the RC
                // init count of unsynchronized elements
                AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = 0;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            }
            break;
        }

        // Start read ToolData
        case 1: {
            if (((!_readToolData.Busy) && (!_readToolData.Error)) && (!_readToolData.Done)) {
                // set command parameter
                _readToolData.ParCmd.ToolNo = static_cast<INT>(_rSyncIdx.get());
                // execute command
                _readToolData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readToolData.Error && (WarningID == to_int(RobotLibraryWarningIdEnum::NO_WARNING))) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait Tooldata read
        case 2: {
            if (((!_readToolData.Busy) && (!_readToolData.Error)) && _readToolData.Done) {
                // reset execution
                _readToolData.Execute = false;
                // set available bit
                _toolData[_rSyncIdx.get()].Available = true;
                ToolData[_rSyncIdx.get()].Available = true;
                // Copy data
                _toolData[_rSyncIdx.get()].Data = _readToolData.OutCmd.ToolData;

                // Check tool data is equal ?
                if (!IsToolDataEqual(_toolData[_rSyncIdx.get()].Data, ToolData[_rSyncIdx.get()].Data, true)) {
                    // Reset plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.Tool = false;
                    // Set data changed flag
                    AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()] = true;
                    // inc count of unsynchronised plc tools
                    AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Tool + 1);

                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Detected a difference in Tool[{1}] between PLC and RC", INT_TO_STRING(_rSyncIdx.get()));

                    // Check synchronisation is enabled ?
                    if ((!AxesGroup.State.DataEnableSync.EnableSyncTool) && (InfoID == to_int(RobotLibraryInfoIdEnum::NO_INFO))) {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_SYNC_TOOL_DATA_DISABLED), true);
                    }

                    // Check user interaction needed ?
                    if (AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.Tool && (WarningID == to_int(RobotLibraryWarningIdEnum::NO_WARNING))) {
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_NUMBER_SYNC_ERROR), true);
                    }
                }

                // Check all tools read ?
                if (_rSyncIdx.get() < AxesGroup.State.UnifiedToolIndex) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc tool index
                    _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1));
                    // dec step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 1));
                } else {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
                }
            } else {
                // check error ?
                if (_readToolData.Error) {
                    // Set warning
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    ToolData[_rSyncIdx.get()].Available = false;
                    _toolData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Check synchronisation state ?
        case 3: {
            if ((AxesGroup.State.SyncStatePlc.UnSyncNo.Tool == 0) || (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION)) {
                // Update bit for data in sync
                AxesGroup.State.SyncStatePlc.InSync.Tool = AxesGroup.State.SyncStatePlc.UnSyncNo.Tool == 0;
                // synchronization of the start-up phase finished
                AxesGroup.State.Synchronizing.Tool = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization Startup Phase done", "");
            } else {
                // Check user interaction needed ?
                if (!AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.Tool) {
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)]) {

                        case SyncMode::SERVER_TO_CLIENT: {
                            {
                                const LINT end_1 = MIN<LINT>(AxesGroup.SystemData.ToolDataMax, LINT(RobotLibraryParameter::TOOL_MAX) - 1);
                                for (_idx = AxesGroup.SystemData.ToolDataMin; _idx <= end_1; ++_idx) {
                                    // Overwrite PLC data with RC data
                                    ToolData[_idx] = _toolData[_idx];
                                }
                            }
                            // Reset data changed flags
                            AxesGroup.State.DataChanged.Tool = _dataChangedNone.Tool;
                            // Reset Synchronizing flag
                            AxesGroup.State.Synchronizing.Tool = false;
                            // Set plc in sync flag
                            AxesGroup.State.SyncStatePlc.InSync.Tool = true;
                            // Reset count of unsynchronised plc tools
                            AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = 0;
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(10);  // -> jump to after startup

                            // Create log entry
                            this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tools triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            // Create log entry
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Applied the initial read tool data from RC", "");
                            break;
                        }

                        case SyncMode::CLIENT_TO_SERVER: {

                            // Check conflicts to solve ?
                            // index 0 is fixed on the RC
                            {
                                const LINT end_2 = AxesGroup.State.UnifiedToolIndex;
                                for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_2; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                                    if (AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()]) {
                                        _found = true;
                                        break;
                                    }
                                }
                            }

                            if (_found) {
                                // Reset plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.Tool = false;
                                // Set Synchronizing flag
                                AxesGroup.State.Synchronizing.Tool = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));  // -> write PLC data to RC
                                // Create log entry
                                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tool[{1}] triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            } else {
                                // Reset data changed flags
                                AxesGroup.State.DataChanged.Tool = _dataChangedNone.Tool;
                                // Reset Synchronizing flag
                                AxesGroup.State.Synchronizing.Tool = false;
                                // Set plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.Tool = true;
                                // Reset count of unsynchronised tools
                                AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = 0;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(10);  // -> jump to after startup
                            }
                            break;
                        }
                        default: {
                            // invalid sync mode for startup
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_DATA_SYNC_MODE_INVALID), true);  // warning instead of the own error
                            break;
                        }
                    }
                } else {
                    // the user resolves the conflict with the write / read functions - read the RC data again
                    if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                        AxesGroup.State.DataChanged.Tool = _dataChangedNone.Tool;
                        SetTimeout(_rTimeout.get(), _rTimer);
                        _rStep.set(0);  // -> read the RC data and compare again
                    }
                }
            }
            break;
        }

        // Start write tool data
        case 4: {
            if ((!_writeToolData.Busy) && (!_writeToolData.Error)) {
                // set command parameter
                _writeToolData.ParCmd.ToolNo = _rSyncIdx.get();
                _writeToolData.ParCmd.ToolData = ToolData[_rSyncIdx.get()].Data;
                // execute command
                _writeToolData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeToolData.Error) {
                    ErrorID = _writeToolData.ErrorID;
                    ErrorAddTxt = _writeToolData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait tool data written ?
        case 5: {
            if (((!_writeToolData.Busy) && (!_writeToolData.Error)) && _writeToolData.Done) {
                // execute command
                _writeToolData.Execute = false;
                // apply tool data to internal tool data
                _toolData[_rSyncIdx.get()] = ToolData[_rSyncIdx.get()];
                // reset data changed bit
                AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()] = false;
                // dec count of unsynchronised tools
                AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Tool - 1);
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // dec step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
            } else {
                // check error ?
                if (_writeToolData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // refused by the RC -> warning, go on with the next entry
                    _writeToolData.Execute = false;
                    _toolData[_rSyncIdx.get()] = ToolData[_rSyncIdx.get()];
                    AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()] = false;
                    AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Tool - 1);
                    SetTimeout(_rTimeout.get(), _rTimer);
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // --------------------------------------------
        // SyncMode after startup :
        // --------------------------------------------
        case 10: {
            // compare also with NO_SYNCHRONIZATION (no transfer, see the CASE below)
            // reset count of unsynchronised tools
            AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = 0;

            // Check all tool datas
            // index 0 is fixed on the RC
            {
                const LINT end_3 = AxesGroup.State.UnifiedToolIndex;
                for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_3; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                    // compare tool data
                    AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()] = !IsToolDataEqual(ToolData[_rSyncIdx.get()].Data, _toolData[_rSyncIdx.get()].Data, true);

                    // Check Tool data changed ?
                    if (AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()]) {
                        // inc count of unsynchronised plc tools
                        AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.Tool + 1);
                        // Create log entry
                        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Detected a local change of Tool[{1}] on PLC, SyncTime = {2}", INT_TO_STRING(_rSyncIdx.get()), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                    }

                    // Update plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.Tool = AxesGroup.State.SyncStatePlc.UnSyncNo.Tool == 0;
                }
            }

            // Check synchronization is needed ?
            if ((!AxesGroup.State.SyncStatePlc.InSync.Tool) != (!AxesGroup.State.SyncStateRc.InSync.Tool)) {
                switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]) {
                    // NO_SYNCHRONIZATION
                    case SyncMode::NO_SYNCHRONIZATION: {
                        break;
                    }

                    // CLIENT_TO_SERVER
                    case SyncMode::CLIENT_TO_SERVER: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(11);
                        break;
                    }

                    // SERVER_TO_CLIENT
                    case SyncMode::SERVER_TO_CLIENT: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(12);
                        break;
                    }

                    // AUTOMATIC
                    case SyncMode::AUTOMATIC: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(13);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            } else {
                // datas changeḍ on both sides ? -> Warning
                if ((!AxesGroup.State.SyncStatePlc.InSync.Tool) && (!AxesGroup.State.SyncStateRc.InSync.Tool)) {
                    // CLIENT_TO_SERVER / SERVER_TO_CLIENT decide the direction also if both sides changed
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]) {
                        case SyncMode::CLIENT_TO_SERVER: {
                            _rStep.set(11);
                            break;
                        }
                        case SyncMode::SERVER_TO_CLIENT: {
                            _rStep.set(12);
                            break;
                        }
                        default: {
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_SYNC_BOTH_SIDES_CHANGED), true);
                            break;
                        }
                    }
                }
            }
            break;
        }

        // ------------------------------------------
        // SyncMode : CLIENT_TO_SERVER
        // ------------------------------------------
        case 11: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Tool) {
                // search for changed index
                // index 0 is fixed on the RC
                {
                    const LINT end_4 = AxesGroup.State.UnifiedToolIndex;
                    for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_4; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tool[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Tool) {
                // get changed index
                // index 0 is fixed on the RC
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Tool, AxesGroup.State.UnifiedToolIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tool[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : SERVER_TO_CLIENT
        // ------------------------------------------
        case 12: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Tool) {
                // search for changed index
                // index 0 is fixed on the RC
                {
                    const LINT end_5 = AxesGroup.State.UnifiedToolIndex;
                    for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_5; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(20);  // -> read RC data and write it to PLC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tool[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Tool) {
                // get changed index
                // index 0 is fixed on the RC
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Tool, AxesGroup.State.UnifiedToolIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tool[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : AUTOMATIC
        // ------------------------------------------
        case 13: {
            if (!AxesGroup.State.SyncStatePlc.InSync.Tool) {
                // search for changed index
                // index 0 is fixed on the RC
                {
                    const LINT end_6 = AxesGroup.State.UnifiedToolIndex;
                    for (_rSyncIdx.set(1); _rSyncIdx.get() <= end_6; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.Tool[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tool[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.Tool) {
                // get changed index
                // index 0 is fixed on the RC
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(1, AxesGroup.State.SyncStateRc.UnSyncNo.Tool, AxesGroup.State.UnifiedToolIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data an write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncToolData: Synchronization of Tool[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);  // was commented out
            break;
        }

        // ------------------------------------------
        // Read Data from RC and write it to PLC
        // ------------------------------------------
        case 20: {
            if ((!_readToolData.Busy) && (!_readToolData.Error)) {
                // set command parameter
                _readToolData.ParCmd.ToolNo = static_cast<INT>(_rSyncIdx.get());
                // execute command
                _readToolData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readToolData.Error) {
                    ErrorID = _readToolData.ErrorID;
                    ErrorAddTxt = _readToolData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 21: {
            if (((!_readToolData.Busy) && (!_readToolData.Error)) && _readToolData.Done) {
                // reset execution
                _readToolData.Execute = false;
                // AUTOMATIC - the PLC data were changed while the RC data were read: the PLC
                // change is the most recent one and is written to the RC instead of being overwritten
                if ((AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.Tool[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC) && (!IsToolDataEqual(ToolData[_rSyncIdx.get()].Data, _toolData[_rSyncIdx.get()].Data, true))) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // -> write PLC data to RC
                    _rStep.set(30);
                    return;
                }
                // update internal tool data
                ToolData[_rSyncIdx.get()].Data = _readToolData.OutCmd.ToolData;
                _toolData[_rSyncIdx.get()].Data = _readToolData.OutCmd.ToolData;
                // set available bit
                ToolData[_rSyncIdx.get()].Available = true;
                _toolData[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                // write the RC data back to reset DataChanged on the RC (spec 5.6.7.4.2)
                if (AxesGroup.State.RobotData.RCSupportedFunctions.WriteToolData) {  // -> jump to after startup
                    _rStep.set(30);
                } else {
                    _rStep.set(10);
                }
            } else {
                // check error ?
                if (_readToolData.Error) {
                    ErrorID = _readToolData.ErrorID;
                    ErrorAddTxt = _readToolData.ErrorAddTxt;
                    // reset available bit
                    ToolData[_rSyncIdx.get()].Available = false;
                    _toolData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // ------------------------------------------
        // Write data from PLC to RC
        // ------------------------------------------
        case 30: {
            if ((!_writeToolData.Busy) && (!_writeToolData.Error)) {
                // set command parameter
                _writeToolData.ParCmd.ToolNo = _rSyncIdx.get();
                _writeToolData.ParCmd.ToolData = ToolData[_rSyncIdx.get()].Data;
                // execute command
                _writeToolData.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeToolData.Error) {
                    ErrorID = _writeToolData.ErrorID;
                    ErrorAddTxt = _writeToolData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 31: {
            if (((!_writeToolData.Busy) && (!_writeToolData.Error)) && _writeToolData.Done) {
                // execute command
                _writeToolData.Execute = false;
                // update internal tool data
                _toolData[_rSyncIdx.get()] = ToolData[_rSyncIdx.get()];
                // set available bit
                ToolData[_rSyncIdx.get()].Available = true;
                _toolData[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup;
            } else {
                // check error ?
                if (_writeToolData.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    ToolData[_rSyncIdx.get()].Available = false;
                    _toolData[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_stepCmd));
            break;
        }
    }
}

void MC_RobotTaskFB::HandleSyncWorkArea(::srci::AxesGroup& AxesGroup, ArrayRef<RobotWorkArea> WorkAreas) {
    // Internal step counter name
    STRING<80> _stepName = STRING<80>();
    // Internal reference to step counter
    Ref<DINT> _rStep = Ref<DINT>();
    // Internal reference to timer
    TON* _rTimer = nullptr;
    // Internal reference to timeout
    Ref<TIME> _rTimeout = Ref<TIME>();
    // Internal reference to synchroniztion index
    Ref<USINT> _rSyncIdx = Ref<USINT>();
    // internal bit for condition found
    BOOL _found = false;
    // empty data set to reset all DataChanged bits
    AxesGroupStateDataChanged _dataChangedNone = AxesGroupStateDataChanged();
    // internal index for loops
    DINT _idx = 0;
    // Set internal references
    _stepName = "_stepSyncWorkArea = ";
    _rStep = Ref<DINT>(&_stepSyncWorkArea);
    _rTimer = &_timerSyncWorkArea;
    _rTimeout = Ref<TIME>(&_timeoutSyncWorkArea);
    _rSyncIdx = Ref<USINT>(&_syncIdxWorkArea);

    switch (_rStep.get()) {
        case 0: {
            // an invalid sync mode (warning of CheckParameterValid) -> no synchronization of the data set
            if (Both{(_parCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION) && (_parCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)] == SyncMode::NO_SYNCHRONIZATION), !this->SyncModesValid(_parCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)], _parCfg.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)])}.any()) {
                return;
            }

            // wait for initialisation done
            if (((AxesGroup.State.RobotData.RCSupportedFunctions.ReadWorkArea && AxesGroup.State.RobotData.RCSupportedFunctions.WriteWorkArea) && AxesGroup.State.Initialized) && (!Error)) {
                // count check after the initialization (HighestXIndex of this connection)
                // Check More Data on RC than on PLC -> Synchronization not possible
                if (AxesGroup.State.ConfigurationData.HighestWorkAreaIndex > AxesGroup.SystemData.WorkAreasCount) {
                    this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SYNC_WORKAREA_COUNT_RC_HIGHER_THAN_PLC), false);
                    return;
                }
                // Check PLC WorkAreas < RC WorkAreas and SyncWorkArea enabled ?
                if ((AxesGroup.State.DataEnableSync.EnableSyncWorkArea == true) && (AxesGroup.Parameter.Rob.Parameter.HighestWorkAreaIndex > LINT(AxesGroup.SystemData.WorkAreasMax))) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_ARRAY_TOO_SHORT), true);
                }

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Start initial reading of WorkArea from RC", "");

                // init WorkArea number
                _rSyncIdx.set(convert<USINT>(AxesGroup.SystemData.WorkAreasMin));
                // init count of unsynchronized elements
                AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = 0;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            }
            break;
        }

        // Start read WorkArea
        case 1: {
            if (((!_readWorkArea.Busy) && (!_readWorkArea.Error)) && (!_readWorkArea.Done)) {
                // set command parameter
                _readWorkArea.ParCmd.WorkAreaNo = _rSyncIdx.get();
                // execute command
                _readWorkArea.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readWorkArea.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), false);
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait WorkArea read
        case 2: {
            if (((!_readWorkArea.Busy) && (!_readWorkArea.Error)) && _readWorkArea.Done) {
                // reset execution
                _readWorkArea.Execute = false;
                // set available bit
                _workAreas[_rSyncIdx.get()].Available = true;
                WorkAreas[_rSyncIdx.get()].Available = true;
                // Copy data
                _workAreas[_rSyncIdx.get()].Data = _readWorkArea.OutCmd.WorkAreaData;

                // Check WorkArea data is equal ?
                if (!IsWorkAreaEqual(_workAreas[_rSyncIdx.get()].Data, WorkAreas[_rSyncIdx.get()].Data, true)) {
                    // Reset plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.WorkArea = false;
                    // Set data changed flag
                    AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()] = true;
                    // inc count of unsynchronised plc WorkAreas
                    AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea + 1);

                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Detected a difference in WorkArea[{1}] between PLC and RC", INT_TO_STRING(_rSyncIdx.get()));

                    // Check synchronisation is enabled ?
                    if (!AxesGroup.State.DataEnableSync.EnableSyncWorkArea) {
                        this->SetInfo(static_cast<WORD>(RobotLibraryInfoIdEnum::INFO_SYNC_WORK_AREA_DISABLED), false);
                    }

                    // Check user interaction needed ?
                    if (AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.WorkAreas) {
                        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_NUMBER_SYNC_ERROR), false);
                    }
                }

                // Check all WorkAreas read ?
                if (_rSyncIdx.get() < AxesGroup.State.UnifiedWorkAreaIndex) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc WorkArea index
                    _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1));
                    // dec step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 1));
                } else {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // inc step counter
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
                }
            } else {
                // check error ?
                if (_readWorkArea.Error) {
                    // Set warning
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    WorkAreas[_rSyncIdx.get()].Available = false;
                    _workAreas[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Check synchronisation state ?
        case 3: {
            if ((AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea == 0) || (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)] == SyncMode::NO_SYNCHRONIZATION)) {
                // Update bit for data in sync
                AxesGroup.State.SyncStatePlc.InSync.WorkArea = AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea == 0;
                // synchronization of the start-up phase finished
                AxesGroup.State.Synchronizing.WorkAreas = false;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup

                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization Startup Phase done", "");
            } else {
                // Check user interaction needed ?
                if (!AxesGroup.Parameter.Plc.Parameter.SyncUserInteraction.WorkAreas) {
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)]) {

                        case SyncMode::SERVER_TO_CLIENT: {
                            // Overwrite PLC data with RC data
                            {
                                const LINT end_1 = MIN<LINT>(AxesGroup.SystemData.WorkAreasMax, LINT(RobotLibraryParameter::WORK_AREAS_MAX) - 1);
                                for (_idx = AxesGroup.SystemData.WorkAreasMin; _idx <= end_1; ++_idx) {
                                    // Overwrite PLC data with RC data
                                    WorkAreas[_idx] = WorkAreas[_idx];
                                }
                            }

                            // Reset data changed flags
                            AxesGroup.State.DataChanged.WorkArea = _dataChangedNone.WorkArea;
                            // Reset Synchronizing flag
                            AxesGroup.State.Synchronizing.WorkAreas = false;
                            // Set plc in sync flag
                            AxesGroup.State.SyncStatePlc.InSync.WorkArea = true;
                            // Reset count of unsynchronised plc WorkAreas
                            AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = 0;
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(10);  // -> jump to after startup

                            // Create log entry
                            this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkAreas triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            // Create log entry
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Applied the initial read WorkArea data from RC", "");
                            break;
                        }

                        case SyncMode::CLIENT_TO_SERVER: {

                            // Check conflicts to solve ?
                            {
                                const LINT end_2 = AxesGroup.State.UnifiedWorkAreaIndex;
                                for (_rSyncIdx.set(0); _rSyncIdx.get() <= end_2; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                                    if (AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()]) {
                                        _found = true;
                                        break;
                                    }
                                }
                            }

                            if (_found) {
                                // Reset plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.WorkArea = false;
                                // Set Synchronizing flag
                                AxesGroup.State.Synchronizing.WorkAreas = true;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));  // -> write PLC data to RC
                                // Create log entry
                                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkArea[{1}] triggered by StartUp-Compare, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::DURING_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::DURING_START_UP));
                            } else {
                                // Reset data changed flags
                                AxesGroup.State.DataChanged.WorkArea = _dataChangedNone.WorkArea;
                                // Reset Synchronizing flag
                                AxesGroup.State.Synchronizing.WorkAreas = false;
                                // Set plc in sync flag
                                AxesGroup.State.SyncStatePlc.InSync.WorkArea = true;
                                // Reset count of unsynchronised WorkAreas
                                AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = 0;
                                // set timeout
                                SetTimeout(_rTimeout.get(), _rTimer);
                                // inc step counter
                                _rStep.set(10);  // -> jump to after startup
                            }
                            break;
                        }
                        default: {
                            // invalid sync mode for startup
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_MODE_INVALID), true);  // warning instead of the own error
                            break;
                        }
                    }
                } else {
                    // the user resolves the conflict with the write / read functions - read the RC data again
                    if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                        AxesGroup.State.DataChanged.WorkArea = _dataChangedNone.WorkArea;
                        SetTimeout(_rTimeout.get(), _rTimer);
                        _rStep.set(0);  // -> read the RC data and compare again
                    }
                }
            }
            break;
        }

        // Start write WorkArea data
        case 4: {
            if ((!_writeWorkArea.Busy) && (!_writeWorkArea.Error)) {
                // set command parameter
                _writeWorkArea.ParCmd.WorkAreaNo = _rSyncIdx.get();
                _writeWorkArea.ParCmd.WorkAreaData = WorkAreas[_rSyncIdx.get()].Data;
                // execute command
                _writeWorkArea.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeWorkArea.Error) {
                    ErrorID = _writeWorkArea.ErrorID;
                    ErrorAddTxt = _writeWorkArea.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // Wait WorkArea data written ?
        case 5: {
            if (((!_writeWorkArea.Busy) && (!_writeWorkArea.Error)) && _writeWorkArea.Done) {
                // execute command
                _writeWorkArea.Execute = false;
                // apply WorkArea data to internal WorkArea data
                _workAreas[_rSyncIdx.get()] = WorkAreas[_rSyncIdx.get()];
                // reset data changed bit
                AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()] = false;
                // dec count of unsynchronised WorkAreas
                AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea - 1);
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // dec step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
            } else {
                // check error ?
                if (_writeWorkArea.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // refused by the RC -> warning, go on with the next entry
                    _writeWorkArea.Execute = false;
                    _workAreas[_rSyncIdx.get()] = WorkAreas[_rSyncIdx.get()];
                    AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()] = false;
                    AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea - 1);
                    SetTimeout(_rTimeout.get(), _rTimer);
                    _rStep.set(static_cast<DINT>(LINT(_rStep.get()) - 2));
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // --------------------------------------------
        // SyncMode after startup :
        // --------------------------------------------
        case 10: {
            // compare also with NO_SYNCHRONIZATION (no transfer, see the CASE below)
            // reset count of unsynchronised WorkAreas
            AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = 0;

            // Check all WorkArea datas
            {
                const LINT end_3 = AxesGroup.State.UnifiedWorkAreaIndex;
                for (_rSyncIdx.set(0); _rSyncIdx.get() <= end_3; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                    // compare WorkArea data
                    AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()] = !IsWorkAreaEqual(WorkAreas[_rSyncIdx.get()].Data, _workAreas[_rSyncIdx.get()].Data, true);

                    // Check WorkArea data changed ?
                    if (AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()]) {
                        // inc count of unsynchronised plc WorkAreas
                        AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = static_cast<USINT>(AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea + 1);
                        // Create log entry
                        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Detected a local change of WorkArea[{1}] on PLC, SyncTime = {2}", INT_TO_STRING(_rSyncIdx.get()), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                    }

                    // Update plc in sync flag
                    AxesGroup.State.SyncStatePlc.InSync.WorkArea = AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea == 0;
                }
            }

            // Check synchronization is needed ?
            if ((!AxesGroup.State.SyncStatePlc.InSync.WorkArea) != (!AxesGroup.State.SyncStateRc.InSync.WorkArea)) {
                switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]) {
                    // NO_SYNCHRONIZATION
                    case SyncMode::NO_SYNCHRONIZATION: {
                        break;
                    }

                    // CLIENT_TO_SERVER
                    case SyncMode::CLIENT_TO_SERVER: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(11);
                        break;
                    }

                    // SERVER_TO_CLIENT
                    case SyncMode::SERVER_TO_CLIENT: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(12);
                        break;
                    }

                    // AUTOMATIC
                    case SyncMode::AUTOMATIC: {
                        // set timeout
                        SetTimeout(_rTimeout.get(), _rTimer);
                        // inc step counter
                        _rStep.set(13);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            } else {
                // datas changeḍ on both sides ? -> Warning
                if ((!AxesGroup.State.SyncStatePlc.InSync.WorkArea) && (!AxesGroup.State.SyncStateRc.InSync.WorkArea)) {
                    // CLIENT_TO_SERVER / SERVER_TO_CLIENT decide the direction also if both sides changed
                    switch (AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]) {
                        case SyncMode::CLIENT_TO_SERVER: {
                            _rStep.set(11);
                            break;
                        }
                        case SyncMode::SERVER_TO_CLIENT: {
                            _rStep.set(12);
                            break;
                        }
                        default: {
                            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_BOTH_SIDES_CHANGED), true);
                            break;
                        }
                    }
                }
            }
            break;
        }

        // ------------------------------------------
        // SyncMode : CLIENT_TO_SERVER
        // ------------------------------------------
        case 11: {
            if (!AxesGroup.State.SyncStatePlc.InSync.WorkArea) {
                // search for changed index
                {
                    const LINT end_4 = AxesGroup.State.UnifiedWorkAreaIndex;
                    for (_rSyncIdx.set(0); _rSyncIdx.get() <= end_4; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkArea[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.WorkArea) {
                // get changed index
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(0, AxesGroup.State.SyncStateRc.UnSyncNo.WorkArea, AxesGroup.State.UnifiedWorkAreaIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(30);  // -> write PLC data to RC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkArea[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : SERVER_TO_CLIENT
        // ------------------------------------------
        case 12: {
            if (!AxesGroup.State.SyncStatePlc.InSync.WorkArea) {
                // search for changed index
                {
                    const LINT end_5 = AxesGroup.State.UnifiedWorkAreaIndex;
                    for (_rSyncIdx.set(0); _rSyncIdx.get() <= end_5; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(20);  // -> read RC data and write it to PLC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkArea[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.WorkArea) {
                // get changed index
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(0, AxesGroup.State.SyncStateRc.UnSyncNo.WorkArea, AxesGroup.State.UnifiedWorkAreaIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data and write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkArea[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);
            break;
        }

        // ------------------------------------------
        // SyncMode : AUTOMATIC
        // ------------------------------------------
        case 13: {
            if (!AxesGroup.State.SyncStatePlc.InSync.WorkArea) {
                // search for changed index
                {
                    const LINT end_6 = AxesGroup.State.UnifiedWorkAreaIndex;
                    for (_rSyncIdx.set(0); _rSyncIdx.get() <= end_6; _rSyncIdx.set(static_cast<USINT>(_rSyncIdx.get() + 1))) {
                        if (AxesGroup.State.DataChanged.WorkArea[_rSyncIdx.get()]) {
                            // set timeout
                            SetTimeout(_rTimeout.get(), _rTimer);
                            // inc step counter
                            _rStep.set(30);  // -> write PLC data to RC
                            break;
                        }
                    }
                }

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkArea[{1}] triggered by PLC, SyncMode = {2}, SyncTime = {3}, SyncDirection = PLC -> RC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // Conflict triggered by RC ?
            if (!AxesGroup.State.SyncStateRc.InSync.WorkArea) {
                // get changed index
                _rSyncIdx.set(static_cast<USINT>(LIMIT<LINT>(0, AxesGroup.State.SyncStateRc.UnSyncNo.WorkArea, AxesGroup.State.UnifiedWorkAreaIndex)));
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(20);  // -> read RC data an write it to PLC

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "SyncWorkArea: Synchronization of WorkArea[{1}] triggered by RC, SyncMode = {2}, SyncTime = {3}, SyncDirection = RC -> PLC", INT_TO_STRING(_rSyncIdx.get()), SYNC_MODE_TO_STRING(AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)]), SYNC_TIME_TO_STRING(SyncTime::AFTER_START_UP));
                return;
            }

            // set timeout
            SetTimeout(_rTimeout.get(), _rTimer);
            // jump back
            _rStep.set(10);  // was commented out
            break;
        }

        // ------------------------------------------
        // Read Data from RC and write it to PLC
        // ------------------------------------------
        case 20: {
            if ((!_readWorkArea.Busy) && (!_readWorkArea.Error)) {
                // set command parameter
                _readWorkArea.ParCmd.WorkAreaNo = _rSyncIdx.get();
                // execute command
                _readWorkArea.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_readWorkArea.Error) {
                    ErrorID = _readWorkArea.ErrorID;
                    ErrorAddTxt = _readWorkArea.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 21: {
            if (((!_readWorkArea.Busy) && (!_readWorkArea.Error)) && _readWorkArea.Done) {
                // reset execution
                _readWorkArea.Execute = false;
                // AUTOMATIC - the PLC data were changed while the RC data were read: the PLC
                // change is the most recent one and is written to the RC instead of being overwritten
                if ((AxesGroup.Parameter.Plc.Parameter.SynchronizationModes.WorkAreas[to_int(SyncTime::AFTER_START_UP)] == SyncMode::AUTOMATIC) && (!IsWorkAreaEqual(WorkAreas[_rSyncIdx.get()].Data, _workAreas[_rSyncIdx.get()].Data, true))) {
                    // set timeout
                    SetTimeout(_rTimeout.get(), _rTimer);
                    // -> write PLC data to RC
                    _rStep.set(30);
                    return;
                }
                // update internal WorkArea data
                WorkAreas[_rSyncIdx.get()].Data = _readWorkArea.OutCmd.WorkAreaData;
                _workAreas[_rSyncIdx.get()].Data = _readWorkArea.OutCmd.WorkAreaData;
                // set available bit
                WorkAreas[_rSyncIdx.get()].Available = true;
                _workAreas[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                // write the RC data back to reset DataChanged on the RC (spec 5.6.7.4.2)
                if (AxesGroup.State.RobotData.RCSupportedFunctions.WriteWorkArea) {  // -> jump to after startup
                    _rStep.set(30);
                } else {
                    _rStep.set(10);
                }
            } else {
                // check error ?
                if (_readWorkArea.Error) {
                    ErrorID = _readWorkArea.ErrorID;
                    ErrorAddTxt = _readWorkArea.ErrorAddTxt;
                    // reset available bit
                    WorkAreas[_rSyncIdx.get()].Available = false;
                    _workAreas[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        // ------------------------------------------
        // Write data from PLC to RC
        // ------------------------------------------
        case 30: {
            if ((!_writeWorkArea.Busy) && (!_writeWorkArea.Error)) {
                // set command parameter
                _writeWorkArea.ParCmd.WorkAreaNo = _rSyncIdx.get();
                _writeWorkArea.ParCmd.WorkAreaData = WorkAreas[_rSyncIdx.get()].Data;
                // execute command
                _writeWorkArea.Execute = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(static_cast<DINT>(LINT(_rStep.get()) + 1));
            } else {
                // check error ?
                if (_writeWorkArea.Error) {
                    ErrorID = _writeWorkArea.ErrorID;
                    ErrorAddTxt = _writeWorkArea.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }

        case 31: {
            if (((!_writeWorkArea.Busy) && (!_writeWorkArea.Error)) && _writeWorkArea.Done) {
                // execute command
                _writeWorkArea.Execute = false;
                // update internal WorkArea data
                _workAreas[_rSyncIdx.get()] = WorkAreas[_rSyncIdx.get()];
                // set available bit
                WorkAreas[_rSyncIdx.get()].Available = true;
                _workAreas[_rSyncIdx.get()].Available = true;
                // set timeout
                SetTimeout(_rTimeout.get(), _rTimer);
                // inc step counter
                _rStep.set(10);  // -> jump to after startup;
            } else {
                // check error ?
                if (_writeWorkArea.Error) {
                    this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD), true);
                    // reset available bit
                    WorkAreas[_rSyncIdx.get()].Available = false;
                    _workAreas[_rSyncIdx.get()].Available = false;
                }

                // timeout exceeded ?
                if (CheckTimeout(_rTimer) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_rStep.get()));
                }
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT(_stepName, INT_TO_STRING(_stepCmd));
            break;
        }
    }
}

void MC_RobotTaskFB::HandleTelegramStateCtrl() {
    // Telegram Control
    // ----------------
    if (to_int(_lastTelegramControl) != GetHalfeByteLo(Telegram.PlcToRob.Header.AxesGroupID_Control)) {
        // Create log entry
        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::INFO, 0, "SRCI Interface control changed from {1} to {2}", TELEGRAM_CONTROL_TO_STRING(_lastTelegramControl), TELEGRAM_CONTROL_TO_STRING(static_cast<ControlHalfByte>(GetHalfeByteLo(Telegram.PlcToRob.Header.AxesGroupID_Control))));

        _lastTelegramControl = static_cast<ControlHalfByte>(GetHalfeByteLo(Telegram.PlcToRob.Header.AxesGroupID_Control));
    }

    // Telegram State
    // ----------------
    if (_lastTelegramState != Telegram.RobToPlc.Header.TelegramState) {
        // Create log entry
        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::INFO, 0, "SRCI Interface state changed from {1} to {2}", TELEGRAM_STATE_TO_STRING(_lastTelegramState), TELEGRAM_STATE_TO_STRING(Telegram.RobToPlc.Header.TelegramState));

        // Check Interface changed after being initialized ?
        if ((Enable && (_lastTelegramState == TelegramState::INITIALIZED)) && ((Telegram.RobToPlc.Header.TelegramState == TelegramState::READY_FOR_INITIALIZATION) || (Telegram.RobToPlc.Header.TelegramState == TelegramState::READY_TO_RESUME))) {
            // the error 16#80A7 (interface reset after the initialization) is set in OnCall
        }

        // apply new telegram state
        _lastTelegramState = Telegram.RobToPlc.Header.TelegramState;
    }
}

void MC_RobotTaskFB::HandleUserData(::srci::AxesGroup& AxesGroup, ::srci::UserData& UserData) {
    // Common
    UserData.LogLevel = LogLevel;

    UserData.PLCManufacturedID = _parCfg.Plc.Parameter.ManufacturedID;
    UserData.PLCOrderID = _parCfg.Plc.Parameter.OrderID;
    UserData.PLCSerialNumber = _parCfg.Plc.Parameter.SerialNumber;
    UserData.PLCFirmwareVersion = _parCfg.Plc.Parameter.FirmwareVersion;
    UserData.PLCInterfaceVersion = _parCfg.Plc.Parameter.InterfaceVersion;
    UserData.PLCLibraryVersion = RobotLibraryConstants::PLCLibraryVersion;

    // Communication
    UserData.LifeSignTimeOut = _parCfg.Com.LifeSignTimeOut;

    // Plc Parameter
    UserData.SynchronizationModes = _parCfg.Plc.Parameter.SynchronizationModes;
    UserData.EnableSync = SyncModesToDataEnableSync(_parCfg.Plc.Parameter.SynchronizationModes);

    // Robot Parameter
    UserData.DelayTime = _parCfg.Rob.Parameter.DelayTime;
    UserData.WaitForNrOfCmd = _parCfg.Rob.Parameter.WaitForNrOfCmd;
    UserData.WaitAtBlendingZone = _parCfg.Rob.Parameter.WaitAtBlendingZone;
    UserData.AllowSecSeqWhileSubprogram = _parCfg.Rob.Parameter.AllowSecSeqWhileSubprogram;
    UserData.AllowDynamicBlending = _parCfg.Rob.Parameter.AllowDynamicBlending;
    UserData.SyncReaction = static_cast<USINT>(_parCfg.Rob.Parameter.SyncReaction);
    UserData.SyncDelay = _parCfg.Rob.Parameter.SyncDelay;
    UserData.MessageLevel = _parCfg.Rob.Parameter.MessageLevel;

    // ReadRobotData
    UserData.RCManufacturer = AxesGroup.State.RobotData.RCManufacturer;
    UserData.RCOrderID = AxesGroup.State.RobotData.RCOrderID;
    UserData.RCSerialNumber = AxesGroup.State.RobotData.RCSerialNumber;
    UserData.RASerialNumber = AxesGroup.State.RobotData.RASerialNumber;
    UserData.RCFirmwareVersion = AxesGroup.State.RobotData.RCFirmwareVersion;

    UserData.RCInterpreterVersion = AxesGroup.State.RobotData.RCInterpreterVersionNumber;  // was characters 1/2/3 of the text

    UserData.AxisJointUsed = AxesGroup.State.RobotData.AxisJointUsed;
    UserData.AxisExternalUsed = AxesGroup.State.RobotData.AxisExternalUsed;
    UserData.AxisJointUnit = AxesGroup.State.RobotData.AxisJointUnit;
    UserData.AxisExternalUnit = AxesGroup.State.RobotData.AxisExternalUnit;
    UserData.RCSupportedFunctions = AxesGroup.State.RobotData.RCSupportedFunctions;

    UserData.BrakeTestRequired = AxesGroup.State.ConfigurationData.BrakeTestRequired;
    UserData.SafeReferencingRequired = AxesGroup.State.ConfigurationData.SafeReferencingRequired;
    UserData.SafeReferencingRequiredSoon = AxesGroup.State.ConfigurationData.SafeReferencingRequiredSoon;
    UserData.PathAccuracyMode = AxesGroup.State.ConfigurationData.PathAccuracyMode;
    UserData.AvoidSingularity = AxesGroup.State.ConfigurationData.AvoidSingularity;
    UserData.ConstantVelocitySupported = AxesGroup.State.ConfigurationData.ConstantVelocitySupported;
    UserData.StepModeExactStopActive = AxesGroup.State.ConfigurationData.StepModeExactStopActive;
    UserData.StepModeBlendingActive = AxesGroup.State.ConfigurationData.StepModeBlendingActive;
    UserData.AcceleratingSupported = AxesGroup.State.ConfigurationData.AcceleratingSupported;
    UserData.DeceleratingSupported = AxesGroup.State.ConfigurationData.DecceleratingSupported;

    UserData.Initialized = Initialized;
    UserData.Synchronized = Synchronized;

    // Cyclic data
    UserData.RCSRCIVersion = AxesGroup.Cyclic.RobToPlc.SRCIVersion;
    UserData.IsMoving = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.IsMoving;
    UserData.PrimarySequencePaused = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.PrimarySequencePaused;
    UserData.InPrimaryPos = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.InPrimaryPos;
    UserData.SecondarySequenceActive = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.SecondarySequenceActive;
    UserData.ErrorPending = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.ErrorPending;
    UserData.RestartInProgress = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.RestartInProgress;
    UserData.Enabled = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.Enabled;
    UserData.Idle = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.RaSequenceState == RaSequenceState::IDLE;
    UserData.Executing = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.RaSequenceState == RaSequenceState::EXECUTING;
    UserData.Interrupted = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.RaSequenceState == RaSequenceState::INTERRUPTED;
    UserData.IsBlending = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.IsBlending;
    UserData.OperationMode = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.OperationMode;
    UserData.CollisionDetectionEnabled = AxesGroup.Parameter.Rob.Parameter.CollisionDetectionEnabled;  // the status word bit is always FALSE
    UserData.CollisionDetected = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.CollisionDetected;
    UserData.RestartRequested = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.RestartRequested;
    UserData.Accelerating = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.Accelerating;
    UserData.Decelerating = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.Decelerating;
    UserData.ConstantVelocity = AxesGroup.Cyclic.RobToPlc.StatusRobotArm.ConstantVelocity;
    UserData.ActualOverride = PERCENT_UINT_TO_REAL(AxesGroup.Cyclic.RobToPlc.Override, false);

    // Cyclic optional data
    UserData.CartesianPosition = AxesGroup.CyclicOptional.RobToPlc.CartesianPosition;
    UserData.ExtCartesianPosition = AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt;
    UserData.JointPosition = AxesGroup.CyclicOptional.RobToPlc.JointPosition;
    UserData.ExtJointPosition = AxesGroup.CyclicOptional.RobToPlc.JointPositionExt;

    // Synchronizing
    UserData.ToolDataSynchronizing = AxesGroup.State.Synchronizing.Tool;
    UserData.FrameDataSynchronizing = AxesGroup.State.Synchronizing.Frame;
    UserData.LoadDataSynchronizing = AxesGroup.State.Synchronizing.Load;
    UserData.WorkAreaDataSynchronizing = AxesGroup.State.Synchronizing.WorkAreas;
    UserData.SWLimitsSynchronizing = AxesGroup.State.Synchronizing.SwLimits;
    UserData.DefaultDynamicsSynchronizing = AxesGroup.State.Synchronizing.DefaultDynamics;
    UserData.ReferenceDynamicsSynchronizing = AxesGroup.State.Synchronizing.ReferenceDynamics;

    UserData.ActivateTwoSequences = _parCfg.Com.TwoSequences;
    UserData.ReadingCartesianPosition = AxesGroup.State.ReadingCartesianPosition;
    UserData.ReadingExtCartesianPosition = AxesGroup.State.ReadingCartesianPositionExt;
    UserData.ReadingJointPosition = AxesGroup.State.ReadingJointPosition;
    UserData.ReadingExtJointPosition = AxesGroup.State.ReadingJointPositionExt;
}

void MC_RobotTaskFB::OnCall(::srci::AxesGroup& AxesGroup) {
    // map numeric value to enum, so that the corresponding message text is directly shown by the tooltip
    ErrorIdEnum = static_cast<RobotLibraryErrorIdEnum>(ErrorID);
    WarningIdEnum = static_cast<RobotLibraryWarningIdEnum>(WarningID);
    InfoIdEnum = static_cast<RobotLibraryInfoIdEnum>(InfoID);

    Error = HasError();

    // Check Payload and In/Out data size
    if ((ROBOT_IN_DATA_SIZE < 64U) || (ROBOT_OUT_DATA_SIZE < 64U)) {
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_LIBRARY_PARA), true);
        return;
    }

    // Check AxesGroupID valid
    if ((AxesGroupID < RobotLibraryConstants::AXES_GROUP_ID_MIN) || (AxesGroupID > RobotLibraryConstants::AXES_GROUP_ID_MAX)) {
        // client error of the specification (16#80AA, table 7-2) instead of the internal ID 3
        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_AXESGROUP_ID_INVALID_0x80AA), true);
        return;
    }

    // Reset flag for initialization / Synchronization
    if ((Initialized || Synchronized) && (AxesGroup.Cyclic.RobToPlc.TelegramState != TelegramState::INITIALIZED)) {
        // Reset initialized flag
        Initialized = false;
        // Reset Synchronized flag
        Synchronized = false;
        // Set error
        // reason of the loss of the initialization (table 7-2): RI error of the RC in the
        // telegram state (16#A1..16#AD), interface reset by the RC (16#80A7) or unknown (16#80A2)
        if ((AxesGroup.Cyclic.RobToPlc.TelegramState >= TelegramState::ERROR_161_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE) && (AxesGroup.Cyclic.RobToPlc.TelegramState <= TelegramState::ERROR_173_SERVER_CONNECTION_LOST)) {
            // connection to the communication partner lost (16#8AAD, table 7-2) instead of 16#00AD
            if (AxesGroup.Cyclic.RobToPlc.TelegramState == TelegramState::ERROR_173_SERVER_CONNECTION_LOST) {
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONNECTION_LOST), true);
            } else {
                this->SetError(static_cast<WORD>(AxesGroup.Cyclic.RobToPlc.TelegramState), true);
            }
            // Create log entry
            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Initialization lost: RI error {1} of the RC", TELEGRAM_STATE_TO_STRING(AxesGroup.Cyclic.RobToPlc.TelegramState));
        } else if ((AxesGroup.Cyclic.RobToPlc.TelegramState == TelegramState::READY_FOR_INITIALIZATION) || (AxesGroup.Cyclic.RobToPlc.TelegramState == TelegramState::READY_TO_RESUME)) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INTERFACE_WAS_RESET_AFTER_INIT_0x80A7), true);
            // Create log entry
            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Initialization lost: interface was reset by the RC (state {1})", TELEGRAM_STATE_TO_STRING(AxesGroup.Cyclic.RobToPlc.TelegramState));
        } else {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INIT_LOST_UNKNOWN_0x80A2), true);
            // Create log entry
            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Initialization lost: unknown reason (state {1})", TELEGRAM_STATE_TO_STRING(AxesGroup.Cyclic.RobToPlc.TelegramState));
        }
    }

    // Warning for ACR Registers running low
    if (AxesGroup.Acyclic.ActiveCommandRegister.CurrentAcrUsagePercent > RobotLibraryParameter::ACR_USAGE_WARNING_LIMIT) {
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_ACR_FREE_ENTRIES_LOW), true);
    }
    // invalid state of the robot - more than one command of a sequence is active (table 7-1 /
    // table 7-4): two while the RA is not blending -> warning 16#7051, more than two -> error 16#8009
    if (AxesGroup.State.Initialized) {
        if (MAX<LINT>(AxesGroup.Acyclic.ActiveCommandRegister.ActivePrimaryCmds, AxesGroup.Acyclic.ActiveCommandRegister.ActiveSecondaryCmds) > 2) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_ROBOT_STATE), false);
            // Create log entry
            this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Invalid state of the robot: {1} / {2} commands of the primary / secondary sequence active", INT_TO_STRING(AxesGroup.Acyclic.ActiveCommandRegister.ActivePrimaryCmds), INT_TO_STRING(AxesGroup.Acyclic.ActiveCommandRegister.ActiveSecondaryCmds));
        } else if ((MAX<LINT>(AxesGroup.Acyclic.ActiveCommandRegister.ActivePrimaryCmds, AxesGroup.Acyclic.ActiveCommandRegister.ActiveSecondaryCmds) > 1) && (!AxesGroup.Cyclic.RobToPlc.StatusRobotArm.IsBlending)) {
            this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_INVALID_ROBOT_STATE_MULTIPLE_CMDS_ACTIVE), false);
        }
    }

    // the optional cyclic data leave no room for a telegram sequence (sequence header 4 bytes,
    // fragment header 8 bytes and one byte of payload): 16#80A6 (table 7-2); before, no error and the
    // start-up waited for ever (the RC accepted the telegram number)
    if (Both{Busy || Initialized, Both{this->CalculateSequencePayloadMax(AxesGroup, ComDirection::PLC_TO_ROB, SequenceFlag::PRIMARY_SEQUENCE) < 13, this->CalculateSequencePayloadMax(AxesGroup, ComDirection::ROB_TO_PLC, SequenceFlag::PRIMARY_SEQUENCE) < 13}.any()}.all()) {
        if (ErrorID != to_int(RobotLibraryErrorIdEnum::ERR_CYCLIC_DATA_TOO_LARGE_0x80A6)) {
            this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CYCLIC_DATA_TOO_LARGE_0x80A6), false);
            // Create log entry
            this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "The optional cyclic data leave no room for a telegram sequence: increase the telegram length");
        }
    }

    // Check ToolData boundary
    if (AxesGroup.SystemData.ToolDataMin != 0) {
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_TOOL_DATA_ARRAY_NOT_START_AT_ZERO), false);
    }

    // Check FrameData boundary
    if (Both{AxesGroup.SystemData.FrameDataMin != 0, !HasWarning()}.all()) {
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_FRAME_DATA_ARRAY_NOT_START_AT_ZERO), false);
    }

    // Check LoadData boundary
    // check was missing - LoadData has to start at 0 as well (16#7021, table 7-3)
    if (Both{AxesGroup.SystemData.LoadDataMin != 0, !HasWarning()}.all()) {
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_LOAD_DATA_ARRAY_NOT_START_AT_ZERO), false);
    }

    // Check WorkAreas boundary
    // WarningID of the work areas (16#7027) instead of the frame data (16#7015)
    if (Both{AxesGroup.SystemData.WorkAreasMin != 0, !HasWarning()}.all()) {
        this->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_WORK_AREA_ARRAY_NOT_START_AT_ZERO), false);
    }

    // Check configuration parameter changed ?
    this->CheckParameterChanged(AxesGroup);
}

DINT MC_RobotTaskFB::OnExecRun(::srci::AxesGroup& AxesGroup) {
    DINT OnExecRun = 0;
    // building rising and falling edges
    _enable_R.CLK = Enable;
    _enable_R();
    _enable_F.CLK = Enable;
    _enable_F();

    if (_enable_F.Q) {
        this->Reset(AxesGroup);
    }

    OnExecRun = RobotLibraryConstants::RUNNING;

    switch (_stepCmd) {

        case 0: {
            if (_enable_R.Q) {
                // Create log entry
                this->CreateLogMessage(SystemTime, MessageType::CMD, Severity::INFO, 0, "Robot Task Enabled");

                // reset the rising edge
                _enable_R();
                // set busy flag
                Busy = true;
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // Reset FastStop
                AxesGroup.Cyclic.PlcToRob.FastStop = 0;
                // no fatal error of the previous enable
                _fastStopSent = 0;
                _fatalError = false;
                // Reset Active command register
                AxesGroup.Acyclic.ActiveCommandRegister.Reset();
                // the RC is still initialized from the previous enable (ACR, SEQ/ACK)
                // -> reset the interface on the RC as well
                _restartReset = AxesGroup.Cyclic.RobToPlc.TelegramState == TelegramState::INITIALIZED;
                if (_restartReset) {
                    AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::RESET;
                }

                // check parameter valid
                if (this->CheckParameterValid(AxesGroup)) {
                    // take configuration parameter if not yet enabled
                    _parCfg = ParCfg;
                    // number of telegram sequences of this configuration (not of the previous enable)
                    if (_parCfg.Com.TwoSequences) {
                        AxesGroup.State.SequenceCountSend = 1;
                    } else {
                        AxesGroup.State.SequenceCountSend = 0;
                    }
                    // no error state of the RC seen yet in this initialization
                    _initErrorState = TelegramState::UNDEFINED;
                    // inc step counter
                    _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                }
            }
            break;
        }

        case 1: {
            // initialized from an earlier connection -> reset the interface on the RC first
            if (((AxesGroup.Cyclic.RobToPlc.TelegramState == TelegramState::INITIALIZED) && (AxesGroup.Cyclic.PlcToRob.Control == ControlHalfByte::NONE)) && (!_restartReset)) {
                AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::RESET;
                _restartReset = true;
            }

            // wait until the RC left the state INITIALIZED of the previous enable
            if (_restartReset) {
                if (AxesGroup.Cyclic.RobToPlc.TelegramState != TelegramState::INITIALIZED) {
                    _restartReset = false;
                }
            } else {
                {
                    const auto case_1 = AxesGroup.Cyclic.RobToPlc.TelegramState;
                    if (case_1 == TelegramState::UNDEFINED) {
                    } else if ((case_1 >= TelegramState::ERROR_161_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE && case_1 <= TelegramState::ERROR_172_TELEGRAM_NUMBER_NOT_SUPPORTED)) {
                        // remember the error state for the init timeout
                        _initErrorState = AxesGroup.Cyclic.RobToPlc.TelegramState;

                        // clear error
                        AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::ACK_ERROR;
                        AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::RESET;  // always a reset, so that on the robot side the ACR is reseted
                    } else if (case_1 == TelegramState::ERROR_173_SERVER_CONNECTION_LOST) {
                        // Reset interface including the ACR register on server side
                        AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::RESET;
                    } else if (case_1 == TelegramState::READY_TO_RESUME) {
                        // Resume
                        AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::RESUME;
                    } else if (case_1 == TelegramState::READY_FOR_INITIALIZATION) {
                        // Request initialization
                        AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::INITIALIZE;
                    } else if (case_1 == TelegramState::INITIALIZED) {
                        // Reset Telegram Control
                        AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::NONE;

                        // Check SRCI Version is compatible ?
                        if (AxesGroup.Cyclic.RobToPlc.SRCIVersion.MajorVersion == RobotLibraryConstants::SRCIVersion.MajorVersion) {
                            // set timeout
                            SetTimeout(_timeoutCmd, &_timerCmd);
                            // inc step counter
                            _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
                        } else {
                            // set error
                            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_SRCI_MAJOR_VERSION_INCOMPATIBLE_0x80A4);
                            ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                        }
                    } else {
                        // TelegrammState in error
                        this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INIT_LOST_UNKNOWN_0x80A2), true);  // unknown state (16#A2 is the RI error of the RC)
                        // Create log entry
                        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::ERROR, static_cast<DWORD>(ErrorID), "Initialization lost: unknown telegram state {1}", TELEGRAM_STATE_TO_STRING(AxesGroup.Cyclic.RobToPlc.TelegramState));
                        ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                    }
                }
            }

            // timeout exceeded ?
            if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                // Check Telegram State error ?
                // error state seen during the initialization
                if ((AxesGroup.Cyclic.RobToPlc.TelegramState >= TelegramState::ERROR_161_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE) && (AxesGroup.Cyclic.RobToPlc.TelegramState <= TelegramState::ERROR_173_SERVER_CONNECTION_LOST)) {
                    // connection to the communication partner lost (16#8AAD, table 7-2)
                    if (AxesGroup.Cyclic.RobToPlc.TelegramState == TelegramState::ERROR_173_SERVER_CONNECTION_LOST) {
                        ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_CONNECTION_LOST);
                    } else {
                        ErrorID = static_cast<WORD>(AxesGroup.Cyclic.RobToPlc.TelegramState);
                    }
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                } else if (_initErrorState != TelegramState::UNDEFINED) {
                    ErrorID = static_cast<WORD>(_initErrorState);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                } else {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                }
            }
            break;
        }

        case 2: {
            if ((!_readMessages.Busy) && (!_readMessages.Error)) {
                // start function block
                _readMessages.Enable = true;
                _readMessages.ParCmd.MsgID = 0;
                _readMessages.ParCmd.MessageLevel = _parCfg.Rob.Parameter.MessageLevel;

                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            } else {
                // check error ?
                if (_readMessages.Error) {
                    ErrorID = _readMessages.ErrorID;
                    ErrorAddTxt = _readMessages.ErrorAddTxt;
                }
                // timeout exceeded ?
                if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                }
            }
            break;
        }

        case 3: {
            if (_readMessages.Enabled && (!_readMessages.Error)) {
                // ---------------------------------------------------------------
                // !!! ReadMessages must stay active for the Message mechanism !!!
                // ---------------------------------------------------------------
                // ReadMessages.Enable := FALSE;
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            } else {
                // check error ?
                if (_readMessages.Error) {
                    ErrorID = _readMessages.ErrorID;
                    ErrorAddTxt = _readMessages.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                }
            }
            break;
        }

        case 4: {
            if ((!_exchangeConfiguration.Busy) && (!_exchangeConfiguration.Error)) {
                // set command parameter
                _exchangeConfiguration.ParCmd.LogLevel = LogLevel;
                _exchangeConfiguration.ParCmd.WaitAtBlendingZone = _parCfg.Rob.Parameter.WaitAtBlendingZone;
                _exchangeConfiguration.ParCmd.AllowSecSeqWhileSubprogram = _parCfg.Rob.Parameter.AllowSecSeqWhileSubprogram;
                _exchangeConfiguration.ParCmd.AllowDynamicBlending = _parCfg.Rob.Parameter.AllowDynamicBlending;
                _exchangeConfiguration.ParCmd.DelayTime = _parCfg.Rob.Parameter.DelayTime;
                _exchangeConfiguration.ParCmd.WaitForNrOfCmd = _parCfg.Rob.Parameter.WaitForNrOfCmd;
                _exchangeConfiguration.ParCmd.LifeSignTimeOut = convert<UINT>(_parCfg.Com.LifeSignTimeOut);
                _exchangeConfiguration.ParCmd.SyncDelay = _parCfg.Rob.Parameter.SyncDelay;
                _exchangeConfiguration.ParCmd.SyncReaction = _parCfg.Rob.Parameter.SyncReaction;
                _exchangeConfiguration.ParCmd.DataEnableSync = SyncModesToDataEnableSync(_parCfg.Plc.Parameter.SynchronizationModes);
                _exchangeConfiguration.ParCmd.DataInSync.ToolsInSync = false;
                _exchangeConfiguration.ParCmd.DataInSync.FramesInSync = false;
                _exchangeConfiguration.ParCmd.DataInSync.LoadsInSync = false;
                _exchangeConfiguration.ParCmd.DataInSync.WorkAreasInSync = false;
                _exchangeConfiguration.ParCmd.DataInSync.SoftwareLimitsInSync = false;
                _exchangeConfiguration.ParCmd.DataInSync.DefaultDynamicsInSync = false;
                _exchangeConfiguration.ParCmd.DataInSync.ReferenceDynamicsInSync = false;

                // start function block
                _exchangeConfiguration.Enable = true;
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            } else {
                // check error ?
                if (_exchangeConfiguration.Error) {
                    ErrorID = _exchangeConfiguration.ErrorID;
                    ErrorAddTxt = _exchangeConfiguration.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                }
            }
            break;
        }

        case 5: {
            if (_exchangeConfiguration.Enabled && (!_exchangeConfiguration.Error)) {
                // ---------------------------------------------------------------------
                // !!! ExchangeConfiguration must stay active for the Sync mechanism !!!
                // ---------------------------------------------------------------------
                // ExchangeConfiguration.Enable := FALSE;
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            } else {
                // check error ?
                if (_exchangeConfiguration.Error) {
                    ErrorID = _exchangeConfiguration.ErrorID;
                    ErrorAddTxt = _exchangeConfiguration.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                }
            }
            break;
        }

        case 6: {
            if ((!_readRobotData.Busy) && (!_readRobotData.Error)) {
                // start function block
                _readRobotData.Execute = true;
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            } else {
                // check error ?
                if (_readRobotData.Error) {
                    ErrorID = _readRobotData.ErrorID;
                    ErrorAddTxt = _readRobotData.ErrorAddTxt;
                }
                // timeout exceeded ?
                if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                }
            }
            break;
        }

        case 7: {
            if ((_readRobotData.Done && (!_readRobotData.Busy)) && (!_readRobotData.Error)) {
                // set initialized flag
                Initialized = true;
                // start function block
                _readRobotData.Execute = false;
                // set timeout
                SetTimeout(_timeoutCmd, &_timerCmd);
                // inc step counter
                _stepCmd = static_cast<DINT>(LINT(_stepCmd) + 1);
            } else {
                // check error ?
                if (_readRobotData.Error) {
                    ErrorID = _readRobotData.ErrorID;
                    ErrorAddTxt = _readRobotData.ErrorAddTxt;
                }

                // timeout exceeded ?
                if (CheckTimeout(&_timerCmd) == RobotLibraryConstants::OK) {
                    ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_TIMEOUT_CMD);
                    ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
                }
            }
            break;
        }

        case 8: {
            // Initialized stays TRUE while Synchronized (RI state "Synchronized" includes the
            // initialization); otherwise CheckParameterChanged did not run while synchronized
            // more than 15 stopping commands (GroupStop, GroupInterrupt) within one cycle: the
            // half byte FastStop cannot show them to the RC -> fatal error to the RC with the telegram control
            // CLIENT_ERROR (spec 5.6.6.2, table 5-102), the RobotTask must be reinitialized (16#9001, table 7-2)
            _fastStopDelta = convert<BYTE>(LINT(convert<DINT>(AxesGroup.Cyclic.PlcToRob.FastStop)) - LINT(convert<DINT>(_fastStopSent)));
            _fastStopSent = AxesGroup.Cyclic.PlcToRob.FastStop;
            if ((_fastStopDelta > 15) && (!_fatalError)) {
                _fatalError = true;
                this->SetError(static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_FATAL_ERROR_REINIT_REQUIRED), true);
                // Create log entry
                this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::FATAL_ERROR, static_cast<DWORD>(ErrorID), "{1} stopping commands within one cycle (max. 15): fatal error, reinitialize the RobotTask", INT_TO_STRING(_fastStopDelta));
            }
            if (_fatalError) {
                AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::CLIENT_ERROR;
            }
            Initialized = !Error;

            // the next line overwrote the error check above
            // Initialized := NOT Synchronized;
            // Wait for task disable
            if (!Enable) {
                // Reset active command register
                AxesGroup.Acyclic.ActiveCommandRegister.Reset();
                // reset internal variables
                this->Reset(AxesGroup);
                // Reset step counter
                _stepCmd = 0;
                // finished okay
                OnExecRun = RobotLibraryConstants::OK;
            }
            break;
        }
        default: {
            // invalid step
            ErrorID = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_INVALID_STEP);
            ErrorAddTxt = CONCAT("_stepCmd = ", INT_TO_STRING(_stepCmd));
            break;
        }
    }
    return OnExecRun;
}

void MC_RobotTaskFB::ParseRecvPayload(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotInData) {
    // reset all variables and payload
    RecvData.Reset();
    // Call RecvData FB, update payload and size
    RecvData.Payload = ptr_cast<BYTE>(RobotInData.data);
    RecvData.PayLoadSize = ROBOT_IN_DATA_SIZE;
    RecvData();

    // check new data to receive ?
    // also new data of the 2nd sequence
    if ((Telegram.RobToPlc.Sequence[0].Header.SEQ_ACK != AxesGroup.State.LastACK[0]) || (Telegram.RobToPlc.Sequence[1].Header.SEQ_ACK != AxesGroup.State.LastACK[1])) {
        // delete old telegram data
        SysDepMemSet(adr(&Telegram.RobToPlc), 0, UDINT(sizeof(TelegramRobToPlc)));
    }

    this->ParseRecvPayloadHeader(AxesGroup);
    this->ParseRecvPayloadCyclic(AxesGroup);
    this->ParseRecvPayloadCyclicOptional(AxesGroup);
    this->ParseRecvPayloadSequence(AxesGroup);
    this->ParseRecvPayloadFooter(AxesGroup);
    this->ParseRecvPayloadLogging(AxesGroup);

    AxesGroup.State.LastACK[0] = Telegram.RobToPlc.Sequence[0].Header.SEQ_ACK;
    AxesGroup.State.LastACK[1] = Telegram.RobToPlc.Sequence[1].Header.SEQ_ACK;
}

void MC_RobotTaskFB::ParseRecvPayloadCyclic(::srci::AxesGroup& AxesGroup) {
}

void MC_RobotTaskFB::ParseRecvPayloadCyclicOptional(::srci::AxesGroup& AxesGroup) {
    // internal index for loops
    DINT _idx = 0;
    // AxesGroup.OptionalCyclic.RobToPlc.SubProgramData {{{
    if (AxesGroup.CyclicOptional.RobToPlc.SubProgramData.Active) {
        {
            const LINT end_1 = RobotLibraryConstants::CYCLIC_SUB_PROGRAM_DATA_MAX;
            for (_idx = 0; _idx <= end_1; ++_idx) {
                Telegram.RobToPlc.CyclicOptional.SubProgramData.Data[_idx] = RecvData.GetByte();
            }
        }
    }

    // }}}
    // AxesGroup.OptionalCyclic.RobToPlc.CartesianPos {{{
    if (AxesGroup.CyclicOptional.RobToPlc.CartesianPosition.Active) {
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.X = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Y = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Z = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Rx = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Ry = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Rz = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Config = RecvData.GetWord();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J2_J1 = RecvData.GetByte();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J4_J3 = RecvData.GetByte();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_J6_J5 = RecvData.GetByte();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Turns_E1 = RecvData.GetByte();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.E1 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.ToolNo = RecvData.GetUsint();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.FrameNo = RecvData.GetUsint();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.CurrentlyUsedToolNo = RecvData.GetUsint();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.CurrentlyUsedFrameNo = RecvData.GetUsint();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Reserve_1 = RecvData.GetByte();
        Telegram.RobToPlc.CyclicOptional.CartesianPosition.Reserve_2 = RecvData.GetByte();
    }

    // }}}
    // AxesGroup.OptionalCyclic.RobToPlc.JointPosition {{{
    if (AxesGroup.CyclicOptional.RobToPlc.JointPosition.Active) {
        Telegram.RobToPlc.CyclicOptional.JointPosition.J1 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPosition.J2 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPosition.J3 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPosition.J4 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPosition.J5 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPosition.J6 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPosition.E1 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPosition.E1_Reserve = RecvData.GetWord();
    }

    // }}}
    // AxesGroup.OptionalCyclic.RobToPlc.CartesianForce {{{
    if (AxesGroup.CyclicOptional.RobToPlc.Force.Active) {
        Telegram.RobToPlc.CyclicOptional.Force.X = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Force.Y = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Force.Z = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Force.Rx = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Force.Ry = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Force.Rz = RecvData.GetReal();
    }

    // }}}
    // AxesGroup.OptionalCyclic.RobToPlc.Current {{{
    if (AxesGroup.CyclicOptional.RobToPlc.Current.Active) {
        Telegram.RobToPlc.CyclicOptional.Current.J1 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Current.J2 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Current.J3 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Current.J4 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Current.J5 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.Current.J6 = RecvData.GetReal();
    }

    // AxesGroup.OptionalCyclic.RobToPlc.CartesianPosExt {{{
    if (AxesGroup.CyclicOptional.RobToPlc.CartesianPositionExt.Active) {
        Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E2 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E3 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E4 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E5 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CartesianPositionExt.E6 = RecvData.GetReal();
    }

    // }}}
    // AxesGroup.OptionalCyclic.RobToPlc.JointPosition {{{
    if (AxesGroup.CyclicOptional.RobToPlc.JointPositionExt.Active) {
        Telegram.RobToPlc.CyclicOptional.JointPositionExt.E2 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPositionExt.E3 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPositionExt.E4 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPositionExt.E5 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.JointPositionExt.E6 = RecvData.GetReal();
    }

    // }}}
    // AxesGroup.OptionalCyclic.RobToPlc.CartesianForceExt {{{
    if (AxesGroup.CyclicOptional.RobToPlc.ForceExt.Active) {
        Telegram.RobToPlc.CyclicOptional.ForceExt.E1 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.ForceExt.E2 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.ForceExt.E3 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.ForceExt.E4 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.ForceExt.E5 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.ForceExt.E6 = RecvData.GetReal();
    }

    // }}}
    // AxesGroup.OptionalCyclic.RobToPlc.CurrentExt {{{
    if (AxesGroup.CyclicOptional.RobToPlc.CurrentExt.Active) {
        Telegram.RobToPlc.CyclicOptional.CurrentExt.E1 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CurrentExt.E2 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CurrentExt.E3 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CurrentExt.E4 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CurrentExt.E5 = RecvData.GetReal();
        Telegram.RobToPlc.CyclicOptional.CurrentExt.E6 = RecvData.GetReal();
    }
    // }}}
}

void MC_RobotTaskFB::ParseRecvPayloadFooter(::srci::AxesGroup& AxesGroup) {
    Telegram.RobToPlc.Footer.LifeSign = RecvData.GetLifeSignFooter();
}

void MC_RobotTaskFB::ParseRecvPayloadHeader(::srci::AxesGroup& AxesGroup) {
    // Version
    Telegram.RobToPlc.Header.SRCIVersion = ByteToVersion(RecvData.GetByte());
    // Connection alive signal
    Telegram.RobToPlc.Header.LifeSign = RecvData.GetHalfeByte2(true);
    // Reserved byte
    Telegram.RobToPlc.Header.Reserved = RecvData.GetByte();
    // Initialization and Telegram control state
    Telegram.RobToPlc.Header.TelegramState = static_cast<TelegramState>(RecvData.GetUsint());
    // Combination of various RA related states.
    Telegram.RobToPlc.Header.StatusRobotArm = RecvData.GetDword();
    // Actual override in percentage encoding
    Telegram.RobToPlc.Header.Override = RecvData.GetUint();
}

void MC_RobotTaskFB::ParseRecvPayloadLogging(::srci::AxesGroup& AxesGroup) {
    // internal sequence index for loops
    DINT _seqIdx = 0;
    // internal fragment index for loops
    DINT _fragIdx = 0;
    return;
    {
        const LINT end_1 = AxesGroup.State.SequenceCountRecv;
        for (_seqIdx = 0; _seqIdx <= end_1; ++_seqIdx) {
            // check new data to receive ?
            if (Telegram.RobToPlc.Sequence[_seqIdx].Header.SEQ_ACK != AxesGroup.State.LastACK[_seqIdx]) {
                // Check sequence payload > 0 ?
                if (Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength > 0) {
                    // Create log entry
                    this->CreateLogMessagePara4(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "RecvData: ACK = {1}, received Sequence [{2}] with PayloadLength = {3}, Lifesign = {4}", INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Header.SEQ_ACK), INT_TO_STRING(_seqIdx), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength), INT_TO_STRING(Telegram.RobToPlc.Header.LifeSign));

                    {
                        const LINT end_2 = AxesGroup.State.FragmentCountRecv[_seqIdx];
                        for (_fragIdx = 0; _fragIdx <= end_2; ++_fragIdx) {
                            // Check fragment payload > 0 ?
                            if (Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength > 0) {
                                // Create log entry
                                this->CreateLogMessagePara5(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "RecvData: received Fragment [{1}] with PayloadLength = {2}, CmdID <{3}> , CmdState: {4}, Fragment-Action Bits: {5}", INT_TO_STRING(_fragIdx), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.CmdID), CMD_MESSAGE_STATE_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.State), FRAGMENT_ACTION_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.FragmentAction));
                            }
                        }
                    }
                }
            }
        }
    }
}

void MC_RobotTaskFB::ParseRecvPayloadSequence(::srci::AxesGroup& AxesGroup) {
    // internal index
    DINT _idx = 0;
    // index for sequence
    DINT _seqIdx = 0;
    // index for fragment
    DINT _fragIdx = 0;
    // current payload pointer for current fragment
    DINT _payLoadPtr = 0;
    // Amount of sequences
    DINT _seqCount = 0;
    // current payload pointer of the current sequence
    UINT _seqPayloadPtr = 0;
    // start of the payload of each sequence (behind its sequence header)
    ARRAY<0, 1, DINT> _rcvStart = ARRAY<0, 1, DINT>();
    // sequence that is processed first (lower Ack)
    DINT _rcvFirst = 0;
    // loop counter over the sequences in Ack order
    DINT _rcvOrderIdx = 0;
    // distance of the two Ack numbers
    DINT _rcvDiff = 0;
    // Check 2nd sequence active ?
    if (_parCfg.Com.TwoSequences) {
        _seqCount = static_cast<DINT>(LINT(_seqCount) + 1);
    }

    // read the headers of all sequences, each from its own address (Fig. 5-205)
    {
        const LINT end_1 = _seqCount;
        for (_seqIdx = 0; _seqIdx <= end_1; ++_seqIdx) {
            if (_seqIdx == PRIMARY_SEQUENCE) {
                RecvData.PayloadPtr = static_cast<DINT>(this->CalculateSequencePayloadStartAdr(AxesGroup, ComDirection::ROB_TO_PLC, SequenceFlag::PRIMARY_SEQUENCE));
            } else {
                RecvData.PayloadPtr = static_cast<DINT>(this->CalculateSequencePayloadStartAdr(AxesGroup, ComDirection::ROB_TO_PLC, SequenceFlag::SECONDARY_SEQUENCE));
            }

            // parse sequence header
            Telegram.RobToPlc.Sequence[_seqIdx].Header.SEQ_ACK = RecvData.GetUint();
            Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength = RecvData.GetUint();
            _rcvStart[_seqIdx] = RecvData.PayloadPtr;
        }
    }

    // the sequence with the lower Ack first (Fig. 5-207/5-208), numbers wrap 254 -> 1
    _rcvFirst = 0;
    if (_seqCount == 1) {
        _rcvDiff = static_cast<DINT>(LINT(convert<DINT>(Telegram.RobToPlc.Sequence[0].Header.SEQ_ACK)) - LINT(convert<DINT>(Telegram.RobToPlc.Sequence[1].Header.SEQ_ACK)));
        if (_rcvDiff < 0) {
            _rcvDiff = static_cast<DINT>(LINT(_rcvDiff) + 254);
        }
        if ((_rcvDiff > 0) && (_rcvDiff < 127)) {
            _rcvFirst = 1;
        }
    }

    {
        const LINT end_2 = _seqCount;
        for (_rcvOrderIdx = 0; _rcvOrderIdx <= end_2; ++_rcvOrderIdx) {
            if (_rcvOrderIdx == 0) {
                _seqIdx = _rcvFirst;
            } else {
                _seqIdx = static_cast<DINT>(1 - LINT(_rcvFirst));
            }

            // every sequence starts with fragment 0
            _fragIdx = 0;
            _seqPayloadPtr = 0;
            RecvData.PayloadPtr = _rcvStart[_seqIdx];

            // check new data available ?
            // only the Ack of the Seq that was sent (Seq = Ack) carries the response of it;
            // with two sequences the RC may send Ack 0 in the sequence it does not process
            if ((Telegram.RobToPlc.Sequence[_seqIdx].Header.SEQ_ACK != AxesGroup.State.LastACK[_seqIdx]) && (Telegram.RobToPlc.Sequence[_seqIdx].Header.SEQ_ACK == AxesGroup.State.CurrentSEQ[_seqIdx])) {
                // Check sequence payload available ?
                if (Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength > 0) {
                    // Check sequence payload length is valid ?
                    if (Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength > _parCfg.Com.TelegramLengthRobToPlc) {
                        // Create log entry for payload not valid
                        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Invalid sequence payload length, Sequence = {1}, PayloadLength = {2} ", INT_TO_STRING(_seqIdx), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength));
                        return;
                    } else {
                        // Create log entry
                        this->CreateLogMessagePara4(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "RecvData: ACK = {1}, received Sequence [{2}] with PayloadLength = {3}, Lifesign = {4}", INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Header.SEQ_ACK), INT_TO_STRING(_seqIdx), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength), INT_TO_STRING(Telegram.RobToPlc.Header.LifeSign));
                    }

                    // processing sequence payload
                    while (_seqPayloadPtr < Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength) {
                        // parse header
                        Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.CmdID = RecvData.GetUint();
                        Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.Reserve = RecvData.GetByte();
                        Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.FragmentAction = RecvData.GetByte();
                        Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadPointer = RecvData.GetUint();
                        Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength = RecvData.GetUint();

                        // add header size to payload pointer
                        _seqPayloadPtr = static_cast<UINT>(_seqPayloadPtr + LINT(UDINT(sizeof(TelegramRobToPlcFragmentHeader))));

                        // Check fragment payload available ?
                        if (Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength > 0) {
                            // Check fragment payload length is valid ?
                            if (Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength > _parCfg.Com.TelegramLengthRobToPlc) {
                                // Create log entry for payload not valid
                                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Invalid fragment payload length, Sequence = {1}, PayloadLength = {2} ", INT_TO_STRING(_seqIdx), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength));
                                return;
                            }

                            // Fill Response payload
                            {
                                const LINT end_3 = Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength - 1;
                                for (_idx = 0; _idx <= end_3; ++_idx) {
                                    // calculate payload pointer
                                    _payLoadPtr = static_cast<DINT>(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadPointer + LINT(_idx));

                                    if ((_payLoadPtr >= 0) && (_payLoadPtr <= RobotLibraryParameter::RESPONSE_PAYLOAD_MAX)) {
                                        Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload[_payLoadPtr] = RecvData.GetByte();
                                        // inc payload pointer
                                        _seqPayloadPtr = static_cast<UINT>(_seqPayloadPtr + 1);
                                    } else {
                                        // Create log entry for payload pointer not valid
                                        this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "Invalid fragment payload pointer, Sequence = {1}, Fragment = {2}, PayloadPointer = {3} ", INT_TO_STRING(_seqIdx), INT_TO_STRING(_fragIdx), INT_TO_STRING(_payLoadPtr));
                                        return;
                                    }
                                }
                            }

                            // Add Response to ACR
                            AxesGroup.Acyclic.ActiveCommandRegister.AddRsp(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx]);

                            // Only for debugging - header is part of the payload itself
                            Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.State = static_cast<CmdMessageState>(GetHalfeByteLo(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload[0]));
                            Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.ParSeq = GetHalfeByteHi(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload[0]);
                            Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.AlarmMessageSeverity = convert<SINT>(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload[1]);
                            Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.AlarmMessageCode = CombineBytesToUint(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload[2], Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Payload[3]);
                            // Create log entry
                            this->CreateLogMessagePara5(SystemTime, MessageType::CMD, Severity::DEBUG, 0, "RecvData: received Fragment [{1}] with PayloadLength = {2}, CmdID <{3}> , CmdState: {4}, Fragment-Action Bits: {5}", INT_TO_STRING(_seqIdx), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.PayloadLength), INT_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.CmdID), CMD_MESSAGE_STATE_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Command.Header.State), FRAGMENT_ACTION_TO_STRING(Telegram.RobToPlc.Sequence[_seqIdx].Fragment[_fragIdx].Header.FragmentAction));
                        }

                        // Check still payload left ? -> goto next fragment
                        if (_seqPayloadPtr < Telegram.RobToPlc.Sequence[_seqIdx].Header.PayloadLength) {
                            _fragIdx = static_cast<DINT>(LINT(_fragIdx) + 1);
                        }

                        // Check fragment index limit reached ?
                        if (_fragIdx > RobotLibraryParameter::FRAGMENT_MAX) {
                            // Create log entry
                            // responses are lost
                            this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::ERROR, 0, "Fragment index out of range, _fragIdx = {1} ", INT_TO_STRING(_fragIdx));
                            return;
                        }
                    }
                }
            }
        }
    }
}

void MC_RobotTaskFB::Reset(::srci::AxesGroup& AxesGroup) {
    // reset flags
    Busy = false;
    Initialized = false;
    Synchronized = false;
    Error = false;
    ErrorID = 0;
    ErrorAddTxt = "";
    WarningID = 0;
    InfoID = 0;

    // Reset internal functon blocks
    _exchangeConfiguration.Enable = false;
    _readRobotData.Execute = false;
    _readMessages.Enable = false;
    _readToolData.Execute = false;
    _readFrameData.Execute = false;
    _readLoadData.Execute = false;
    _readWorkArea.Execute = false;
    _readRobotSWLimits.Execute = false;
    _readRobotDefaultDynamics.Execute = false;
    _readRobotReferenceDynamics.Execute = false;
    _writeToolData.Execute = false;
    _writeFrameData.Execute = false;
    _writeLoadData.Execute = false;
    _writeWorkArea.Execute = false;
    _writeRobotSWLimits.Execute = false;
    _writeRobotDefaultDynamics.Execute = false;
    _writeRobotReferenceDynamics.Execute = false;

    // Set Client error to force server error
    AxesGroup.Cyclic.PlcToRob.Control = ControlHalfByte::NONE;

    // Reset synchronisation state variables
    AxesGroup.State.SyncStatePlc.InSync.Frame = false;
    AxesGroup.State.SyncStatePlc.InSync.Tool = false;
    AxesGroup.State.SyncStatePlc.InSync.Load = false;
    AxesGroup.State.SyncStatePlc.InSync.WorkArea = false;
    AxesGroup.State.SyncStatePlc.InSync.SwLimits = false;
    AxesGroup.State.SyncStatePlc.InSync.DefaultDynamics = false;
    AxesGroup.State.SyncStatePlc.InSync.ReferenceDynamics = false;

    AxesGroup.State.SyncStatePlc.UnSyncNo.Frame = 0;
    AxesGroup.State.SyncStatePlc.UnSyncNo.Tool = 0;
    AxesGroup.State.SyncStatePlc.UnSyncNo.Load = 0;
    AxesGroup.State.SyncStatePlc.UnSyncNo.WorkArea = 0;

    AxesGroup.State.SyncStateRc.InSync.Frame = false;
    AxesGroup.State.SyncStateRc.InSync.Tool = false;
    AxesGroup.State.SyncStateRc.InSync.Load = false;
    AxesGroup.State.SyncStateRc.InSync.WorkArea = false;
    AxesGroup.State.SyncStateRc.InSync.SwLimits = false;
    AxesGroup.State.SyncStateRc.InSync.DefaultDynamics = false;
    AxesGroup.State.SyncStateRc.InSync.ReferenceDynamics = false;

    AxesGroup.State.SyncStateRc.UnSyncNo.Frame = 0;
    AxesGroup.State.SyncStateRc.UnSyncNo.Tool = 0;
    AxesGroup.State.SyncStateRc.UnSyncNo.Load = 0;
    AxesGroup.State.SyncStateRc.UnSyncNo.WorkArea = 0;

    // Reset active command register
    AxesGroup.Acyclic.ActiveCommandRegister.Reset();

    // reset step counters
    _stepCmd = 0;
    _stepSyncFrameData = 0;
    _stepSyncLoadData = 0;
    _stepSyncDefaultDynamics = 0;
    _stepSyncReferenceDynamics = 0;
    _stepSyncSWLimits = 0;
    _stepSyncToolData = 0;
    _stepSyncWorkArea = 0;
}

void MC_RobotTaskFB::SetError(WORD ErrorID, BOOL Overwrite) {
    if ((!HasError()) || Overwrite) {
        this->ErrorID = ErrorID;
    }
}

void MC_RobotTaskFB::SetInfo(WORD InfoID, BOOL Overwrite) {
    if ((!HasInfo()) || Overwrite) {
        this->InfoID = InfoID;
    }
}

void MC_RobotTaskFB::SetWarning(WORD WarningID, BOOL Overwrite) {
    if ((!HasWarning()) || Overwrite) {
        this->WarningID = WarningID;
    }
}

BOOL MC_RobotTaskFB::SyncModesValid(SyncMode During, SyncMode After) {
    BOOL SyncModesValid = false;
    SyncModesValid = (((During >= SyncMode::NO_SYNCHRONIZATION) && (During < SyncMode::AUTOMATIC)) && (After >= SyncMode::NO_SYNCHRONIZATION)) && (After <= SyncMode::AUTOMATIC);
    return SyncModesValid;
}

BOOL MC_RobotTaskFB::HasError() {
    BOOL HasError = false;
    HasError = ErrorID != to_int(RobotLibraryErrorIdEnum::NO_ERROR);
    return HasError;
}

BOOL MC_RobotTaskFB::HasInfo() {
    BOOL HasInfo = false;
    HasInfo = InfoID != to_int(RobotLibraryInfoIdEnum::NO_INFO);
    return HasInfo;
}

BOOL MC_RobotTaskFB::HasWarning() {
    BOOL HasWarning = false;
    HasWarning = WarningID != to_int(RobotLibraryWarningIdEnum::NO_WARNING);
    return HasWarning;
}

}  // namespace srci
