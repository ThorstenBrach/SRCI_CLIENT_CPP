// SRCI Robot Library - C++ client: CMD_TYPE_TO_STRING (ST source: Functions/Convert/TO_STRING/CMD_TYPE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/CMD_TYPE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> CMD_TYPE_TO_STRING(CmdType Value) {
    STRING<80> CMD_TYPE_TO_STRING = STRING<80>();
    switch (Value) {
        case CmdType::RobotTask: {
            CMD_TYPE_TO_STRING = StrReplace("RobotTask ({0})", "{0}", INT_TO_STRING(to_int(CmdType::RobotTask)));
            break;
        }

        case CmdType::ReadRobotData: {
            CMD_TYPE_TO_STRING = StrReplace("ReadRobotData ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadRobotData)));
            break;
        }

        case CmdType::EnableRobot: {
            CMD_TYPE_TO_STRING = StrReplace("EnableRobot ({0})", "{0}", INT_TO_STRING(to_int(CmdType::EnableRobot)));
            break;
        }

        case CmdType::GroupReset: {
            CMD_TYPE_TO_STRING = StrReplace("GroupReset ({0})", "{0}", INT_TO_STRING(to_int(CmdType::GroupReset)));
            break;
        }

        case CmdType::ReadActualPosition: {
            CMD_TYPE_TO_STRING = StrReplace("ReadActualPosition ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadActualPosition)));
            break;
        }

        case CmdType::ReadActualPositionCyclic: {
            CMD_TYPE_TO_STRING = StrReplace("ReadActualPositionCyclic ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadActualPositionCyclic)));
            break;
        }

        case CmdType::ReadDHParameter: {
            CMD_TYPE_TO_STRING = StrReplace("ReadDHParameter ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadDHParameter)));
            break;
        }

        case CmdType::RestartController: {
            CMD_TYPE_TO_STRING = StrReplace("RestartController ({0})", "{0}", INT_TO_STRING(to_int(CmdType::RestartController)));
            break;
        }

        case CmdType::ReadActualTCPVelocity: {
            CMD_TYPE_TO_STRING = StrReplace("ReadActualTCPVelocity ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadActualTCPVelocity)));
            break;
        }

        case CmdType::UserLogin: {
            CMD_TYPE_TO_STRING = StrReplace("UserLogin ({0})", "{0}", INT_TO_STRING(to_int(CmdType::UserLogin)));
            break;
        }

        case CmdType::SwitchLanguage: {
            CMD_TYPE_TO_STRING = StrReplace("SwitchLanguage ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SwitchLanguage)));
            break;
        }

        case CmdType::ExchangeConfiguration: {
            CMD_TYPE_TO_STRING = StrReplace("ExchangeConfiguration ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ExchangeConfiguration)));
            break;
        }

        case CmdType::SetSequence: {
            CMD_TYPE_TO_STRING = StrReplace("SetSequence ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SetSequence)));
            break;
        }

        case CmdType::ChangeSpeedOverride: {
            CMD_TYPE_TO_STRING = StrReplace("ChangeSpeedOverride ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ChangeSpeedOverride)));
            break;
        }

        case CmdType::ReadMessages: {
            CMD_TYPE_TO_STRING = StrReplace("ReadMessages ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadMessages)));
            break;
        }

        case CmdType::ReadRobotReferenceDynamics: {
            CMD_TYPE_TO_STRING = StrReplace("ReadRobotReferenceDynamics ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadRobotReferenceDynamics)));
            break;
        }

        case CmdType::WriteFrameData: {
            CMD_TYPE_TO_STRING = StrReplace("WriteFrameData ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteFrameData)));
            break;
        }

        case CmdType::WriteToolData: {
            CMD_TYPE_TO_STRING = StrReplace("WriteToolData ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteToolData)));
            break;
        }

        case CmdType::WriteLoadData: {
            CMD_TYPE_TO_STRING = StrReplace("WriteLoadData ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteLoadData)));
            break;
        }

        case CmdType::WriteRobotReferenceDynamics: {
            CMD_TYPE_TO_STRING = StrReplace("WriteRobotReferenceDynamics ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteRobotReferenceDynamics)));
            break;
        }

        case CmdType::WriteRobotDefaultDynamics: {
            CMD_TYPE_TO_STRING = StrReplace("WriteRobotDefaultDynamics ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteRobotDefaultDynamics)));
            break;
        }

        case CmdType::ReadRobotDefaultDynamics: {
            CMD_TYPE_TO_STRING = StrReplace("ReadRobotDefaultDynamics ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadRobotDefaultDynamics)));
            break;
        }

        case CmdType::ReadFrameData: {
            CMD_TYPE_TO_STRING = StrReplace("ReadFrameData ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadFrameData)));
            break;
        }

        case CmdType::ReadToolData: {
            CMD_TYPE_TO_STRING = StrReplace("ReadToolData ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadToolData)));
            break;
        }

        case CmdType::ReadLoadData: {
            CMD_TYPE_TO_STRING = StrReplace("ReadLoadData ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadLoadData)));
            break;
        }

        case CmdType::ReadRobotSWLimits: {
            CMD_TYPE_TO_STRING = StrReplace("ReadRobotSWLimits ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadRobotSWLimits)));
            break;
        }

        case CmdType::WriteRobotSWLimits: {
            CMD_TYPE_TO_STRING = StrReplace("WriteRobotSWLimits ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteRobotSWLimits)));
            break;
        }

        case CmdType::SetOperationMode: {
            CMD_TYPE_TO_STRING = StrReplace("SetOperationMode ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SetOperationMode)));
            break;
        }

        case CmdType::ReadWorkArea: {
            CMD_TYPE_TO_STRING = StrReplace("ReadWorkArea ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadWorkArea)));
            break;
        }

        case CmdType::WriteWorkArea: {
            CMD_TYPE_TO_STRING = StrReplace("WriteWorkArea ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteWorkArea)));
            break;
        }

        case CmdType::ActivateWorkArea: {
            CMD_TYPE_TO_STRING = StrReplace("ActivateWorkArea ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ActivateWorkArea)));
            break;
        }

        case CmdType::MonitorWorkArea: {
            CMD_TYPE_TO_STRING = StrReplace("MonitorWorkArea ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MonitorWorkArea)));
            break;
        }

        case CmdType::GroupJog: {
            CMD_TYPE_TO_STRING = StrReplace("GroupJog ({0})", "{0}", INT_TO_STRING(to_int(CmdType::GroupJog)));
            break;
        }

        case CmdType::MoveLinearAbsolute: {
            CMD_TYPE_TO_STRING = StrReplace("MoveLinearAbsolute ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveLinearAbsolute)));
            break;
        }

        case CmdType::MoveDirectAbsolute: {
            CMD_TYPE_TO_STRING = StrReplace("MoveDirectAbsolute ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveDirectAbsolute)));
            break;
        }

        case CmdType::MoveAxesAbsolute: {
            CMD_TYPE_TO_STRING = StrReplace("MoveAxesAbsolute ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveAxesAbsolute)));
            break;
        }

        case CmdType::GroupStop: {
            CMD_TYPE_TO_STRING = StrReplace("GroupStop ({0})", "{0}", INT_TO_STRING(to_int(CmdType::GroupStop)));
            break;
        }

        case CmdType::GroupInterrupt: {
            CMD_TYPE_TO_STRING = StrReplace("GroupInterrupt ({0})", "{0}", INT_TO_STRING(to_int(CmdType::GroupInterrupt)));
            break;
        }

        case CmdType::GroupContinue: {
            CMD_TYPE_TO_STRING = StrReplace("GroupContinue ({0})", "{0}", INT_TO_STRING(to_int(CmdType::GroupContinue)));
            break;
        }

        case CmdType::MoveLinearRelative: {
            CMD_TYPE_TO_STRING = StrReplace("MoveLinearRelative ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveLinearRelative)));
            break;
        }

        case CmdType::MoveDirectRelative: {
            CMD_TYPE_TO_STRING = StrReplace("MoveDirectRelative ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveDirectRelative)));
            break;
        }

        case CmdType::MoveAxesRelative: {
            CMD_TYPE_TO_STRING = StrReplace("MoveAxesRelative ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveAxesRelative)));
            break;
        }

        case CmdType::ReturnToPrimary: {
            CMD_TYPE_TO_STRING = StrReplace("ReturnToPrimary ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReturnToPrimary)));
            break;
        }

        case CmdType::MoveCircularAbsolute: {
            CMD_TYPE_TO_STRING = StrReplace("MoveCircularAbsolute ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveCircularAbsolute)));
            break;
        }

        case CmdType::MoveCircularRelative: {
            CMD_TYPE_TO_STRING = StrReplace("MoveCircularRelative ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveCircularRelative)));
            break;
        }

        case CmdType::MoveLinearOffset: {
            CMD_TYPE_TO_STRING = StrReplace("MoveLinearOffset ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveLinearOffset)));
            break;
        }

        case CmdType::MoveDirectOffset: {
            CMD_TYPE_TO_STRING = StrReplace("MoveDirectOffset ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveDirectOffset)));
            break;
        }

        case CmdType::WaitTime: {
            CMD_TYPE_TO_STRING = StrReplace("WaitTime ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WaitTime)));
            break;
        }

        case CmdType::MoveApproachLinear: {
            CMD_TYPE_TO_STRING = StrReplace("MoveApproachLinear ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveApproachLinear)));
            break;
        }

        case CmdType::MoveDepartLinear: {
            CMD_TYPE_TO_STRING = StrReplace("MoveDepartLinear ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveDepartLinear)));
            break;
        }

        case CmdType::MoveApproachDirect: {
            CMD_TYPE_TO_STRING = StrReplace("MoveApproachDirect ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveApproachDirect)));
            break;
        }

        case CmdType::MoveDepartDirect: {
            CMD_TYPE_TO_STRING = StrReplace("MoveDepartDirect ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveDepartDirect)));
            break;
        }

        case CmdType::SearchHardstop: {
            CMD_TYPE_TO_STRING = StrReplace("SearchHardstop ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SearchHardstop)));
            break;
        }

        case CmdType::SearchHardstopJ: {
            CMD_TYPE_TO_STRING = StrReplace("SearchHardstopJ ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SearchHardstopJ)));
            break;
        }

        case CmdType::MovePickPlaceLinear: {
            CMD_TYPE_TO_STRING = StrReplace("MovePickPlaceLinear ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MovePickPlaceLinear)));
            break;
        }

        case CmdType::MovePickPlaceDirect: {
            CMD_TYPE_TO_STRING = StrReplace("MovePickPlaceDirect ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MovePickPlaceDirect)));
            break;
        }

        case CmdType::ActivateConveyorTracking: {
            CMD_TYPE_TO_STRING = StrReplace("ActivateConveyorTracking ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ActivateConveyorTracking)));
            break;
        }

        case CmdType::RedefineTrackingPos: {
            CMD_TYPE_TO_STRING = StrReplace("RedefineTrackingPos ({0})", "{0}", INT_TO_STRING(to_int(CmdType::RedefineTrackingPos)));
            break;
        }

        case CmdType::SyncToConveyor: {
            CMD_TYPE_TO_STRING = StrReplace("SyncToConveyor ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SyncToConveyor)));
            break;
        }

        case CmdType::ConfigureConveyor: {
            CMD_TYPE_TO_STRING = StrReplace("ConfigureConveyor ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ConfigureConveyor)));
            break;
        }

        case CmdType::MoveSuperImposed: {
            CMD_TYPE_TO_STRING = StrReplace("MoveSuperImposed ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveSuperImposed)));
            break;
        }

        case CmdType::MoveSuperImposedDynamic: {
            CMD_TYPE_TO_STRING = StrReplace("MoveSuperImposedDynamic ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveSuperImposedDynamic)));
            break;
        }

        case CmdType::ReadDigitalInputs: {
            CMD_TYPE_TO_STRING = StrReplace("ReadDigitalInputs ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadDigitalInputs)));
            break;
        }

        case CmdType::ReadDigitalOutputs: {
            CMD_TYPE_TO_STRING = StrReplace("ReadDigitalOutputs ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadDigitalOutputs)));
            break;
        }

        case CmdType::WriteDigitalOutputs: {
            CMD_TYPE_TO_STRING = StrReplace("WriteDigitalOutputs ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteDigitalOutputs)));
            break;
        }

        case CmdType::ReadIntegers: {
            CMD_TYPE_TO_STRING = StrReplace("ReadIntegers ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadIntegers)));
            break;
        }

        case CmdType::ReadReals: {
            CMD_TYPE_TO_STRING = StrReplace("ReadReals ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadReals)));
            break;
        }

        case CmdType::WriteIntegers: {
            CMD_TYPE_TO_STRING = StrReplace("WriteIntegers ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteIntegers)));
            break;
        }

        case CmdType::WriteReals: {
            CMD_TYPE_TO_STRING = StrReplace("WriteReals ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteReals)));
            break;
        }

        case CmdType::MoveLinearCam: {
            CMD_TYPE_TO_STRING = StrReplace("MoveLinearCam ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveLinearCam)));
            break;
        }

        case CmdType::MoveDirectCam: {
            CMD_TYPE_TO_STRING = StrReplace("MoveDirectCam ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveDirectCam)));
            break;
        }

        case CmdType::MoveCircularCam: {
            CMD_TYPE_TO_STRING = StrReplace("MoveCircularCam ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveCircularCam)));
            break;
        }

        case CmdType::ReadAnalogInput: {
            CMD_TYPE_TO_STRING = StrReplace("ReadAnalogInput ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadAnalogInput)));
            break;
        }

        case CmdType::ReadAnalogOutput: {
            CMD_TYPE_TO_STRING = StrReplace("ReadAnalogOutput ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadAnalogOutput)));
            break;
        }

        case CmdType::WriteAnalogOutput: {
            CMD_TYPE_TO_STRING = StrReplace("WriteAnalogOutput ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteAnalogOutput)));
            break;
        }

        case CmdType::MeasuringInput: {
            CMD_TYPE_TO_STRING = StrReplace("MeasuringInput ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MeasuringInput)));
            break;
        }

        case CmdType::AbortMeasuringInput: {
            CMD_TYPE_TO_STRING = StrReplace("AbortMeasuringInput ({0})", "{0}", INT_TO_STRING(to_int(CmdType::AbortMeasuringInput)));
            break;
        }

        case CmdType::SetTriggerRegister: {
            CMD_TYPE_TO_STRING = StrReplace("SetTriggerRegister ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SetTriggerRegister)));
            break;
        }

        case CmdType::SetTriggerLimit: {
            CMD_TYPE_TO_STRING = StrReplace("SetTriggerLimit ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SetTriggerLimit)));
            break;
        }

        case CmdType::SetTriggerUser: {
            CMD_TYPE_TO_STRING = StrReplace("SetTriggerUser ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SetTriggerUser)));
            break;
        }

        case CmdType::SetTriggerError: {
            CMD_TYPE_TO_STRING = StrReplace("SetTriggerError ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SetTriggerError)));
            break;
        }

        case CmdType::ReactAtTrigger: {
            CMD_TYPE_TO_STRING = StrReplace("ReactAtTrigger ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReactAtTrigger)));
            break;
        }

        case CmdType::WaitForTrigger: {
            CMD_TYPE_TO_STRING = StrReplace("WaitForTrigger ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WaitForTrigger)));
            break;
        }

        case CmdType::ReadSystemVariable: {
            CMD_TYPE_TO_STRING = StrReplace("ReadSystemVariable ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadSystemVariable)));
            break;
        }

        case CmdType::WriteSystemVariable: {
            CMD_TYPE_TO_STRING = StrReplace("WriteSystemVariable ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteSystemVariable)));
            break;
        }

        case CmdType::CalculateForwardKinematic: {
            CMD_TYPE_TO_STRING = StrReplace("CalculateForwardKinematic ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CalculateForwardKinematic)));
            break;
        }

        case CmdType::CalculateInverseKinematic: {
            CMD_TYPE_TO_STRING = StrReplace("CalculateInverseKinematic ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CalculateInverseKinematic)));
            break;
        }

        case CmdType::CalculateCartesianPosition: {
            CMD_TYPE_TO_STRING = StrReplace("CalculateCartesianPosition ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CalculateCartesianPosition)));
            break;
        }

        case CmdType::CalculateTool: {
            CMD_TYPE_TO_STRING = StrReplace("CalculateTool ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CalculateTool)));
            break;
        }

        case CmdType::CalculateFrame: {
            CMD_TYPE_TO_STRING = StrReplace("CalculateFrame ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CalculateFrame)));
            break;
        }

        case CmdType::ActivateNextCommand: {
            CMD_TYPE_TO_STRING = StrReplace("ActivateNextCommand ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ActivateNextCommand)));
            break;
        }

        case CmdType::ShiftPosition: {
            CMD_TYPE_TO_STRING = StrReplace("ShiftPosition ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ShiftPosition)));
            break;
        }

        case CmdType::SetTriggerMotion: {
            CMD_TYPE_TO_STRING = StrReplace("SetTriggerMotion ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SetTriggerMotion)));
            break;
        }

        case CmdType::OpenBrake: {
            CMD_TYPE_TO_STRING = StrReplace("OpenBrake ({0})", "{0}", INT_TO_STRING(to_int(CmdType::OpenBrake)));
            break;
        }

        case CmdType::CallSubprogram: {
            CMD_TYPE_TO_STRING = StrReplace("CallSubprogram ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CallSubprogram)));
            break;
        }

        case CmdType::WriteCallSubprogramCyclic: {
            CMD_TYPE_TO_STRING = StrReplace("WriteCallSubprogramCyclic ({0})", "{0}", INT_TO_STRING(to_int(CmdType::WriteCallSubprogramCyclic)));
            break;
        }

        case CmdType::ReadCallSubprogramCyclic: {
            CMD_TYPE_TO_STRING = StrReplace("ReadCallSubprogramCyclic ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadCallSubprogramCyclic)));
            break;
        }

        case CmdType::StopSubprogram: {
            CMD_TYPE_TO_STRING = StrReplace("StopSubprogram ({0})", "{0}", INT_TO_STRING(to_int(CmdType::StopSubprogram)));
            break;
        }

        case CmdType::PathAccuracyMode: {
            CMD_TYPE_TO_STRING = StrReplace("PathAccuracyMode ({0})", "{0}", INT_TO_STRING(to_int(CmdType::PathAccuracyMode)));
            break;
        }

        case CmdType::AvoidSingularity: {
            CMD_TYPE_TO_STRING = StrReplace("AvoidSingularity ({0})", "{0}", INT_TO_STRING(to_int(CmdType::AvoidSingularity)));
            break;
        }

        case CmdType::ForceControl: {
            CMD_TYPE_TO_STRING = StrReplace("ForceControl ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ForceControl)));
            break;
        }

        case CmdType::ForceLimit: {
            CMD_TYPE_TO_STRING = StrReplace("ForceLimit ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ForceLimit)));
            break;
        }

        case CmdType::ReadActualForce: {
            CMD_TYPE_TO_STRING = StrReplace("ReadActualForce ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadActualForce)));
            break;
        }

        case CmdType::BrakeTest: {
            CMD_TYPE_TO_STRING = StrReplace("BrakeTest ({0})", "{0}", INT_TO_STRING(to_int(CmdType::BrakeTest)));
            break;
        }

        case CmdType::SoftSwitchTCP: {
            CMD_TYPE_TO_STRING = StrReplace("SoftSwitchTCP ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SoftSwitchTCP)));
            break;
        }

        case CmdType::CreateSpline: {
            CMD_TYPE_TO_STRING = StrReplace("CreateSpline ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CreateSpline)));
            break;
        }

        case CmdType::DeleteSpline: {
            CMD_TYPE_TO_STRING = StrReplace("DeleteSpline ({0})", "{0}", INT_TO_STRING(to_int(CmdType::DeleteSpline)));
            break;
        }

        case CmdType::MoveSpline: {
            CMD_TYPE_TO_STRING = StrReplace("MoveSpline ({0})", "{0}", INT_TO_STRING(to_int(CmdType::MoveSpline)));
            break;
        }

        case CmdType::DynamicSpline: {
            CMD_TYPE_TO_STRING = StrReplace("DynamicSpline ({0})", "{0}", INT_TO_STRING(to_int(CmdType::DynamicSpline)));
            break;
        }

        case CmdType::LoadMeasurementAutomatic: {
            CMD_TYPE_TO_STRING = StrReplace("LoadMeasurementAutomatic ({0})", "{0}", INT_TO_STRING(to_int(CmdType::LoadMeasurementAutomatic)));
            break;
        }

        case CmdType::LoadMeasurementSequential: {
            CMD_TYPE_TO_STRING = StrReplace("LoadMeasurementSequential ({0})", "{0}", INT_TO_STRING(to_int(CmdType::LoadMeasurementSequential)));
            break;
        }

        case CmdType::CollisionDetection: {
            CMD_TYPE_TO_STRING = StrReplace("CollisionDetection ({0})", "{0}", INT_TO_STRING(to_int(CmdType::CollisionDetection)));
            break;
        }

        case CmdType::FreeDrive: {
            CMD_TYPE_TO_STRING = StrReplace("FreeDrive ({0})", "{0}", INT_TO_STRING(to_int(CmdType::FreeDrive)));
            break;
        }

        case CmdType::UnitMeasurement: {
            CMD_TYPE_TO_STRING = StrReplace("UnitMeasurement ({0})", "{0}", INT_TO_STRING(to_int(CmdType::UnitMeasurement)));
            break;
        }

        // names of the new command types 7009 / 7010
        case CmdType::ReadSafeReferencePosition: {
            CMD_TYPE_TO_STRING = StrReplace("ReadSafeReferencePosition ({0})", "{0}", INT_TO_STRING(to_int(CmdType::ReadSafeReferencePosition)));
            break;
        }

        case CmdType::SafeReferencing: {
            CMD_TYPE_TO_STRING = StrReplace("SafeReferencing ({0})", "{0}", INT_TO_STRING(to_int(CmdType::SafeReferencing)));
            break;
        }
        default: {
            CMD_TYPE_TO_STRING = CONCAT("CMD_TYPE_TO_STRING Function: Error -> no parsing for value", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return CMD_TYPE_TO_STRING;
}

}  // namespace srci
