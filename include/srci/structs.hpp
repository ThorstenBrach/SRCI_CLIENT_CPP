// SRCI Robot Library - C++ client: structures
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/parameters.hpp"
#include "srci/iec/standard.hpp"

namespace srci {

class IMessageLogger;
class RobotLibraryBaseFB;

#pragma pack(push, 1)
/// AbortMeasuringInputOutCmd
struct AbortMeasuringInputOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AbortMeasuringInputParCmd
struct AbortMeasuringInputParCmd {
    /// Define an active measurement that is to be aborted. • 0: Abort all existing measurement • >0:
    /// Abort the measurement with the specific MeasuringID
    ::srci::UINT MeasuringID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RspHeader
struct RspHeader {
    /// Parameter Sequence, used to identify sets of CMD parameter - For more information see chapter
    /// 5.6.4
    ::srci::USINT ParSeq = 0;
    /// Actual state of the command - For more information and examples, see chapter 5.6.4.3
    ::srci::CmdMessageState State = ::srci::CmdMessageState::EMPTY;
    /// Severity of returned message according to .Table 5-49.
    ::srci::Severity AlarmMessageSeverity = ::srci::Severity::DEACTIVATE;
    /// Message code for error/warning/info identification reported during execution of command
    /// according to • Error: Table 7-1 • Warning: Table 7-3 • Info: Table 7-5
    ::srci::UINT AlarmMessageCode = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AbortMeasuringInputRecvData
struct AbortMeasuringInputRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CmdHeader
struct CmdHeader {
    /// Type of command - For more information see chapter 5.6.4.
    ::srci::CmdType CmdTyp = ::srci::CmdType::RobotTask;
    /// Specifies target buffer and processing behavior - For more information see chapter 5.6.4.5
    ::srci::ExecutionMode ExecMode = ::srci::ExecutionMode::SEQUENCE_PRIMARY;
    /// Parameter Sequence, used to identify sets of CMD parameter
    ::srci::BYTE ParSeq = 0;
    /// Priority of this command
    ::srci::PriorityLevel Priority = ::srci::PriorityLevel::VERY_HIGH;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AbortMeasuringInputSendData
struct AbortMeasuringInputSendData : CmdHeader {
    /// Define an active measurement that is to be aborted. • 0: Abort all existing measurement • >0:
    /// Abort the measurement with the specific MeasuringID
    ::srci::UINT MeasuringID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateNextCommandOutCmd
struct ActivateNextCommandOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateNextCommandParCmd
struct ActivateNextCommandParCmd {
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateNextCommandRecvData
struct ActivateNextCommandRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateNextCommandSendData
struct ActivateNextCommandSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: Undefined (default) - If no EmitterID is
    /// defined, the function returns an error message For more information see chapter 5.5.12.4
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AvoidSingularityOutCmd
struct AvoidSingularityOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AvoidSingularityParCmd
struct AvoidSingularityParCmd {
    /// Define in which way the singularity should be avoided
    ::srci::SingularityAvoidanceMode Mode = ::srci::SingularityAvoidanceMode::NO_CHANGE;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AvoidSingularityRecvData
struct AvoidSingularityRecvData : RspHeader {
    /// TRUE when robot is set to RA power state "Enabled".
    ::srci::BOOL Enabled = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AvoidSingularitySendData
struct AvoidSingularitySendData : CmdHeader {
    /// Set TRUE to activate avoid singularity mode
    ::srci::BOOL Enable = false;
    /// Define in which way the singularity should be avoided
    ::srci::SingularityAvoidanceMode Mode = ::srci::SingularityAvoidanceMode::NO_CHANGE;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotAxesFlags
struct RobotAxesFlags {
    /// Bit00 : Not used
    ::srci::BOOL Bit00 = false;
    /// Bit01 : Robot axis J1 - property depends of usage
    ::srci::BOOL AxisJ1 = false;
    /// Bit02 : Robot axis J2 - property depends of usage
    ::srci::BOOL AxisJ2 = false;
    /// Bit03 : Robot axis J3 - property depends of usage
    ::srci::BOOL AxisJ3 = false;
    /// Bit04 : Robot axis J4 - property depends of usage
    ::srci::BOOL AxisJ4 = false;
    /// Bit05 : Robot axis J5 - property depends of usage
    ::srci::BOOL AxisJ5 = false;
    /// Bit06 : Robot axis J6 - property depends of usage
    ::srci::BOOL AxisJ6 = false;
    /// Bit07 : Not used
    ::srci::BOOL Bit07 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ExternalAxesFlags
struct ExternalAxesFlags {
    /// Bit 00 : Not used
    ::srci::BOOL Bit00 = false;
    /// Bit 01 : External axis E1 - property depends of usage
    ::srci::BOOL AxisE1 = false;
    /// Bit 02 : External axis E2 - property depends of usage
    ::srci::BOOL AxisE2 = false;
    /// Bit 03 : External axis E3 - property depends of usage
    ::srci::BOOL AxisE3 = false;
    /// Bit 04 : External axis E4 - property depends of usage
    ::srci::BOOL AxisE4 = false;
    /// Bit 05 : External axis E5 - property depends of usage
    ::srci::BOOL AxisE5 = false;
    /// Bit 06 : External axis E6 - property depends of usage
    ::srci::BOOL AxisE6 = false;
    /// Bit 00 : Not used
    ::srci::BOOL Bit07 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// BrakeTestOutCmd
struct BrakeTestOutCmd {
    /// Indicates the result of the brake test of the robot axes related to the brake test. • TRUE: The
    /// brake test has been realized successfully. • FALSE: The brake test failed. See Table 6-757 for
    /// bit assignment.
    ::srci::RobotAxesFlags RobotAxesStatus;
    /// Indicates the result of the brake test of the external robot axes related to the brake test. •
    /// TRUE: The brake test has been realized successfully. • FALSE: The brake test failed. See Table
    /// 6-757 for bit assignment.
    ::srci::ExternalAxesFlags ExternalAxesStatus;
    /// Indicates the warning messages availability related to the brake functionality of the robot axes
    /// reported by the RC. • TRUE: One or more warning messages are available. • FALSE: No warning
    /// message is available. See Table 6-757 for bit assignment.
    ::srci::RobotAxesFlags RobotAxesWarning;
    /// Indicates the warning messages availability related to the brake functionality of the external
    /// robot axis reported by the RC. • TRUE: One or more warning messages are available. • FALSE: No
    /// warning message is available. See Table 6-757 for bit assignment.
    ::srci::ExternalAxesFlags ExternalAxesWarning;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// BrakeTestParCmd
struct BrakeTestParCmd {
    /// Defines which of the robot axis should be activated for the brake test. • TRUE (default): Axis
    /// activated. • FALSE: Axis deactivated. See Table 6-757 for bit assignment.
    ::srci::RobotAxesFlags RobotAxesActive = [] { ::srci::RobotAxesFlags v; v.AxisJ1 = true; v.AxisJ2 = true; v.AxisJ3 = true; v.AxisJ4 = true; v.AxisJ5 = true; v.AxisJ6 = true; return v; }();
    /// Defines which of the external robot axis should be activated for the brake test. • TRUE: Axis
    /// activated. • FALSE (default): Axis deactivated. See Table 6-757 for bit assignment.
    ::srci::ExternalAxesFlags ExternalAxesActive;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// BrakeTestRecvData
struct BrakeTestRecvData : RspHeader {
    /// Indicates the result of the brake test of the robot axes related to the brake test. • TRUE: The
    /// brake test has been realized successfully. • FALSE: The brake test failed. See Table 6-757 for
    /// bit assignment.
    ::srci::BYTE RobotAxesStatus = 0;
    /// Indicates the result of the brake test of the external robot axes related to the brake test. •
    /// TRUE: The brake test has been realized successfully. • FALSE: The brake test failed. See Table
    /// 6-757 for bit assignment.
    ::srci::BYTE ExternalAxesStatus = 0;
    /// Indicates the warning messages availability related to the brake functionality of the robot axes
    /// reported by the RC. • TRUE: One or more warning messages are available. • FALSE: No warning
    /// message is available. See Table 6-757 for bit assignment.
    ::srci::BYTE RobotAxesWarning = 0;
    /// Indicates the warning messages availability related to the brake functionality of the external
    /// robot axis reported by the RC. • TRUE: One or more warning messages are available. • FALSE: No
    /// warning message is available. See Table 6-757 for bit assignment.
    ::srci::BYTE ExternalAxesWarning = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// BrakeTestSendData
struct BrakeTestSendData : CmdHeader {
    /// Defines which of the robot axis should be activated for the brake test. • TRUE (default): Axis
    /// activated. • FALSE: Axis deactivated. See Table 6-757 for bit assignment.
    ::srci::BYTE RobotAxesActive = 0;
    /// Defines which of the external robot axis should be activated for the brake test. • TRUE: Axis
    /// activated. • FALSE (default): Axis deactivated. See Table 6-757 for bit assignment.
    ::srci::BYTE ExternalAxesActive = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CallSubprogramOutCmd
struct CallSubprogramOutCmd {
    /// Unique, system-generated ID of the instance of CallSubprogram. Can be used to specifically stop
    /// instance of a subprogram via the function Stop Subprogram (chapter 6.5.21) if multiinstancing is
    /// supported by RC
    ::srci::DINT InstanceID = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// The requested subprogram on the RC is in progress. Movement of the axes trough this subprogram
    /// is possible.
    ::srci::BOOL InProgress = false;
    /// Acyclic output parameters of the subprogram Array length adjusts to transmitted data (max 190
    /// bytes)
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::SUB_PROGRAM_DATA_MAX, ::srci::BYTE> ReturnData;
    /// Progress of the subprogram [%] (spec output Progress)
    ::srci::UINT Progress = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CallSubprogramParCmd
struct CallSubprogramParCmd {
    /// Program number of the subprogram in the RC
    ::srci::UINT JobID = 0;
    /// ID of associated trigger function: • 0: No Trigger (default) - No trigger related behavior • >0:
    /// Triggero - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Acyclic input parameters of the subprogram Array length adjusts to transmitted data (max 190
    /// bytes)
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::SUB_PROGRAM_DATA_MAX, ::srci::BYTE> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CallSubprogramRecvData
struct CallSubprogramRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// The requested subprogram on the RC is in progress. Movement of the axes trough this subprogram
    /// is possible.
    ::srci::BOOL InProgress = false;
    /// Acyclic output parameters of the subprogram Array length adjusts to transmitted data (max 190
    /// bytes)
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::SUB_PROGRAM_DATA_MAX, ::srci::BYTE> ReturnData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CallSubprogramSendData
struct CallSubprogramSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) - No trigger related behavior • >0:
    /// Triggero - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Program number of the subprogram in the RC
    ::srci::UINT JobID = 0;
    /// Acyclic input parameters of the subprogram Array length adjusts to transmitted data (max 190
    /// bytes)
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::SUB_PROGRAM_DATA_MAX, ::srci::BYTE> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CollisionDetectionOutCmd
struct CollisionDetectionOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CollisionDetectionParCmd
struct CollisionDetectionParCmd {
    /// Processing mode
    ::srci::ProcessingMode ProcessingMode = ::srci::ProcessingMode::BUFFERED;
    /// Defines the robot behavior after detecting the collision (at least one option must be
    /// supported):
    ::srci::CollisionReactionMode ReactionMode = ::srci::CollisionReactionMode::STANDING_STILL;
    /// Set TRUE to activate and FALSE to deactivate "CollisionDetection". Default: TRUE
    ::srci::BOOL ActivateMonitoring = true;
    /// Defines the type of threshold setting (at least one option must be supported)
    ::srci::ThresholdMode ThresholdMode = ::srci::ThresholdMode::AUTOMATIC;
    /// Defines the level of sensitivity of all axes. • 0..99: Sensitivity lower than robot vendor
    /// default. At minimum value "0" there is no sensitivity. The lower the value, the lower the
    /// sensitivity at the collision detection. • 100 (default): The value is aligned with the robot
    /// vendor-specific default value. • 101..200: Sensitivity higher than robot vendor default. At
    /// maximum value "200" highest possible sensitivity at the collision detection.
    ::srci::REAL Sensitivity = 100.0F;
    /// Defines the level of sensitivity of the respective axis. Values: • 0..99: Sensitivity lower than
    /// robot vendor default. At minimum value "0" there is no sensitivity and collision detection for
    /// the respective axis. The lower the value, the lower the sensitivity at the collision detection.
    /// • 100 (default): The value is aligned with the robot vendor-specific default value. • 101..200:
    /// Sensitivity higher than robot vendor default. At maximum value "200" highest possible
    /// sensitivity at the collision detection. Index: • [0]: J1 First joint of the robot. • [1]: J2
    /// Second joint of the robot. • [2] J3 Third joint of the robot. • [3] J4 Forth joint of the robot.
    /// • [4] J5 Fifth joint of the robot. • [5] J6 Six joint of the robot. • [6] J7 Seventh joint of
    /// the robot, if willbe used.
    ::srci::ARRAY<0, 6, ::srci::REAL> SensitivityAxis = [] { ::srci::ARRAY<0, 6, ::srci::REAL> v; v[0] = 100.0F; v[1] = 100.0F; v[2] = 100.0F; v[3] = 100.0F; v[4] = 100.0F; v[5] = 100.0F; v[6] = 100.0F; return v; }();
    /// Relates to "ThresholdMode" Manual. Defines the threshold of the torque for each robot axis. If
    /// the threshold is exceeded, the RA stops. Index: • [0] J1 First joint of the robot. • [1] J2
    /// Second joint of the robot. • [2] J3 Third joint of the robot. • [3] J4 Forth joint of the robot.
    /// • [4] J5 Fifth joint of the robot. • [5] J6 Six joint of the robot. • [6] J7 Seventh joint of
    /// the robot, if will be used
    ::srci::ARRAY<0, 6, ::srci::REAL> LimitAxis;
    /// Relates to "LimitAxis". Defines the unit of the threshold. • [0]: Percentage (%) (default) O •
    /// [1]: Newton meter (Nm). O • [2] Milliampere (mA).
    ::srci::USINT UnitLimitAxis = 0;
    /// Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CollisionDetectionRecvData
struct CollisionDetectionRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CollisionDetectionSendData
struct CollisionDetectionSendData : CmdHeader {
    /// Set TRUE to activate and FALSE to deactivate "CollisionDetection". Default: TRUE
    ::srci::BOOL ActivateMonitoring = false;
    /// Relates to "LimitAxis". Defines the unit of the threshold. • [0]: Percentage (%) (default) O •
    /// [1]: Newton meter (Nm). O • [2] Milliampere (mA).
    ::srci::USINT UnitLimitAxis = 0;
    /// Defines the type of threshold setting (at least one option must be supported)
    ::srci::ThresholdMode ThresholdMode = ::srci::ThresholdMode::AUTOMATIC;
    /// Defines the robot behavior after detecting the collision (at least one option must be
    /// supported):
    ::srci::CollisionReactionMode ReactionMode = ::srci::CollisionReactionMode::STANDING_STILL;
    /// Defines the level of sensitivity of all axes. • 0..99: Sensitivity lower than robot vendor
    /// default. At minimum value "0" there is no sensitivity. The lower the value, the lower the
    /// sensitivity at the collision detection. • 100 (default): The value is aligned with the robot
    /// vendor-specific default value. • 101..200: Sensitivity higher than robot vendor default. At
    /// maximum value "200" highest possible sensitivity at the collision detection.
    ::srci::INT Sensitivity = 0;
    /// Defines the level of sensitivity of the respective axis. Values: • 0..99: Sensitivity lower than
    /// robot vendor default. At minimum value "0" there is no sensitivity and collision detection for
    /// the respective axis. The lower the value, the lower the sensitivity at the collision detection.
    /// • 100 (default): The value is aligned with the robot vendor-specific default value. • 101..200:
    /// Sensitivity higher than robot vendor default. At maximum value "200" highest possible
    /// sensitivity at the collision detection. Index: • [0]: J1 First joint of the robot. • [1]: J2
    /// Second joint of the robot. • [2] J3 Third joint of the robot. • [3] J4 Forth joint of the robot.
    /// • [4] J5 Fifth joint of the robot. • [5] J6 Six joint of the robot. • [6] J7 Seventh joint of
    /// the robot, if willbe used.
    ::srci::ARRAY<0, 6, ::srci::INT> SensitivityAxis;
    /// Relates to "ThresholdMode" Manual. Defines the threshold of the torque for each robot axis. If
    /// the threshold is exceeded, the RA stops. Index: • [0] J1 First joint of the robot. • [1] J2
    /// Second joint of the robot. • [2] J3 Third joint of the robot. • [3] J4 Forth joint of the robot.
    /// • [4] J5 Fifth joint of the robot. • [5] J6 Six joint of the robot. • [6] J7 Seventh joint of
    /// the robot, if will be used
    ::srci::ARRAY<0, 6, ::srci::REAL> LimitAxis;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DataInSync
struct DataInSync {
    /// TRUE, if no tool has been modified
    ::srci::BOOL ToolsInSync = false;
    /// TRUE, if no frame has been modified
    ::srci::BOOL FramesInSync = false;
    /// TRUE, if no load has been modified
    ::srci::BOOL LoadsInSync = false;
    /// TRUE, if no work area has been modified
    ::srci::BOOL WorkAreasInSync = false;
    /// TRUE, if no software limit has been modified
    ::srci::BOOL SoftwareLimitsInSync = false;
    /// TRUE, if no default dynamic parameter has been modified
    ::srci::BOOL DefaultDynamicsInSync = false;
    /// TRUE, if no reference dynamic parameter has been modified
    ::srci::BOOL ReferenceDynamicsInSync = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ExchangeConfigurationOutCmd
struct ExchangeConfigurationOutCmd {
    /// Returns a metric of how many CMDs it can receive and manage at the same time
    ::srci::UINT LengthACR = 0;
    /// Highest index of available tools on the RC.
    ::srci::USINT HighestToolIndex = 0;
    /// Highest index of available frames on the RC.
    ::srci::USINT HighestFrameIndex = 0;
    /// Highest index of available loads on the RC.
    ::srci::USINT HighestLoadIndex = 0;
    /// Highest index of available work areas on the RC.
    ::srci::USINT HighestWorkAreaIndex = 0;
    /// Datas which are synchronized
    ::srci::DataInSync DataInSync;
    /// Index of tool changed on RC
    ::srci::USINT ChangeIndexTool = 0;
    /// Index of frame changed on RC
    ::srci::USINT ChangeIndexFrame = 0;
    /// Index of load changed on RC
    ::srci::USINT ChangeIndexLoad = 0;
    /// Index of work area changed on RC
    ::srci::USINT ChangeIndexWorkArea = 0;
    /// Working hours of an RA connected to the RC
    ::srci::UDINT RAWorkingHours = 0;
    /// Signals that a brake test is required in the defined monitoring time (see chapter 6.5.27)
    ::srci::BOOL BrakeTestRequired = false;
    /// StepMode is active and set to ExactStop (see chapter 6.1.3)
    ::srci::BOOL StepModeExactStopActive = false;
    /// StepMode is active and set to Blending (see chapter 6.1.3)
    ::srci::BOOL StepModeBlendingActive = false;
    /// PathAccuracyMode is active (see chapter 6.5.22)
    ::srci::BOOL PathAccuracyMode = false;
    /// AvoidSingularity is active (see chapter 6.5.23)
    ::srci::BOOL AvoidSingularity = false;
    /// CollisionDetection is active (see chapter 6.5.35)
    ::srci::BOOL CollisionDetectionEnabled = false;
    /// Cyclic dynamics status bit Accelerating is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL AcceleratingSupported = false;
    /// Cyclic dynamics status bit Decelerating is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL DecceleratingSupported = false;
    /// Cyclic dynamics status bit ConstantVelocity is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL ConstantVelocitySupported = false;
    /// Signals that a safe referencing is required (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequired = false;
    /// Signals that a safe referencing is required soon (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequiredSoon = false;
    /// Total system hours of an RA connected to the RC. Must not be modifiable by the user. • 0:
    /// Invalid • >1: Total system hours
    ::srci::UDINT RCWorkingHours = 0;
    /// Number of server log entries
    ::srci::UINT NumberOfServerLogs = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DataEnableSync
struct DataEnableSync {
    /// Set TRUE (default), to activate the synchronizationrelated comparison mechanism for tool data
    ::srci::BOOL EnableSyncTool = true;
    /// Set TRUE (default), to activate the synchronizationrelated comparison mechanism for frame data
    ::srci::BOOL EnableSyncFrame = true;
    /// Set TRUE (default), to activate the synchronizationrelated comparison mechanism for load data
    ::srci::BOOL EnableSyncLoad = true;
    /// Set TRUE (default), to activate the synchronizationrelated comparison mechanism for work area
    /// data
    ::srci::BOOL EnableSyncWorkArea = true;
    /// Set TRUE (default), to activate the synchronizationrelated comparison mechanism for software
    /// limits
    ::srci::BOOL EnableSyncSWLimits = true;
    /// Set TRUE (default), to activate the synchronizationrelated comparison mechanism for default
    /// dynamics
    ::srci::BOOL EnableSyncDefaultDynamics = true;
    /// Set TRUE (default), to activate the synchronizationrelated comparison mechanism for reference
    /// dynamics
    ::srci::BOOL EnableSyncReferenceDynamics = true;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ExchangeConfigurationParCmd
struct ExchangeConfigurationParCmd {
    /// Defines up to which level of severity messages will be logged in the RC's server log
    ::srci::Severity LogLevel = ::srci::Severity::DEACTIVATE;
    /// Defines blending behavior for single move commands. One of the optional modes must be supported.
    /// • 0 (default): Move to end position Robot moves exactly the target position independently of the
    /// selected "BlendingMode" • 1: Wait at blending parameter Robot stops its movement when the
    /// specified blending parameter is reached
    ::srci::BOOL WaitAtBlendingZone = false;
    /// Allow a sequence switch from primary to secondary while a subprogram called via CallSubprogram
    /// (6.5.18) in the sequence is in progress
    ::srci::BOOL AllowSecSeqWhileSubprogram = false;
    /// Allows blending when CallSubprogram is called in sequence and removed afterwards. For more
    /// information see chapter 6.5.18. • 0 (default): Dynamic blending is prevented • 1: Dynamic
    /// blending is allowed
    ::srci::BOOL AllowDynamicBlending = false;
    /// Defines waiting time of RC between receiving a first move command when motion queue is empty and
    /// starting the first movement. See also chapter 5.6.8.
    ::srci::UINT DelayTime = 0;
    /// Define number of points required to calculate the blending. See also chapter 5.6.8.
    ::srci::UINT WaitForNrOfCmd = 0;
    /// Maximum allowed time between incrementation of LifeSign before communication error. • <10 ms:
    /// Invalid • 50 ms: default See also chapter 5.6.6.2.
    ::srci::UINT LifeSignTimeOut = 50;
    /// Defines a delay time between detecting an inconsistency of configuration data between server and
    /// client and executing the defined SyncReaction. Always positive. Default: 0 ms
    ::srci::UINT SyncDelay = 0;
    /// Specifies system reaction in case inconsistency of synchronization data is detected according to
    /// Table 6-81. For more information refer to chapter 5.6.7.2
    ::srci::SyncReaction SyncReaction = ::srci::SyncReaction::NO_REACTION;
    /// Datas which are synchronized
    ::srci::DataInSync DataInSync;
    /// Enable datas to synchronize
    ::srci::DataEnableSync DataEnableSync;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ExchangeConfigurationRecvData
struct ExchangeConfigurationRecvData : RspHeader {
    /// TRUE when function is exchanging data
    ::srci::BOOL Enabled = false;
    /// Reserve
    ::srci::BYTE Reserve1 = 0;
    /// Returns a metric of how many CMDs it can receive and manage at the same time
    ::srci::UINT LengthACR = 0;
    /// Highest index of available tools on the RC.
    ::srci::USINT HighestToolIndex = 0;
    /// Highest index of available frames on the RC.
    ::srci::USINT HighestFrameIndex = 0;
    /// Highest index of available loads on the RC.
    ::srci::USINT HighestLoadIndex = 0;
    /// Highest index of available work areas on the RC.
    ::srci::USINT HighestWorkAreaIndex = 0;
    /// Datas which are synchronized
    ::srci::DataInSync DataInSync;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Index of tool changed on RC
    ::srci::USINT ChangeIndexTool = 0;
    /// Index of frame changed on RC
    ::srci::USINT ChangeIndexFrame = 0;
    /// Index of load changed on RC
    ::srci::USINT ChangeIndexLoad = 0;
    /// Index of work area changed on RC
    ::srci::USINT ChangeIndexWorkArea = 0;
    /// Working hours of an RA connected to the RC
    ::srci::UDINT RAWorkingHours = 0;
    /// Status byte
    ::srci::BYTE StatusByte = 0;
    /// Status byte 23: bit 0 ConstantVelocitySupported, bit 1 SafeReferencingRequired, bit 2
    /// SafeReferencingRequiredSoon.
    ::srci::BYTE StatusByte2 = 0;
    /// Cyclic dynamics status bit ConstantVelocity is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL ConstantVelocitySupported = false;
    /// Signals that a safe referencing is required (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequired = false;
    /// Signals that a safe referencing is required soon (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequiredSoon = false;
    /// Total system hours of an RA connected to the RC. Must not be modifiable by the user. • 0:
    /// Invalid • >1: Total system hours
    ::srci::UDINT RCWorkingHours = 0;
    /// Number of server log entries (bytes 28..29 of the response)
    ::srci::UINT NumberOfServerLogs = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ExchangeConfigurationSendData
struct ExchangeConfigurationSendData : CmdHeader {
    /// Defines up to which level of severity messages will be logged in the RC's server log
    ::srci::Severity LogLevel = ::srci::Severity::DEACTIVATE;
    /// Miscellaneous control bits
    ::srci::BYTE CtrlByte = 0;
    /// Defines waiting time of RC between receiving a first move command when motion queue is empty and
    /// starting the first movement. See also chapter 5.6.8.
    ::srci::UINT DelayTime = 0;
    /// Define number of points required to calculate the blending. See also chapter 5.6.8.
    ::srci::UINT WaitForNrOfCmd = 0;
    /// Maximum allowed time between incrementation of LifeSign before communication error. • <10 ms:
    /// Invalid • 50 ms: default See also chapter 5.6.6.2.
    ::srci::UINT LifeSignTimeOut = 0;
    /// Defines a delay time between detecting an inconsistency of configuration data between server and
    /// client and executing the defined SyncReaction. Always positive. Default: 0 ms
    ::srci::UINT SyncDelay = 0;
    /// Specifies system reaction in case inconsistency of synchronization data is detected according to
    /// Table 6-81. For more information refer to chapter 5.6.7.2
    ::srci::SyncReaction SyncReaction = ::srci::SyncReaction::NO_REACTION;
    /// Reserve
    ::srci::BYTE Reserve1 = 0;
    /// Datas which are synchronized
    ::srci::DataInSync DataInSync;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Enable datas to synchronize
    ::srci::DataEnableSync DataEnableSync;
    /// Reserve
    ::srci::BYTE Reserve3 = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// FreeDriveOutCmd
struct FreeDriveOutCmd {
    /// TRUE while "FreeDrive" is active.
    ::srci::BOOL Enabled = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// FreeDriveParCmd
struct FreeDriveParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// FreeDriveRecvData
struct FreeDriveRecvData : RspHeader {
    /// TRUE when function is exchanging data
    ::srci::BOOL Enabled = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// FreeDriveSendData
struct FreeDriveSendData : CmdHeader {
    /// Set TRUE to activate "FreeDrive".
    ::srci::BOOL Enable = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotCartesianPositionBase
struct RobotCartesianPositionBase {
    /// TCP Position on the X-Axis
    ::srci::REAL X = 0.0F;
    /// TCP Position on the Y-Axis
    ::srci::REAL Y = 0.0F;
    /// TCP Position on the Z-Axis
    ::srci::REAL Z = 0.0F;
    /// Rotation around the X-Axis (RX)
    ::srci::REAL Rx = 0.0F;
    /// Rotation around the Y-Axis (RY)
    ::srci::REAL Ry = 0.0F;
    /// Rotation around the Z-Axis (RZ)
    ::srci::REAL Rz = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ArmConfigParameter
struct ArmConfigParameter {
    /// Configuration of shoulder
    ::srci::ArmConfigShoulder Shoulder = ::srci::ArmConfigShoulder::USE_CONFIG;
    /// Configuration of elbow
    ::srci::ArmConfigElbow Elbow = ::srci::ArmConfigElbow::USE_CONFIG;
    /// Configuration of wrist
    ::srci::ArmConfigWrist Wrist = ::srci::ArmConfigWrist::USE_CONFIG;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TurnNumber
struct TurnNumber {
    /// Turn number of J1
    ::srci::SINT J1Turns = 0;
    /// Turn number of J2
    ::srci::SINT J2Turns = 0;
    /// Turn number of J3
    ::srci::SINT J3Turns = 0;
    /// Turn number of J4
    ::srci::SINT J4Turns = 0;
    /// Turn number of J5
    ::srci::SINT J5Turns = 0;
    /// Turn number of J6
    ::srci::SINT J6Turns = 0;
    /// Turn number of E1
    ::srci::SINT E1Turns = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotCartesianPositionShort
struct RobotCartesianPositionShort : RobotCartesianPositionBase {
    /// Configuration data of the robot (Config)
    ::srci::ArmConfigParameter Config;
    /// Turn number of the axes (TurnNumber)
    ::srci::TurnNumber TurnNumber;
    /// Position of first external axis
    ::srci::REAL E1 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotCartesianPosition
struct RobotCartesianPosition : RobotCartesianPositionShort {
    /// Position of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotJointPosition
struct RobotJointPosition {
    /// Position [°] of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Position [°] of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Position [°] of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Position [°] of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Position [°] of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Position [°] of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
    /// Position [°] of first external axis
    ::srci::REAL E1 = 0.0F;
    /// Position [°] of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position [°] of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position [°] of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position [°] of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position [°] of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MeasuringInputResult
struct MeasuringInputResult {
    /// Measured robot position value at the rising edge of the digital input in selected coordinate
    /// systems (see input parameters ToolNo and FrameNo).
    ::srci::RobotCartesianPosition MeasuredCartesianPosition;
    /// Index of tool of returned position • 0: Flange • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame of returned position • 0: WCS • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Measured robot position value at the rising edge of the digital input in Joint position.
    ::srci::RobotJointPosition MeasuredJointPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MeasuringInputOutCmd
struct MeasuringInputOutCmd {
    /// FB is returning a unique ID for the called measurement.
    ::srci::UINT MeasuringID = 0;
    /// Measured robot position value at the rising edge of the digital input in selected coordinate
    /// systems (see input parameters ToolNo and FrameNo).
    ::srci::ARRAY<1, 2, ::srci::MeasuringInputResult> Measurings;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MeasuringInputParCmd
struct MeasuringInputParCmd {
    /// Type of measurement (at least one option must be supported):
    ::srci::MeasuringIoMode MeasuringMode = ::srci::MeasuringIoMode::MEASUREMENT_AT_NEXT_RISING_EDGE;
    /// Specifies the desired digital input register. More information about the different periphery
    /// register can be found in chapter 6.4
    ::srci::USINT Index = 0;
    /// Specifies the desired bit in the digital input register, that should be read. More information
    /// about the different periphery register can be found in chapter 6.4.
    ::srci::USINT BitNumber = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MeasuringInputRecvData
struct MeasuringInputRecvData : RspHeader {
    /// FB is returning a unique ID for the called measurement.
    ::srci::UINT MeasuringID = 0;
    /// Measured robot position value at the rising edge of the digital input in selected coordinate
    /// systems (see input parameters ToolNo and FrameNo).
    ::srci::ARRAY<1, 2, ::srci::MeasuringInputResult> Measurings;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MeasuringInputSendData
struct MeasuringInputSendData : CmdHeader {
    /// Type of measurement (at least one option must be supported):
    ::srci::MeasuringIoMode MeasuringMode = ::srci::MeasuringIoMode::MEASUREMENT_AT_NEXT_RISING_EDGE;
    /// Specifies the desired digital input register. More information about the different periphery
    /// register can be found in chapter 6.4
    ::srci::USINT Index = 0;
    /// Specifies the desired bit in the digital input register, that should be read. More information
    /// about the different periphery register can be found in chapter 6.4.
    ::srci::USINT BitNumber = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// OpenBrakeOutCmd
struct OpenBrakeOutCmd {
    /// TRUE when "OpenBrake" is active.
    ::srci::BOOL Enabled = false;
    /// Indicates the brake release status of the main robot axes. • TRUE: The brake of the axis is
    /// opened. • FALSE: The brake of the axis is closed. See Table 6-698 for bit assignment
    ::srci::RobotAxesFlags RobotAxesBrakeReleased;
    /// Indicates the brake release status of the external robot axes. • TRUE: The brake of the axis is
    /// opened. • FALSE: The brake of the axis is closed/not supported See Table 6-698 for bit
    /// assignment
    ::srci::ExternalAxesFlags ExternalAxesBrakeReleased;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// OpenBrakeParCmd
struct OpenBrakeParCmd {
    /// Defines which brake of the robot axes must be released. • TRUE: Open the brake of the axis. •
    /// FALSE (default): Close the brake of the axis.
    ::srci::RobotAxesFlags RobotAxesBrakeRelease;
    /// Defines which brake of the external robot axis must be released. • TRUE: Open the brake of the
    /// axis. • FALSE (default): Close the brake of the axis. See Table 6-698 for bit assignment.
    ::srci::ExternalAxesFlags ExternalAxesBrakeRelease;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// OpenBrakeRecvData
struct OpenBrakeRecvData : RspHeader {
    /// TRUE when "OpenBrake" is active.
    ::srci::BYTE Enabled = 0;
    /// Indicates the brake release status of the main robot axes. • TRUE: The brake of the axis is
    /// opened. • FALSE: The brake of the axis is closed. See Table 6-698 for bit assignment
    ::srci::BYTE RobotAxesBrakeReleased = 0;
    /// Indicates the brake release status of the external robot axes. • TRUE: The brake of the axis is
    /// opened. • FALSE: The brake of the axis is closed/not supported See Table 6-698 for bit
    /// assignment
    ::srci::BYTE ExternalAxesBrakeReleased = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// OpenBrakeSendData
struct OpenBrakeSendData : CmdHeader {
    /// Defines which brake of the robot axes must be released. • TRUE: Open the brake of the axis. •
    /// FALSE (default): Close the brake of the axis.
    ::srci::BYTE RobotAxesBrakeRelease = 0;
    /// Defines which brake of the external robot axis must be released. • TRUE: Open the brake of the
    /// axis. • FALSE (default): Close the brake of the axis. See Table 6-698 for bit assignment.
    ::srci::BYTE ExternalAxesBrakeRelease = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// PathAccuracyModeOutCmd
struct PathAccuracyModeOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// PathAccuracyModeParCmd
struct PathAccuracyModeParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// PathAccuracyModeRecvData
struct PathAccuracyModeRecvData : RspHeader {
    /// TRUE while PathAccuracyMode is active
    ::srci::BOOL Enabled = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// PathAccuracyModeSendData
struct PathAccuracyModeSendData : CmdHeader {
    /// Set TRUE to activate monitoring of work areas
    ::srci::BOOL Enable = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadCallSubprogramCyclicOutCmd
struct ReadCallSubprogramCyclicOutCmd {
    /// Cyclic input data of subprogram size from RobotLibraryConstants.CYCLIC_SUB_PROGRAM_DATA_MAX
    ::srci::ARRAY<0, 25, ::srci::BYTE> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadCallSubprogramCyclicParCmd
struct ReadCallSubprogramCyclicParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSafeReferencePositionOutCmd
struct ReadSafeReferencePositionOutCmd {
    /// Number of existing reference positions on the RC; 0 if no position is defined
    ::srci::USINT NumberOfPositions = 0;
    /// Absolute safe reference position of the robot in joint position • J1..J6: Position [°] of the
    /// joints of the robot • E1..E6: Position of the external axes
    ::srci::RobotJointPosition Position;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSafeReferencePositionParCmd
struct ReadSafeReferencePositionParCmd {
    /// Safe referencing position index • 0: Invalid • 1 (default): Read safe reference position 1 • >1:
    /// Read the safe reference position according to the index, if available
    ::srci::USINT Index = 1;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSafeReferencePositionRecvData
struct ReadSafeReferencePositionRecvData : RspHeader {
    /// Number of existing reference positions on the RC; 0 if no position is defined
    ::srci::USINT NumberOfPositions = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Absolute safe reference position of the robot in joint position • J1..J6: Position [°] of the
    /// joints of the robot • E1..E6: Position of the external axes
    ::srci::RobotJointPosition Position;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSafeReferencePositionSendData
struct ReadSafeReferencePositionSendData : CmdHeader {
    /// Safe referencing position index (0: invalid, >0: index of the safe reference position)
    ::srci::USINT Index = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SafeReferencingOutCmd
struct SafeReferencingOutCmd {
    /// Status of the referencing process: • 0: Safe referencing not started • 1: Safe referencing in
    /// progress • 2: Referencing successfully completed for all required positions • 3: Additional
    /// position needs to be referenced • 4: Additional user input required
    ::srci::USINT Status = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SafeReferencingParCmd
struct SafeReferencingParCmd {
    /// Absolute safe referencing position of the robot in joint position • J1..J6: Position [°] of the
    /// joints of the robot • E1..E6: Position of the external axes
    ::srci::RobotJointPosition JointPosition;
    /// Maximum permissible distance [mm] between the current TCP location and the target position
    /// defined via "JointPosition" (sphere around "JointPosition"): • <0 (default): Do not use a
    /// maximum distance • 0: Current position and "JointPosition" must be identical • >0: Use the
    /// parameter value as maximum distance
    ::srci::REAL MaximumDistance = -1.0F;
    /// Velocity of the movement in % of nominal velocity • <0%: (default) - Use default velocity • 0%:
    /// - Use internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration of the movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration of the movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SafeReferencingRecvData
struct SafeReferencingRecvData : RspHeader {
    /// Status of the referencing process: • 0: Safe referencing not started • 1: Safe referencing in
    /// progress • 2: Referencing successfully completed for all required positions • 3: Additional
    /// position needs to be referenced • 4: Additional user input required
    ::srci::USINT Status = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SafeReferencingSendData
struct SafeReferencingSendData : CmdHeader {
    /// Velocity in % of nominal velocity multiplied by 100 (16#FFFF: default)
    ::srci::UINT VelocityRate = 0;
    /// Acceleration in % of nominal acceleration multiplied by 100 (16#FFFF: default)
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration in % of nominal deceleration multiplied by 100 (16#FFFF: default)
    ::srci::UINT DecelerationRate = 0;
    /// Jerk in % of nominal jerk multiplied by 100 (16#FFFF: default)
    ::srci::UINT JerkRate = 0;
    /// Index of tool
    ::srci::USINT ToolNo = 0;
    /// Maximum permissible distance [mm] between the current TCP location and the target position
    /// defined via "JointPosition" (sphere around "JointPosition"): • <0 (default): Do not use a
    /// maximum distance • 0: Current position and "JointPosition" must be identical • >0: Use the
    /// parameter value as maximum distance
    ::srci::REAL MaximumDistance = 0.0F;
    /// Absolute safe referencing position of the robot in joint position • J1..J6: Position [°] of the
    /// joints of the robot • E1..E6: Position of the external axes
    ::srci::RobotJointPosition JointPosition;
    /// Time [ms] for the movement to reach the target position (0: not used)
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ShiftPositionOutCmd
struct ShiftPositionOutCmd {
    /// Tool index
    ::srci::RobotCartesianPosition TransformedPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// IEC_TIMESTAMP
struct IEC_TIMESTAMP {
    /// Date
    ::srci::UINT IEC_DATE = 0;
    /// Time
    ::srci::TOD IEC_TIME = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// FrameData
struct FrameData {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Frame to which the shifting and rotation is relative M
    ::srci::USINT ReferenceFrame = 0;
    /// Origin of the coordinate system relative to the BCS/WCS/UCS X value [mm]
    ::srci::REAL X = 0.0F;
    /// Origin of the coordinate system relative to the BCS/WCS/UCS Y value [mm]
    ::srci::REAL Y = 0.0F;
    /// Origin of the coordinate system relative to the BCS/WCS/UCS Z value [mm]
    ::srci::REAL Z = 0.0F;
    /// Orientation of the coordinate system relative to the BCS/WCS/UCS Rx value [°]
    ::srci::REAL Rx = 0.0F;
    /// Rx value [°]
    ::srci::REAL Ry = 0.0F;
    /// Rx value [°]
    ::srci::REAL Rz = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ShiftPositionParCmd
struct ShiftPositionParCmd {
    /// Define which method should be used to transform the position:
    ::srci::TransformMode Mode = ::srci::TransformMode::MIRROR_AT_POINT;
    /// Absolute coordinates of the position that will be transformed in the selected coordinate systems
    /// (see input parameter CoordinateSystem).
    ::srci::RobotCartesianPosition Position;
    /// Defines the reference frame ID to which the "Position" that will be transformed is relative. •
    /// 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Defines the reference frame ID to which the "TransformedPosition" should be relative. • 0: WCS
    /// (default) • 1..254: User frames
    ::srci::USINT TargetFrameNo = 0;
    /// Defines the frame data relevant for the transformation of the "Position". Relates to all "Mode"
    /// settings. The parameter includes the Frame ID to which the origin of the shifting and rotation
    /// is relative and the cartesian position of the origin
    ::srci::FrameData TransformationParameter_1;
    /// Relates to all "Mode" settings. Defines the enabled axis or plane as reference straight line or
    /// reference plain for the transformation
    ::srci::ReferenceElement TransformationParameter_2 = ::srci::ReferenceElement::NOT_USED;
    /// Defines the angle of rotation around the defined straight line. Related to "Mode" with the
    /// setting "Rotate around Straight Line".
    ::srci::REAL RotationAngle = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ShiftPositionRecvData
struct ShiftPositionRecvData : RspHeader {
    /// Tool index
    ::srci::RobotCartesianPosition TransformedPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ShiftPositionSendData
struct ShiftPositionSendData : CmdHeader {
    /// Defines the frame data relevant for the transformation of the "Position". Relates to all "Mode"
    /// settings. The parameter includes the Frame ID to which the origin of the shifting and rotation
    /// is relative and the cartesian position of the origin
    ::srci::FrameData TransformationParameter_1;
    /// Relates to all "Mode" settings. Defines the enabled axis or plane as reference straight line or
    /// reference plain for the transformation
    ::srci::ReferenceElement TransformationParameter_2 = ::srci::ReferenceElement::NOT_USED;
    /// Defines the angle of rotation around the defined straight line. Related to "Mode" with the
    /// setting "Rotate around Straight Line".
    ::srci::REAL RotationAngle = 0.0F;
    /// Define which method should be used to transform the position:
    ::srci::TransformMode Mode = ::srci::TransformMode::MIRROR_AT_POINT;
    /// Defines the reference frame ID to which the "Position" that will be transformed is relative. •
    /// 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Defines the reference frame ID to which the "TransformedPosition" should be relative. • 0: WCS
    /// (default) • 1..254: User frames
    ::srci::USINT TargetFrameNo = 0;
    /// Absolute coordinates of the position that will be transformed in the selected coordinate systems
    /// (see input parameter CoordinateSystem).
    ::srci::RobotCartesianPosition Position;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SoftSwitchTcpOutCmd
struct SoftSwitchTcpOutCmd {
    /// If TRUE, the RA is in a compliant movement.
    ::srci::BOOL SoftMovement = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SoftSwitchTcpParCmd
struct SoftSwitchTcpParCmd {
    /// Defines type of reference coordinate system at which the robot can be moved in a compliant
    /// manner.
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Index of tool or frame according to ReferenceType. • 0 (default): Flange/WS • 1..254: Tool/User
    /// frames
    ::srci::USINT ReferenceNo = 0;
    /// Relates to "LimitMode" with the setting "No limit defined". Defines for which cartesian axes the
    /// compliant motion is allowed. If TRUE, the direction is enabled. Default value is FALSE. See
    /// Table 6-765 for bit assignment.
    ::srci::BYTE CompliantAxes = 0;
    /// Defines which parameters will limit the space, where the robot complies (at least one option
    /// must be supported)
    ::srci::LimitMode LimitMode = ::srci::LimitMode::NO_LIMIT_DEFINED;
    /// Defines the type of the resistance force applied at the RA against the external force
    ::srci::ResistanceForceMode ResistanceForceMode = ::srci::ResistanceForceMode::RESISTANCE_FORCE_TCP;
    /// Relates to "ResistanceForceMode" with the setting "ResistanceForceTCP". Defines the resistance
    /// force level applied at the RA against the external force. • 0..99: Resistance is lower than
    /// robot vendor default. The lower the value, the easier the robot can be pushed away. • 100
    /// (default): The value is aligned with the robot vendor-specific default value. • 101..200:
    /// Resistance is higher than robot vendor default. At maximum value "200" highest possible
    /// resistance against external force
    ::srci::REAL ResistanceForceTCP = 0.0F;
    /// Relates to "ResistanceForceMode" with the setting "ResistanceForceAxis". Defines the resistance
    /// force level of the RA at the respective cartesian axis. 0..99: Resistance is lower than robot
    /// vendor default. The lower the value, the easier the robot can be pushed away. • 100 (default):
    /// The value is aligned with the robot vendor-specific default value. • 101..200: Resistance is
    /// higher than robot vendor default. At maximum value "200" highest possible resistance against
    /// external force. Index: • [0]: X-Axis O • [1]: Y-axis O • [2]: Z-axis O • [3]: RX-Direction O •
    /// [4]: RY-direction O • [5]: RZ-direction
    ::srci::ARRAY<0, 5, ::srci::REAL> ResistanceForceAxis;
    /// Relates to "LimitMode" with the setting "Limit defined". Limit values in the selected cartesian
    /// coordinate system (see input parameters ReferenceType and ReferenceNo). "0" is (default) the
    /// origin of the vector, the TCP position, at the start position of the robot. See Table 6-764 for
    /// the parameter index assignment.
    ::srci::ARRAY<0, 5, ::srci::REAL> VectorData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SoftSwitchTcpRecvData
struct SoftSwitchTcpRecvData : RspHeader {
    /// If TRUE, the RA is in a compliant movement.
    ::srci::BOOL SoftMovement = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SoftSwitchTcpSendData
struct SoftSwitchTcpSendData : CmdHeader {
    /// Defines which parameters will limit the space, where the robot complies (at least one option
    /// must be supported)
    ::srci::LimitMode LimitMode = ::srci::LimitMode::NO_LIMIT_DEFINED;
    /// Relates to "LimitMode" with the setting "No limit defined". Defines for which cartesian axes the
    /// compliant motion is allowed. If TRUE, the direction is enabled. Default value is FALSE. See
    /// Table 6-765 for bit assignment.
    ::srci::BYTE CompliantAxes = 0;
    /// Defines type of reference coordinate system at which the robot can be moved in a compliant
    /// manner.
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Index of tool or frame according to ReferenceType. • 0 (default): Flange/WS • 1..254: Tool/User
    /// frames
    ::srci::USINT ReferenceNo = 0;
    /// Relates to "ResistanceForceMode" with the setting "ResistanceForceTCP". Defines the resistance
    /// force level applied at the RA against the external force. • 0..99: Resistance is lower than
    /// robot vendor default. The lower the value, the easier the robot can be pushed away. • 100
    /// (default): The value is aligned with the robot vendor-specific default value. • 101..200:
    /// Resistance is higher than robot vendor default. At maximum value "200" highest possible
    /// resistance against external force
    ::srci::INT ResistanceForceTCP = 0;
    /// Relates to "ResistanceForceMode" with the setting "ResistanceForceAxis". Defines the resistance
    /// force level of the RA at the respective cartesian axis. 0..99: Resistance is lower than robot
    /// vendor default. The lower the value, the easier the robot can be pushed away. • 100 (default):
    /// The value is aligned with the robot vendor-specific default value. • 101..200: Resistance is
    /// higher than robot vendor default. At maximum value "200" highest possible resistance against
    /// external force. Index: • [0]: X-Axis O • [1]: Y-axis O • [2]: Z-axis O • [3]: RX-Direction O •
    /// [4]: RY-direction O • [5]: RZ-direction
    ::srci::ARRAY<0, 5, ::srci::UINT> ResistanceForceAxis;
    /// Relates to "LimitMode" with the setting "Limit defined". Limit values in the selected cartesian
    /// coordinate system (see input parameters ReferenceType and ReferenceNo). "0" is (default) the
    /// origin of the vector, the TCP position, at the start position of the robot. See Table 6-764 for
    /// the parameter index assignment.
    ::srci::ARRAY<0, 5, ::srci::REAL> VectorData;
    /// Defines the type of the resistance force applied at the RA against the external force
    ::srci::ResistanceForceMode ResistanceForceMode = ::srci::ResistanceForceMode::RESISTANCE_FORCE_TCP;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// StopSubprogramOutCmd
struct StopSubprogramOutCmd {
    /// OriginID of the stopped subprogram (spec 5.5.12.4 EmitterID, ListenerID, FollowID and OriginID)
    /// (comment missing)
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// StopSubprogramParCmd
struct StopSubprogramParCmd {
    /// Defines how target subprogram is defined
    ::srci::StopMode StopMode = ::srci::StopMode::STOP_JOB_ID;
    /// JobID or InstanceID of target subprogram according to selected StopMode • Refers to StopMode 0
    /// (Stop via JobID) and 1 (Stop via InstanceID). • -1: Invalid (default)
    ::srci::DINT TargetID = 0;
    /// Defines the target sequence in which the command will be executed
    ::srci::SequenceFlag SequenceFlag = ::srci::SequenceFlag::NO_SEQUENCE;
    /// ID of associated trigger function: • 0: No Trigger (default) - No trigger related behavior • >0:
    /// Triggero - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// StopSubprogramRecvData
struct StopSubprogramRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// StopSubprogramSendData
struct StopSubprogramSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) - No trigger related behavior • >0:
    /// Triggero - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// JobID or InstanceID of target subprogram according to selected StopMode • Refers to StopMode 0
    /// (Stop via JobID) and 1 (Stop via InstanceID). • -1: Invalid (default)
    ::srci::UINT TargetID = 0;
    /// Defines how target subprogram is defined
    ::srci::USINT StopMode = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UnitMeasurementOutCmd
struct UnitMeasurementOutCmd {
    /// TRUE, while the measurement is active.
    ::srci::BOOL MeasurementActive = false;
    /// Measurement result depending on the measurement type setting of the "MeasuringMode".
    ::srci::REAL Result = 0.0F;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UnitMeasurementParCmd
struct UnitMeasurementParCmd {
    /// Reaction type of measurement in relation to the trigger signal with the "ListenerID > 0" (at
    /// least one option must be supported):
    ::srci::TriggerModeMeasurement TriggerMode = ::srci::TriggerModeMeasurement::NO_TRIGGER;
    /// Relates to "TriggerMode" "No trigger related behavior". Set TRUE to start first measurement. Set
    /// TRUE again to receive new result data referring to previous rising edge of NewMeasurement.
    ::srci::BOOL NewMeasurement = false;
    /// Type of measurement (at least one option must be supported). If the parameter is changed during
    /// the active measurement, the RC returns an error
    ::srci::MeasuringUnitMode MeasuringMode = ::srci::MeasuringUnitMode::VECTOR_LENGTH;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UnitMeasurementRecvData
struct UnitMeasurementRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Measurement result depending on the measurement type setting of the "MeasuringMode".
    ::srci::REAL Result = 0.0F;
    /// TRUE, while the measurement is active.
    ::srci::BOOL MeasurementActive = false;
    /// TRUE, when new result data was received from the RC.
    ::srci::USINT ResultNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UnitMeasurementSendData
struct UnitMeasurementSendData : CmdHeader {
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Reaction type of measurement in relation to the trigger signal with the "ListenerID > 0" (at
    /// least one option must be supported):
    ::srci::TriggerModeMeasurement TriggerMode = ::srci::TriggerModeMeasurement::NO_TRIGGER;
    /// Relates to "TriggerMode" "No trigger related behavior". Set TRUE to start first measurement. Set
    /// TRUE again to receive new result data referring to previous rising edge of NewMeasurement.
    ::srci::USINT MeasurementNo = 0;
    /// Type of measurement (at least one option must be supported). If the parameter is changed during
    /// the active measurement, the RC returns an error
    ::srci::MeasuringUnitMode MeasuringMode = ::srci::MeasuringUnitMode::VECTOR_LENGTH;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteCallSubprogramCyclicOutCmd
struct WriteCallSubprogramCyclicOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteCallSubprogramCyclicParCmd
struct WriteCallSubprogramCyclicParCmd {
    /// Cyclic input data of subprogram size from RobotLibraryConstants.CYCLIC_SUB_PROGRAM_DATA_MAX
    ::srci::ARRAY<0, 25, ::srci::BYTE> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachDirectOutCmd
struct MoveApproachDirectOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AuxOffset
struct AuxOffset {
    /// Offset in X-Direction
    ::srci::REAL X = 0.0F;
    /// Offset in Y-direction
    ::srci::REAL Y = 0.0F;
    /// Offset in Z-direction
    ::srci::REAL Z = 0.0F;
    /// Offset in Rx-Direction
    ::srci::REAL Rx = 0.0F;
    /// Offset in Ry-direction
    ::srci::REAL Ry = 0.0F;
    /// Offset in Rz-direction
    ::srci::REAL Rz = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachDirectParCmd
struct MoveApproachDirectParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset Offset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-407
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Factor by which VelocityRate is multiplied to define the velocity for the second segment of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity, Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 1.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachDirectRecvData
struct MoveApproachDirectRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachDirectSendData
struct MoveApproachDirectSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset Offset;
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Factor by which VelocityRate is multiplied to define the velocity for the second segment of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity, Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-407
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachLinearOutCmd
struct MoveApproachLinearOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachLinearParCmd
struct MoveApproachLinearParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset Offset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-389
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Factor by which VelocityRate is multiplied to define the velocity for the second segment of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity, Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 1.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachLinearRecvData
struct MoveApproachLinearRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveApproachLinearSendData
struct MoveApproachLinearSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset Offset;
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Factor by which VelocityRate is multiplied to define the velocity for the second segment of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity, Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-389
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesRelativeOutCmd
struct MoveAxesRelativeOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesRelativeParCmd
struct MoveAxesRelativeParCmd {
    /// Relative joint distance from the current or last target position to the end joint position
    ::srci::RobotJointPosition JointDistance;
    /// Axes velocity in % of nominal velocity. • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesRelativeRecvData
struct MoveAxesRelativeRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesRelativeSendData
struct MoveAxesRelativeSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Axes velocity in % of nominal velocity. • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Relative joint distance from the current or last target position to the end joint position
    ::srci::RobotJointPosition JointDistance;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularAbsoluteOutCmd
struct MoveCircularAbsoluteOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularAbsoluteParCmd
struct MoveCircularAbsoluteParCmd {
    /// Specifies the meaning of the input parameter "AuxPoint".
    ::srci::CircMode CircMode = ::srci::CircMode::BORDER;
    /// Auxiliary position of the robot in the specified coordinate system, used in for the circle path
    /// calculation.
    ::srci::RobotCartesianPosition AuxPoint;
    /// Specifies the circle’s plane when CircMode = 2 is selected
    ::srci::CircPlane CircPlane = ::srci::CircPlane::XZ_PLANE;
    /// Relates to CircMode =1: Permissible deviation of the distances from starting point to center
    /// point, from auxiliary point to center point and from end point to center point. These distances
    /// must be identical to travel a circular path. When the distance from a point to the center point
    /// is within the allowed deviation, the position of the center point is adjusted to the mean
    /// internally. If the deviation is greater than the specified Tolerance, the command returns an
    /// error. See also Figure 6-106.
    ::srci::REAL Tolerance = 0.0F;
    /// Absolute end position of the robot in the specified coordinate system. If "CircMode" = 2 this
    /// position is ignored
    ::srci::RobotCartesianPosition EndPoint;
    /// Angle is only used when "CircMode" = 2. The circular angle defines the end position of the
    /// circular motion. The circular path is defined by the angle, the center point ("AuxPoint") and
    /// the actual position. Always positive
    ::srci::REAL Angle = 0.0F;
    /// Choice of the path
    ::srci::PathChoice PathChoice = ::srci::PathChoice::CLOCKWISE;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-346
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularAbsoluteRecvData
struct MoveCircularAbsoluteRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularAbsoluteSendData
struct MoveCircularAbsoluteSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Auxiliary position of the robot in the specified coordinate system, used in for the circle path
    /// calculation.
    ::srci::RobotCartesianPosition AuxPoint;
    /// Absolute end position of the robot in the specified coordinate system. If "CircMode" = 2 this
    /// position is ignored
    ::srci::RobotCartesianPosition EndPoint;
    /// Specifies the meaning of the input parameter "AuxPoint".
    ::srci::CircMode CircMode = ::srci::CircMode::BORDER;
    /// Specifies the circle’s plane when CircMode = 2 is selected
    ::srci::CircPlane CircPlane = ::srci::CircPlane::XZ_PLANE;
    /// Relates to CircMode =1: Permissible deviation of the distances from starting point to center
    /// point, from auxiliary point to center point and from end point to center point. These distances
    /// must be identical to travel a circular path. When the distance from a point to the center point
    /// is within the allowed deviation, the position of the center point is adjusted to the mean
    /// internally. If the deviation is greater than the specified Tolerance, the command returns an
    /// error. See also Figure 6-106.
    ::srci::REAL Tolerance = 0.0F;
    /// Angle is only used when "CircMode" = 2. The circular angle defines the end position of the
    /// circular motion. The circular path is defined by the angle, the center point ("AuxPoint") and
    /// the actual position. Always positive
    ::srci::REAL Angle = 0.0F;
    /// Choice of the path
    ::srci::BOOL PathChoice = false;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-346
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularCamOutCmd
struct MoveCircularCamOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularCamParCmd
struct MoveCircularCamParCmd {
    /// Specifies the meaning of the input parameter "AuxPoint".
    ::srci::CircMode CircMode = ::srci::CircMode::BORDER;
    /// Auxiliary position of the robot in the specified coordinate system, used in for the circle path
    /// calculation.
    ::srci::RobotCartesianPosition AuxPoint;
    /// Specifies the circle’s plane when CircMode = 2 is selected
    ::srci::CircPlane CircPlane = ::srci::CircPlane::XZ_PLANE;
    /// Relates to CircMode =1: Permissible deviation of the distances from starting point to center
    /// point, from auxiliary point to center point and from end point to center point. These distances
    /// must be identical to travel a circular path. When the distance from a point to the center point
    /// is within the allowed deviation, the position of the center point is adjusted to the mean
    /// internally. If the deviation is greater than the specified Tolerance, the command returns an
    /// error. See also Figure 6-106.
    ::srci::REAL Tolerance = 0.0F;
    /// Absolute end position of the robot in the specified coordinate system. If "CircMode" = 2 this
    /// position is ignored
    ::srci::RobotCartesianPosition EndPoint;
    /// Angle is only used when "CircMode" = 2. The circular angle defines the end position of the
    /// circular motion. The circular path is defined by the angle, the center point ("AuxPoint") and
    /// the actual position. Always positive
    ::srci::REAL Angle = 0.0F;
    /// Choice of the path
    ::srci::PathChoice PathChoice = ::srci::PathChoice::CLOCKWISE;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-561
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Specifies the desired byte address that shall be written
    ::srci::USINT Index = 0;
    /// Specifies which output may be written
    ::srci::BYTE OutputBitmask = 0;
    /// Value of Digital Output
    ::srci::BYTE Value = 0;
    /// Reference position for the trigger point (at least one option must be supported): • 0: Start
    /// position (default) O • 1: End position
    ::srci::BOOL RelativePosition = false;
    /// Time delay [ms] for the trigger point
    ::srci::UINT TriggerDelay = 0;
    /// Offset in percentage of the movement towards the trigger point in relation to the reference
    /// position
    ::srci::REAL TriggerDistance = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularCamRecvData
struct MoveCircularCamRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularCamSendData
struct MoveCircularCamSendData : CmdHeader {
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Auxiliary position of the robot in the specified coordinate system, used in for the circle path
    /// calculation.
    ::srci::RobotCartesianPosition AuxPoint;
    /// Absolute end position of the robot in the specified coordinate system. If "CircMode" = 2 this
    /// position is ignored
    ::srci::RobotCartesianPosition EndPoint;
    /// Time delay [ms] for the trigger point
    ::srci::UINT TriggerDelay = 0;
    /// Offset in percentage of the movement towards the trigger point in relation to the reference
    /// position
    ::srci::REAL TriggerDistance = 0.0F;
    /// Specifies the meaning of the input parameter "AuxPoint".
    ::srci::CircMode CircMode = ::srci::CircMode::BORDER;
    /// Specifies the circle’s plane when CircMode = 2 is selected
    ::srci::CircPlane CircPlane = ::srci::CircPlane::XZ_PLANE;
    /// Relates to CircMode =1: Permissible deviation of the distances from starting point to center
    /// point, from auxiliary point to center point and from end point to center point. These distances
    /// must be identical to travel a circular path. When the distance from a point to the center point
    /// is within the allowed deviation, the position of the center point is adjusted to the mean
    /// internally. If the deviation is greater than the specified Tolerance, the command returns an
    /// error. See also Figure 6-106.
    ::srci::REAL Tolerance = 0.0F;
    /// Angle is only used when "CircMode" = 2. The circular angle defines the end position of the
    /// circular motion. The circular path is defined by the angle, the center point ("AuxPoint") and
    /// the actual position. Always positive
    ::srci::REAL Angle = 0.0F;
    /// Choice of the path
    ::srci::BOOL PathChoice = false;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept Specifies the desired byte address that shall be written
    ::srci::USINT Index = 0;
    /// Reference position for the trigger point (at least one option must be supported): • 0: Start
    /// position (default) O • 1: End position
    ::srci::BOOL RelativePosition = false;
    /// Specifies which output may be written
    ::srci::BYTE OutputBitmask = 0;
    /// Value of Digital Output
    ::srci::BYTE Value = 0;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-561
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Reseve
    ::srci::BYTE Reserve = 0;
    /// Time
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularRelativeOutCmd
struct MoveCircularRelativeOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularRelativeParCmd
struct MoveCircularRelativeParCmd {
    /// Specifies the meaning of the input parameter "AuxPoint".
    ::srci::CircMode CircMode = ::srci::CircMode::BORDER;
    /// Auxiliary position of the robot in the specified coordinate system, used in for the circle path
    /// calculation.
    ::srci::RobotCartesianPosition AuxPoint;
    /// Specifies the circle’s plane when CircMode = 2 is selected
    ::srci::CircPlane CircPlane = ::srci::CircPlane::XZ_PLANE;
    /// Relates to CircMode =1: Permissible deviation of the distances from starting point to center
    /// point, from auxiliary point to center point and from end point to center point. These distances
    /// must be identical to travel a circular path. When the distance from a point to the center point
    /// is within the allowed deviation, the position of the center point is adjusted to the mean
    /// internally. If the deviation is greater than the specified Tolerance, the command returns an
    /// error. See also Figure 6-106.
    ::srci::REAL Tolerance = 0.0F;
    /// Absolute end position of the robot in the specified coordinate system. If "CircMode" = 2 this
    /// position is ignored
    ::srci::RobotCartesianPosition EndPoint;
    /// Angle is only used when "CircMode" = 2. The circular angle defines the end position of the
    /// circular motion. The circular path is defined by the angle, the center point ("AuxPoint") and
    /// the actual position. Always positive
    ::srci::REAL Angle = 0.0F;
    /// Choice of the path
    ::srci::PathChoice PathChoice = ::srci::PathChoice::CLOCKWISE;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-355
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularRelativeRecvData
struct MoveCircularRelativeRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveCircularRelativeSendData
struct MoveCircularRelativeSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Auxiliary position of the robot in the specified coordinate system, used in for the circle path
    /// calculation.
    ::srci::RobotCartesianPosition AuxPoint;
    /// Absolute end position of the robot in the specified coordinate system. If "CircMode" = 2 this
    /// position is ignored
    ::srci::RobotCartesianPosition EndPoint;
    /// Specifies the meaning of the input parameter "AuxPoint".
    ::srci::CircMode CircMode = ::srci::CircMode::BORDER;
    /// Specifies the circle’s plane when CircMode = 2 is selected
    ::srci::CircPlane CircPlane = ::srci::CircPlane::XZ_PLANE;
    /// Relates to CircMode =1: Permissible deviation of the distances from starting point to center
    /// point, from auxiliary point to center point and from end point to center point. These distances
    /// must be identical to travel a circular path. When the distance from a point to the center point
    /// is within the allowed deviation, the position of the center point is adjusted to the mean
    /// internally. If the deviation is greater than the specified Tolerance, the command returns an
    /// error. See also Figure 6-106.
    ::srci::REAL Tolerance = 0.0F;
    /// Angle is only used when "CircMode" = 2. The circular angle defines the end position of the
    /// circular motion. The circular path is defined by the angle, the center point ("AuxPoint") and
    /// the actual position. Always positive
    ::srci::REAL Angle = 0.0F;
    /// Choice of the path
    ::srci::BOOL PathChoice = false;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-355
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines type of reference coordinate system of the offset position
    ::srci::BOOL ReferenceType = false;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Time
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartDirectOutCmd
struct MoveDepartDirectOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartDirectParCmd
struct MoveDepartDirectParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from the actual position (comment of Approach, spec
    /// 6.3.24)
    ::srci::AuxOffset Offset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-416
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Factor by which VelocityRate is multiplied to define the velocity for the first segment of the
    /// motion (was 'second', spec 6.3.24). Always positive. • 0: use the minimal velocity • 1: use the
    /// velocity set with VelocityRate Input values below 1 to reduce velocity, Input values above 1 to
    /// increase velocity. See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 1.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartDirectRecvData
struct MoveDepartDirectRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartDirectSendData
struct MoveDepartDirectSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset Offset;
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Factor by which VelocityRate is multiplied to define the velocity for the second segment of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity, Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-416
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Defines type of reference coordinate system of the offset position
    ::srci::BOOL ReferenceType = false;
    /// Time
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartLinearOutCmd
struct MoveDepartLinearOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartLinearParCmd
struct MoveDepartLinearParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from the actual position (comment of Approach, spec
    /// 6.3.23)
    ::srci::AuxOffset Offset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-398
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Factor by which VelocityRate is multiplied to define the velocity for the first segment of the
    /// motion (was 'second', spec 6.3.23). Always positive. • 0: use the minimal velocity • 1: use the
    /// velocity set with VelocityRate Input values below 1 to reduce velocity, Input values above 1 to
    /// increase velocity. See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 1.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartLinearRecvData
struct MoveDepartLinearRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDepartLinearSendData
struct MoveDepartLinearSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset Offset;
    /// Define blending sphere with radius around auxiliary position. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance = 0.0F;
    /// Factor by which VelocityRate is multiplied to define the velocity for the second segment of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity, Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-398
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Defines type of reference coordinate system of the offset position
    ::srci::BOOL ReferenceType = false;
    /// Time
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectCamOutCmd
struct MoveDirectCamOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectCamParCmd
struct MoveDirectCamParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// Velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use internal
    /// minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-552
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Specifies the desired byte address that shall be written
    ::srci::USINT Index = 0;
    /// Specifies which output may be written
    ::srci::BYTE OutputBitmask = 0;
    /// Value of Digital Output
    ::srci::BYTE Value = 0;
    /// Reference position for the trigger point (at least one option must be supported): • 0: Start
    /// position (default) O • 1: End position
    ::srci::BOOL RelativePosition = false;
    /// Time delay [ms] for the trigger point
    ::srci::UINT TriggerDelay = 0;
    /// Offset in percentage of the movement towards the trigger point in relation to the reference
    /// position
    ::srci::REAL TriggerDistance = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectCamRecvData
struct MoveDirectCamRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectCamSendData
struct MoveDirectCamSendData : CmdHeader {
    /// Velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use internal
    /// minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Reserved (byte 15)
    ::srci::BYTE Reserve = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// Time delay [ms] for the trigger point
    ::srci::UINT TriggerDelay = 0;
    /// Offset in percentage of the movement towards the trigger point in relation to the reference
    /// position
    ::srci::REAL TriggerDistance = 0.0F;
    /// Specifies the desired byte address that shall be written
    ::srci::USINT Index = 0;
    /// Reference position for the trigger point (at least one option must be supported): • 0: Start
    /// position (default) O • 1: End position
    ::srci::BOOL RelativePosition = false;
    /// Specifies which output may be written
    ::srci::BYTE OutputBitmask = 0;
    /// Value of Digital Output
    ::srci::BYTE Value = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-552
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::USINT TurnMode = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectOffsetOutCmd
struct MoveDirectOffsetOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectOffsetParCmd
struct MoveDirectOffsetParCmd {
    /// Absolute reference coordinates in the selected coordinate system (see input parameters ToolNo
    /// and FrameNo).
    ::srci::RobotCartesianPosition ReferencePosition;
    /// Relative distance and rotation from ReferencePosition.
    ::srci::RobotCartesianPosition Offset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement.
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-373
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectOffsetRecvData
struct MoveDirectOffsetRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectOffsetSendData
struct MoveDirectOffsetSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement.
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute reference coordinates in the selected coordinate system (see input parameters ToolNo
    /// and FrameNo).
    ::srci::RobotCartesianPosition ReferencePosition;
    /// Relative distance and rotation from ReferencePosition.
    ::srci::RobotCartesianPosition Offset;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Reserve2
    ::srci::BYTE Reserve2 = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-373
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines type of reference coordinate system of the offset position
    ::srci::USINT ReferenceType = 0;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectRelativeOutCmd
struct MoveDirectRelativeOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectRelativeParCmd
struct MoveDirectRelativeParCmd {
    /// Relative distance and rotation from the current or last target position to the end point.
    ::srci::RobotCartesianPosition Distance;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-317
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectRelativeRecvData
struct MoveDirectRelativeRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectRelativeSendData
struct MoveDirectRelativeSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Reserver
    ::srci::BYTE Reserve2 = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Relative distance and rotation from the current or last target position to the end point.
    ::srci::RobotCartesianPosition Distance;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Reserve3
    ::srci::BYTE Reserve3 = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-317
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines type of reference coordinate system of the offset position
    ::srci::USINT ReferenceType = 0;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteJOutCmd
struct MoveLinearAbsoluteJOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteJParCmd
struct MoveLinearAbsoluteJParCmd {
    /// Absolute end position of the robot in Joint position.
    ::srci::RobotJointPosition JointPosition;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteJRecvData
struct MoveLinearAbsoluteJRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteJSendData
struct MoveLinearAbsoluteJSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute end position of the robot in Joint position.
    ::srci::RobotJointPosition JointPosition;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearCamOutCmd
struct MoveLinearCamOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearCamParCmd
struct MoveLinearCamParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-543
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Specifies the desired byte address that shall be written
    ::srci::USINT Index = 0;
    /// Specifies which output may be written
    ::srci::BYTE OutputBitmask = 0;
    /// Value of Digital Output
    ::srci::BYTE Value = 0;
    /// Reference position for the trigger point (at least one option must be supported): • 0: Start
    /// position (default) O • 1: End position
    ::srci::BOOL RelativePosition = false;
    /// Time delay [ms] for the trigger point
    ::srci::UINT TriggerDelay = 0;
    /// Offset in millimeters towards the trigger point in relation to the reference position
    ::srci::REAL TriggerDistance = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearCamRecvData
struct MoveLinearCamRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearCamSendData
struct MoveLinearCamSendData : CmdHeader {
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// Time delay [ms] for the trigger point
    ::srci::UINT TriggerDelay = 0;
    /// Offset in millimeters towards the trigger point in relation to the reference position
    ::srci::REAL TriggerDistance = 0.0F;
    /// Specifies the desired byte address that shall be written
    ::srci::USINT Index = 0;
    /// Reference position for the trigger point (at least one option must be supported): • 0: Start
    /// position (default) O • 1: End position
    ::srci::BOOL RelativePosition = false;
    /// Specifies which output may be written
    ::srci::BYTE OutputBitmask = 0;
    /// Value of Digital Output
    ::srci::BYTE Value = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-543
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::USINT TurnMode = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearOffsetOutCmd
struct MoveLinearOffsetOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearOffsetParCmd
struct MoveLinearOffsetParCmd {
    /// Absolute reference coordinates in the selected coordinate system (see input parameters ToolNo
    /// and FrameNo).
    ::srci::RobotCartesianPosition ReferencePosition;
    /// Relative distance and rotation from ReferencePosition.
    ::srci::RobotCartesianPosition Offset;
    /// Defines type of reference coordinate system of the offset position.
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-364
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearOffsetRecvData
struct MoveLinearOffsetRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearOffsetSendData
struct MoveLinearOffsetSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement.
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute reference coordinates in the selected coordinate system (see input parameters ToolNo
    /// and FrameNo).
    ::srci::RobotCartesianPosition ReferencePosition;
    /// Relative distance and rotation from ReferencePosition.
    ::srci::RobotCartesianPosition Offset;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Reserve2
    ::srci::BYTE Reserve2 = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-364
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines type of reference coordinate system of the offset position
    ::srci::USINT ReferenceType = 0;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearRelativeOutCmd
struct MoveLinearRelativeOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearRelativeParCmd
struct MoveLinearRelativeParCmd {
    /// Relative distance and rotation from the current or last target position to the end point
    ::srci::RobotCartesianPosition Distance;
    /// Defines type of reference coordinate system of the offset position.
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-308
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearRelativeRecvData
struct MoveLinearRelativeRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearRelativeSendData
struct MoveLinearRelativeSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement.
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Relative distance and rotation from the current or last target position to the end point
    ::srci::RobotCartesianPosition Distance;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-308
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines type of reference coordinate system of the offset position
    ::srci::USINT ReferenceType = 0;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceDirectOutCmd
struct MovePickPlaceDirectOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceDirectParCmd
struct MovePickPlaceDirectParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset ApproachOffset;
    /// Offset distance of auxiliary position from actual Position
    ::srci::AuxOffset DepartOffset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Define blending sphere with radius around auxiliary position 1. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_1 = 0.0F;
    /// Define blending sphere with radius around auxiliary position 2. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_2 = 0.0F;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-450
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Factor by which VelocityRate is multiplied to define the velocity for the linear segments of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity. Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 1.0F;
    /// TCP velocity in % of the velocity set with VelocityRate to define the velocity for the linear
    /// motions. Always positive. • 0%: use the minimal velocity • 100%: use the velocity set with
    /// VelocityRate
    ::srci::REAL ReductionRate = 100.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceDirectRecvData
struct MovePickPlaceDirectRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceDirectSendData
struct MovePickPlaceDirectSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement.
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset ApproachOffset;
    /// Offset distance of auxiliary position from actual Position
    ::srci::AuxOffset DepartOffset;
    /// Define blending sphere with radius around auxiliary position 1. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_1 = 0.0F;
    /// Define blending sphere with radius around auxiliary position 2. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_2 = 0.0F;
    /// Factor by which VelocityRate is multiplied to define the velocity for the linear segments of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity. Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-450
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines type of reference coordinate system of the offset position
    ::srci::USINT ReferenceType = 0;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceLinearOutCmd
struct MovePickPlaceLinearOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceLinearParCmd
struct MovePickPlaceLinearParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset ApproachOffset;
    /// Offset distance of auxiliary position from actual Position
    ::srci::AuxOffset DepartOffset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Define blending sphere with radius around auxiliary position 1. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_1 = 0.0F;
    /// Define blending sphere with radius around auxiliary position 2. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_2 = 0.0F;
    /// Factor by which VelocityRate is multiplied to define the velocity for the linear segments of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity. Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 1.0F;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-441
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceLinearRecvData
struct MovePickPlaceLinearRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MovePickPlaceLinearSendData
struct MovePickPlaceLinearSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement.
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition TargetPosition;
    /// Offset distance of auxiliary position from TargetPosition
    ::srci::AuxOffset ApproachOffset;
    /// Offset distance of auxiliary position from actual Position
    ::srci::AuxOffset DepartOffset;
    /// Define blending sphere with radius around auxiliary position 1. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_1 = 0.0F;
    /// Define blending sphere with radius around auxiliary position 2. For exact stop define
    /// AuxCornerDistance = 0
    ::srci::REAL AuxCornerDistance_2 = 0.0F;
    /// Factor by which VelocityRate is multiplied to define the velocity for the linear segments of the
    /// motion. Always positive. • 0: use the minimal velocity • 1: use the velocity set with
    /// VelocityRate Input values below 1 to reduce velocity. Input values above 1 to increase velocity.
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityCoefficient = 0.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the config byte inside the position according to Table 6-441
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines type of reference coordinate system of the offset position
    ::srci::USINT ReferenceType = 0;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ChangeSpeedOverrideOutCmd
struct ChangeSpeedOverrideOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ChangeSpeedOverrideParCmd
struct ChangeSpeedOverrideParCmd {
    /// Set value for override • 0% No movement of the robot • 10% default • ≤100%: use input parameter
    /// value
    ::srci::REAL Override = 10.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ChangeSpeedOverrideRecvData
struct ChangeSpeedOverrideRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ChangeSpeedOverrideSendData
struct ChangeSpeedOverrideSendData : CmdHeader {
    /// Set value for override • 0% No movement of the robot • 10% default • ≤100%: use input parameter
    /// value
    ::srci::UINT Override = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupContinueOutCmd
struct GroupContinueOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupContinueParCmd
struct GroupContinueParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupContinueRecvData
struct GroupContinueRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupContinueSendData
struct GroupContinueSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupInterruptOutCmd
struct GroupInterruptOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupInterruptParCmd
struct GroupInterruptParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupInterruptRecvData
struct GroupInterruptRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupInterruptSendData
struct GroupInterruptSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupJogOutCmd
struct GroupJogOutCmd {
    /// Relates to Incremental mode ON: TRUE, when robot’s TCP or axes have traversed distance of
    /// "IncrementalTranslation" or "IncrementalRotation"
    ::srci::BOOL DistanceReached = false;
    /// The command takes control of the motion of the according axis group
    ::srci::BOOL MotionActive = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// JogControl
struct JogControl {
    /// Mode Frame : Movement in positive direction X of selected frame Mode Tool : Movement in positive
    /// direction X of selected tool Mode Axes : Movement in positive direction joint 1
    ::srci::BOOL X_J1_Pos = false;
    /// Mode Frame : Movement in negative direction X of selected frame Mode Tool : Movement in negative
    /// direction X of selected tool Mode Axes : Movement in negative direction joint 1
    ::srci::BOOL X_J1_Neg = false;
    /// Mode Frame : Movement in positive direction Y of selected frame Mode Tool : Movement in positive
    /// direction Y of selected tool Mode Axes : Movement in positive direction joint 2
    ::srci::BOOL Y_J2_Pos = false;
    /// Mode Frame : Movement in negative direction Y of selected frame Mode Tool : Movement in negative
    /// direction Y of selected tool Mode Axes : Movement in negative direction joint 2
    ::srci::BOOL Y_J2_Neg = false;
    /// Mode Frame : Movement in positive direction Z of selected frame Mode Tool : Movement in positive
    /// direction Z of selected tool Mode Axes : Movement in positive direction joint 3
    ::srci::BOOL Z_J3_Pos = false;
    /// Mode Frame : Movement in negative direction Z of selected frame Mode Tool : Movement in negative
    /// direction Z of selected tool Mode Axes : Movement in negative direction joint 3
    ::srci::BOOL Z_J3_Neg = false;
    /// Mode Frame : Movement in positive direction Rx of selected frame Mode Tool : Movement in
    /// positive direction Rx of selected tool Mode Axes : Movement in positive direction joint 4
    ::srci::BOOL Rx_J4_Pos = false;
    /// Mode Frame : Movement in negative direction Rx of selected frame Mode Tool : Movement in
    /// negative direction Rx of selected tool Mode Axes : Movement in negative direction joint 4
    ::srci::BOOL Rx_J4_Neg = false;
    /// Mode Frame : Movement in positive direction Ry of selected frame Mode Tool : Movement in
    /// positive direction Ry of selected tool Mode Axes : Movement in positive direction joint 5
    ::srci::BOOL Ry_J5_Pos = false;
    /// Mode Frame : Movement in negative direction Ry of selected frame Mode Tool : Movement in
    /// negative direction Ry of selected tool Mode Axes : Movement in negative direction joint 5
    ::srci::BOOL Ry_J5_Neg = false;
    /// Mode Frame : Movement in positive direction Rz of selected frame Mode Tool : Movement in
    /// positive direction Rz of selected tool Mode Axes : Movement in positive direction joint 6
    ::srci::BOOL Rz_J6_Pos = false;
    /// Mode Frame : Movement in negative direction Rz of selected frame Mode Tool : Movement in
    /// negative direction Rz of selected tool Mode Axes : Movement in negative direction joint 6
    ::srci::BOOL Rz_J6_Neg = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in positive direction
    /// first external axis
    ::srci::BOOL E1_Pos = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in negative direction
    /// first external axis
    ::srci::BOOL E1_Neg = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in positive direction
    /// second external axis
    ::srci::BOOL E2_Pos = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in negative direction
    /// second external axis
    ::srci::BOOL E2_Neg = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in positive direction
    /// third external axis
    ::srci::BOOL E3_Pos = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in negative direction
    /// third external axis
    ::srci::BOOL E3_Neg = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in positive direction
    /// fourth external axis
    ::srci::BOOL E4_Pos = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in negative direction
    /// fourth external axis
    ::srci::BOOL E4_Neg = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in positive direction
    /// fifth external axis
    ::srci::BOOL E5_Pos = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in negative direction
    /// fifth external axis
    ::srci::BOOL E5_Neg = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in positive direction
    /// sixth external axis
    ::srci::BOOL E6_Pos = false;
    /// Mode Frame : not supported Mode Tool : not supported Mode Axes : Movement in negative direction
    /// sixts external axis
    ::srci::BOOL E6_Neg = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupJogParCmd
struct GroupJogParCmd {
    /// Specifies in which mode the robot is jogged
    ::srci::JogMode Mode = ::srci::JogMode::JOG_FRAME;
    /// Velocity in % of monitoring speed or ReferenceVelocity, depending on the currently active
    /// operation mode (T1 External/T2 External: Monitoring speed; Automatic External: ReferenceVelocity
    /// ) • 0%: No movement of the robot • 10%: default • ≤100%: use input parameter value
    ::srci::UINT Override = 10;
    /// Change to jog and define direction according to Mode. See Table 6-244
    ::srci::JogControl Control;
    /// Relates to Mode 0 (JogFrame) and 1 (JogTool) Index of tool • 0: Flange (default): • 1..254: Tool
    /// frames
    ::srci::USINT ToolNo = 0;
    /// Relates to Mode 0 (JogFrame) Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Increments for jogging translational axes for defined distance • 0: Incremental mode OFF
    /// (default) - Movement is active until "Control" is reset, or error occurs. • >0: Incremental mode
    /// ON - Movement is active until distance defined by input value is reached without changes to
    /// "Control", "Control" is reset, or error occurs
    ::srci::REAL IncrementalTranslation = 0.0F;
    /// Increments for jogging rotational axes for defined distance • 0: Incremental mode OFF (default)
    /// - Movement is active until "Control" is reset, or error occurs. • >0 Incremental mode ON: -
    /// Movement is active until distance defined by input value is reached without changes to
    /// "Control", "Control" is reset, or error occurs
    ::srci::REAL IncrementalRotation = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupJogRecvData
struct GroupJogRecvData : RspHeader {
    /// Status
    ::srci::BYTE Status = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupJogSendData
struct GroupJogSendData : CmdHeader {
    ::srci::BOOL Enable = false;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Relates to Mode 0 (JogFrame) and 1 (JogTool) Index of tool • 0: Flange (default): • 1..254: Tool
    /// frames
    ::srci::USINT ToolNo = 0;
    /// Relates to Mode 0 (JogFrame) Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Specifies in which mode the robot is jogged
    ::srci::JogMode Mode = ::srci::JogMode::JOG_FRAME;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Increments for jogging translational axes for defined distance • 0: Incremental mode OFF
    /// (default) - Movement is active until "Control" is reset, or error occurs. • >0: Incremental mode
    /// ON - Movement is active until distance defined by input value is reached without changes to
    /// "Control", "Control" is reset, or error occurs
    ::srci::REAL IncrementalTranslation = 0.0F;
    /// Increments for jogging rotational axes for defined distance • 0: Incremental mode OFF (default)
    /// - Movement is active until "Control" is reset, or error occurs. • >0 Incremental mode ON: -
    /// Movement is active until distance defined by input value is reached without changes to
    /// "Control", "Control" is reset, or error occurs
    ::srci::REAL IncrementalRotation = 0.0F;
    /// Velocity in % of monitoring speed or ReferenceVelocity, depending on the currently active
    /// operation mode (T1 External/T2 External: Monitoring speed; Automatic External: ReferenceVelocity
    /// ) • 0%: No movement of the robot • 10%: default • ≤100%: use input parameter value
    ::srci::UINT Override = 0;
    /// Change to jog and define direction according to Mode. See Table 6-244
    ::srci::ARRAY<0, 2, ::srci::BYTE> JogControl;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupStopOutCmd
struct GroupStopOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupStopParCmd
struct GroupStopParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupStopRecvData
struct GroupStopRecvData : RspHeader {
    /// Sequence whose commands were aborted (byte 4 of the response (spec GroupStop))
    ::srci::SINT AbortedSequence = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupStopSendData
struct GroupStopSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesAbsoluteOutCmd
struct MoveAxesAbsoluteOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesAbsoluteParCmd
struct MoveAxesAbsoluteParCmd {
    /// Absolute end position of the robot in Joint position.
    ::srci::RobotJointPosition JointPosition;
    /// Axes velocity in % of nominal velocity. • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesAbsoluteRecvData
struct MoveAxesAbsoluteRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveAxesAbsoluteSendData
struct MoveAxesAbsoluteSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Axes velocity in % of nominal velocity. • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute end position of the robot in Joint position.
    ::srci::RobotJointPosition JointPosition;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectAbsoluteOutCmd
struct MoveDirectAbsoluteOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectAbsoluteParCmd
struct MoveDirectAbsoluteParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Defines the usage of the config byte inside the position according to Table 6-274
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectAbsoluteRecvData
struct MoveDirectAbsoluteRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveDirectAbsoluteSendData
struct MoveDirectAbsoluteSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo).
    ::srci::RobotCartesianPosition Position;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Defines the usage of the config byte inside the position according to Table 6-274
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Reserve
    ::srci::BYTE Reserve3 = 0;
    /// Reserve
    ::srci::BYTE Reserve4 = 0;
    /// Time
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteOutCmd
struct MoveLinearAbsoluteOutCmd {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Unique system-generated ID of the trigger function when the function is called by the user. For
    /// more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteParCmd
struct MoveLinearAbsoluteParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-265
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteRecvData
struct MoveLinearAbsoluteRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveLinearAbsoluteSendData
struct MoveLinearAbsoluteSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities
    ::srci::USINT BlendingMode = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::USINT OriMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Relative distance and rotation from the current or last target position to the end point.
    ::srci::RobotCartesianPosition Position;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::USE_TURN_NUMBER;
    /// Defines the usage of the config byte inside the position according to Table 6-265
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Reserve2
    ::srci::BYTE Reserve2 = 0;
    /// Reserve3
    ::srci::BYTE Reserve3 = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReturnToPrimaryOutCmd
struct ReturnToPrimaryOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Tool index of target position of ReturnToPrimary • 0: Flange • 1..254: Tool frames
    ::srci::USINT PrimaryPosToolNo = 0;
    /// Frame index of target position of ReturnToPrimary • 0: WCS • 1..254: User frames
    ::srci::USINT PrimaryPosFrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReturnToPrimaryParCmd
struct ReturnToPrimaryParCmd {
    /// Defines target position when function is executed: • 0: Interrupt position (default) - Returns
    /// to position active, when interrupt was executed • 1: End position - Returns to target position
    /// of interrupted segment
    ::srci::ReturnMode ReturnMode = ::srci::ReturnMode::INTERRUPT_POSITION;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter is used if it is greater than 0 (default): Maximum allowed distance between current
    /// position and target position according to ReturnMode. If calculated distance is beyond specified
    /// Limit, RC returns an error
    ::srci::REAL DistanceLimit = 0.0F;
    /// Defines type of command movement. One of the optional modes must be supported
    ::srci::TrajectoryMode TrajectoryMode = ::srci::TrajectoryMode::INVALID;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::TIME MoveTime = 0;
    /// Set TRUE to deactivate comparison of • ToolData and FrameData • ToolNo and PrimaryPosToolNo •
    /// FrameNo and PrimaryPosFrameNo
    ::srci::BOOL AllowDifferences = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReturnToPrimaryRecvData
struct ReturnToPrimaryRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Tool index of target position of ReturnToPrimary • 0: Flange • 1..254: Tool frames
    ::srci::USINT PrimaryPosToolNo = 0;
    /// Frame index of target position of ReturnToPrimary • 0: WCS • 1..254: User frames
    ::srci::USINT PrimaryPosFrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReturnToPrimarySendData
struct ReturnToPrimarySendData : CmdHeader {
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Parameter is used if it is greater than 0 (default): Maximum allowed distance between current
    /// position and target position according to ReturnMode. If calculated distance is beyond specified
    /// Limit, RC returns an error
    ::srci::REAL DistanceLimit = 0.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter is used if it is greater than 0 (default) • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC if the
    /// time cannot be kept
    ::srci::UINT MoveTime = 0;
    /// Defines target position when function is executed: • 0: Interrupt position (default) - Returns
    /// to position active, when interrupt was executed • 1: End position - Returns to target position
    /// of interrupted segment
    ::srci::BOOL ReturnMode = false;
    /// Defines type of command movement. One of the optional modes must be supported
    ::srci::BOOL TrajectoryMode = false;
    ::srci::BOOL Enable = false;
    ::srci::BOOL AllowDifferences = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateCartesianPositionOutCmd
struct CalculateCartesianPositionOutCmd {
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT TargetToolNoReturn = 0;
    /// Index of target frame • 0: WCS • 1..254: User frames
    ::srci::USINT TargetFrameNoReturn = 0;
    /// Calculated cartesian position
    ::srci::RobotCartesianPosition CartesianPositionReturn;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateCartesianPositionParCmd
struct CalculateCartesianPositionParCmd {
    /// Index of initial frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT TargetFrameNo = 0;
    /// Robot cartesian position.
    ::srci::RobotCartesianPosition CartesianPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateCartesianPositionRecvData
struct CalculateCartesianPositionRecvData : RspHeader {
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT TargetToolNoReturn = 0;
    /// Index of target frame • 0: WCS • 1..254: User frames
    ::srci::USINT TargetFrameNoReturn = 0;
    /// Calculated cartesian position
    ::srci::RobotCartesianPosition CartesianPositionReturn;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateCartesianPositionSendData
struct CalculateCartesianPositionSendData : CmdHeader {
    /// Index of source frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT TargetFrameNo = 0;
    /// Robot cartesian position.
    ::srci::RobotCartesianPosition CartesianPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateForwardKinematicOutCmd
struct CalculateForwardKinematicOutCmd {
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT TargetToolNoReturn = 0;
    /// Index of target frame • 0: WCS • 1..254: User frames
    ::srci::USINT TargetFrameNoReturn = 0;
    /// Calculated cartesian position
    ::srci::RobotCartesianPosition CartesianPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateForwardKinematicParCmd
struct CalculateForwardKinematicParCmd {
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Calculate joint position
    ::srci::RobotJointPosition JointPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateForwardKinematicRecvData
struct CalculateForwardKinematicRecvData : RspHeader {
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT TargetToolNoReturn = 0;
    /// Index of target frame • 0: WCS • 1..254: User frames
    ::srci::USINT TargetFrameNoReturn = 0;
    /// Calculated cartesian position
    ::srci::RobotCartesianPosition CartesianPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateForwardKinematicSendData
struct CalculateForwardKinematicSendData : CmdHeader {
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Calculated joint position
    ::srci::RobotJointPosition JointPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateFrameOutCmd
struct CalculateFrameOutCmd {
    /// Date
    ::srci::UINT IEC_Date = 0;
    /// Time
    ::srci::TOD IEC_TIME = 0;
    /// Index of frame on which the calculated frame is depending • 0: WCS (default) • 1..254: User
    /// frames
    ::srci::USINT ReferenceFrame = 0;
    /// Position
    ::srci::RobotCartesianPositionBase Position;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateFrameParCmd
struct CalculateFrameParCmd {
    /// Define which method should be used to calculate the tool frame
    ::srci::FrameCalculationMode Mode = ::srci::FrameCalculationMode::THREE_POINT_METHOD;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Cartesian position in the positive direction of the X-Axis of the calculated frame coordinate
    /// system relative to the given frame
    ::srci::RobotCartesianPosition Position_X;
    /// Cartesian position in the XY-plane of the calculated frame coordinate system relative to the
    /// given frame.
    ::srci::RobotCartesianPosition Position_XY;
    /// Cartesian position of the origin of the calculated frame coordinate system relative to the given
    /// frame.
    ::srci::RobotCartesianPosition Origin;
    /// Cartesian position of the postponement of the origin of the calculated frame coordinate system
    /// relative to the given frame. Auxiliary position if the origin of the can’t be reached by the
    /// robot, i.e. because it is inside an object.
    ::srci::RobotCartesianPosition OriginShift;
    /// Index of frame on which the calculated frame is depending • 0: WCS (default) • 1..254: User
    /// frames
    ::srci::USINT ReferenceFrame = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateFrameRecvData
struct CalculateFrameRecvData : RspHeader {
    /// Date
    ::srci::UINT IEC_Date = 0;
    /// Time
    ::srci::TOD IEC_TIME = 0;
    /// Index of frame on which the calculated frame is depending • 0: WCS (default) • 1..254: User
    /// frames
    ::srci::USINT ReferenceFrame = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Position
    ::srci::RobotCartesianPositionBase Position;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateFrameSendData
struct CalculateFrameSendData : CmdHeader {
    /// Incremented with each position of the input parameter "PositionsArray" sent from the PLC to the
    /// RC. Default: 0
    ::srci::USINT DataIndex = 0;
    /// Set TRUE by the client, when according to the user selected "Mode" the final position of the
    /// input parameter "PositionsArray" is sent to the RC. Default: FALSE
    ::srci::BYTE DataComplete = 0;
    ::srci::BYTE Reserve = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Index of frame on which the calculated frame is depending • 0: WCS (default) • 1..254: User
    /// frames
    ::srci::USINT ReferenceFrame = 0;
    /// Define which method should be used to calculate the frame coordinate system: M • 0: Three-Point-
    /// Method (default) O • 1: Four-Point-Method O • 2: One-Point-Method
    ::srci::SINT Mode = 0;
    /// Cartesian position
    ::srci::RobotCartesianPosition Position;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateInverseKinematicOutCmd
struct CalculateInverseKinematicOutCmd {
    /// Calculated robot joint position
    ::srci::RobotJointPosition JointPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateInverseKinematicParCmd
struct CalculateInverseKinematicParCmd {
    /// cartesian position
    ::srci::RobotCartesianPosition CartesianPosition;
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateInverseKinematicRecvData
struct CalculateInverseKinematicRecvData : RspHeader {
    /// Calculated robot joint position
    ::srci::RobotJointPosition JointPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateInverseKinematicSendData
struct CalculateInverseKinematicSendData : CmdHeader {
    /// cartesian position
    ::srci::RobotCartesianPosition CartesianPosition;
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ToolData
struct ToolData {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Identification of physical tool Default: 0
    ::srci::USINT ID = 0;
    /// True: Tool fixed False: Tool on flange
    ::srci::BOOL ExternalTCP = false;
    /// Origin of the tool coordinate system relative to the flange coordinate system. X value [mm]
    ::srci::REAL X = 0.0F;
    /// Origin of the tool coordinate system relative to the flange coordinate system. Y value [mm]
    ::srci::REAL Y = 0.0F;
    /// Origin of the tool coordinate system relative to the flange coordinate system. Z value [mm]
    ::srci::REAL Z = 0.0F;
    /// Orientation of the tool coordinate system relative to the flange coordinate system RX value[°]
    ::srci::REAL Rx = 0.0F;
    /// Orientation of the tool coordinate system relative to the flange coordinate system RX value[°]
    ::srci::REAL Ry = 0.0F;
    /// Orientation of the tool coordinate system relative to the flange coordinate system RX value[°]
    ::srci::REAL Rz = 0.0F;
    /// Index of the payload Information of tool and workpiece weight, center of gravity and inertia
    ::srci::USINT LoadNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateToolOutCmd
struct CalculateToolOutCmd {
    /// Tool data
    ::srci::ToolData ToolData;
    /// Maximum error of deviation of the TCP position from the fix point in world coordinate system If
    /// not supported: • -1
    ::srci::REAL TCPMaxError = 0.0F;
    /// Average error of TCP position from the fix point in world coordinate system If not supported: •
    /// -1
    ::srci::REAL TCPMeanError = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateToolParCmd
struct CalculateToolParCmd {
    /// Define which method should be used to calculate the tool frame
    ::srci::ToolCalculationMode Mode = ::srci::ToolCalculationMode::TWO_POINT_Z_METHOD;
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// • True: Tool fixed • False: Tool on flange (default)
    ::srci::BOOL ExternalTCP = false;
    /// Positions in cartesian coordinates for the tool frame calculation.
    ::srci::ARRAY<0, 5, ::srci::RobotCartesianPosition> PositionsArray;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateToolRecvData
struct CalculateToolRecvData : RspHeader {
    /// Maximum error of deviation of the TCP position from the fix point in world coordinate system If
    /// not supported: • -1
    ::srci::REAL TCPMaxError = 0.0F;
    /// Average error of TCP position from the fix point in world coordinate system If not supported: •
    /// -1
    ::srci::REAL TCPMeanError = 0.0F;
    /// Tool data
    ::srci::ToolData ToolData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CalculateToolSendData
struct CalculateToolSendData : CmdHeader {
    ::srci::USINT DataIndex = 0;
    ::srci::BYTE DataComplete = 0;
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Define which method should be used to calculate the tool frame
    ::srci::ToolCalculationMode Mode = ::srci::ToolCalculationMode::TWO_POINT_Z_METHOD;
    /// • True: Tool fixed • False: Tool on flange (default)
    ::srci::USINT ExternalTCP = 0;
    /// Positions in cartesian coordinates for the tool frame calculation.
    ::srci::RobotCartesianPosition Position;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadData
struct LoadData {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Position of the center of gravity relative to the flange. X value [mm]
    ::srci::REAL X = 0.0F;
    /// Position of the center of gravity relative to the flange. Y value [mm]
    ::srci::REAL Y = 0.0F;
    /// Position of the center of gravity relative to the flange. Z value [mm]
    ::srci::REAL Z = 0.0F;
    /// Orientation of the principal inertia axes relative to the flange. O Rx value [°]
    ::srci::REAL Rx = 0.0F;
    /// Ry value [°]
    ::srci::REAL Ry = 0.0F;
    /// Rz value [°]
    ::srci::REAL Rz = 0.0F;
    /// The mass of the tool and workpiece being gripped. [kg]
    ::srci::REAL Mass = 0.0F;
    /// The moment of inertia of the load around the resulting inertia X-Axis [kg·m²] (the spec writes
    /// kg/m²)
    ::srci::REAL Ix = 0.0F;
    /// The moment of inertia of the load around the resulting inertia y-axis [kg·m²] (the spec writes
    /// kg/m²)
    ::srci::REAL Iy = 0.0F;
    /// The moment of inertia of the load around the resulting inertia z-axis [kg·m²] (the spec writes
    /// kg/m²)
    ::srci::REAL Iz = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementAutomaticOutCmd
struct LoadMeasurementAutomaticOutCmd {
    /// FB is returning a unique ID for the cal led measurement.
    ::srci::UINT MeasuringID = 0;
    /// Measured load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
    /// Load data available
    ::srci::BOOL LoadDataAvailable = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementAutomaticParCmd
struct LoadMeasurementAutomaticParCmd {
    /// Define which method should be used to measure the load data
    ::srci::LoadMeasurementMode Mode = ::srci::LoadMeasurementMode::ONE_POSITION;
    /// Define which mass is expected as a result of the load measurement
    ::srci::REAL Mass = 0.0F;
    /// Define the area for the allowed motion of the Joint 3. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J3;
    /// Define the area for the allowed motion of the Joint 4. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J4;
    /// Define the area for the allowed motion of the Joint 5. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J5;
    /// Define the area for the allowed motion of the Joint 6. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J6;
    /// Define the first position for the load measurement. Only considered with "Mode" = 0, 1, 3
    /// (TWO_POSITIONS uses Position_1 and Position_2; the spec names 0, 1).
    ::srci::RobotJointPosition Position_1;
    /// Define the second position for the load measurement. Only considered with "Mode" = 3.
    ::srci::RobotJointPosition Position_2;
    /// Define the configuration angle for the load measurement. Only considered with "Mode" = 1.
    ::srci::REAL ConfigurationAngle = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementAutomaticRecvData
struct LoadMeasurementAutomaticRecvData : RspHeader {
    /// FB is returning a unique ID for the cal led measurement.
    ::srci::UINT MeasuringID = 0;
    /// Measured load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
    /// Load data available
    ::srci::BOOL LoadDataAvailable = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementAutomaticSendData
struct LoadMeasurementAutomaticSendData : CmdHeader {
    /// Define which mass is expected as a result of the load measurement
    ::srci::REAL Mass = 0.0F;
    /// Define which method should be used to measure the load data
    ::srci::LoadMeasurementMode Mode = ::srci::LoadMeasurementMode::ONE_POSITION;
    /// Reserved
    ::srci::BYTE Reserved = 0;
    /// Define the area for the allowed motion of the Joint 3. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J3;
    /// Define the area for the allowed motion of the Joint 4. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J4;
    /// Define the area for the allowed motion of the Joint 5. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J5;
    /// Define the area for the allowed motion of the Joint 6. The order of the two limit values does
    /// not matter. Only considered with "Mode" = 0, 2.
    ::srci::ARRAY<0, 1, ::srci::REAL> Area_J6;
    /// Define the configuration angle for the load measurement. Only considered with "Mode" = 1.
    ::srci::REAL ConfigurationAngle = 0.0F;
    /// Define the first position for the load measurement. Only considered with "Mode" = 0, 1.
    ::srci::RobotJointPosition Position_1;
    /// Define the second position for the load measurement. Only considered with "Mode" = 3.
    ::srci::RobotJointPosition Position_2;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementSequentialOutCmd
struct LoadMeasurementSequentialOutCmd {
    /// FB is returning a unique ID for the cal led measurement.
    ::srci::UINT MeasuringID = 0;
    /// Measured load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
    /// Load data available
    ::srci::BOOL LoadDataAvailable = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementSequentialParCmd
struct LoadMeasurementSequentialParCmd {
    /// Define which step of the load estimation should be executed:
    ::srci::LoadMeasurementSteps Mode = ::srci::LoadMeasurementSteps::RESET;
    /// Define which mass is expected as a result of the load measurement
    ::srci::REAL Mass = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementSequentialRecvData
struct LoadMeasurementSequentialRecvData : RspHeader {
    /// FB is returning a unique ID for the cal led measurement.
    ::srci::UINT MeasuringID = 0;
    /// Measured load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
    /// Load data available
    ::srci::BOOL LoadDataAvailable = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LoadMeasurementSequentialSendData
struct LoadMeasurementSequentialSendData : CmdHeader {
    /// Define which mass is expected as a result of the load measurement
    ::srci::REAL Mass = 0.0F;
    /// Define which step of the load estimation should be executed:
    ::srci::LoadMeasurementSteps Mode = ::srci::LoadMeasurementSteps::RESET;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TrackingStatus
struct TrackingStatus {
    /// TRUE, while a "ConveyorTracking" function is enabled
    ::srci::BOOL ConveyorTrackingEnabled = false;
    /// TRUE, while robot is waiting for condition defined by "SyncInMode" after "SyncToConveyor" has
    /// been executed
    ::srci::BOOL WaitingForSynchronization = false;
    /// TRUE, while robot is matching the TCP’s velocity to the conveyor’s velocity
    ::srci::BOOL Synchronizing = false;
    /// TRUE, while TCP is moving synchronously to conveyor
    ::srci::BOOL Synchronous = false;
    /// TRUE, while robot is terminating synchronous movement
    ::srci::BOOL Desynchronizing = false;
    /// TRUE, while assigned UCS is within "SyncOutZone"
    ::srci::BOOL SyncOutZoneEntered = false;
    /// TRUE, when assigned UCS leaves "SyncOutZone" Reset, when robot’s synchronous movement has been
    /// stopped
    ::srci::BOOL SyncOutZoneLeft = false;
    /// Not used
    ::srci::BOOL NotUsed = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateConveyorTrackingOutCmd
struct ActivateConveyorTrackingOutCmd {
    /// Current status of "ConveyorTracking" according to Table 6-454
    ::srci::TrackingStatus TrackingStatus;
    /// Relates to "ConnectionMode" 1 – "RC connected": Traveled distance of assigned conveyor since
    /// ConveyorTracking has been activated (offset)
    ::srci::REAL RCEncoderValue = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateConveyorTrackingParCmd
struct ActivateConveyorTrackingParCmd {
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Specifies encoder connection setup (at least one option must be supported)
    ::srci::ConnectionMode ConnectionMode = ::srci::ConnectionMode::RC_CONNECTED;
    /// Relates to "ConnectionMode" 1 – "PLC connected": Value of the encoder connected to the conveyor
    /// belt
    ::srci::REAL PLCEncoderValue = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateConveyorTrackingRecvData
struct ActivateConveyorTrackingRecvData : RspHeader {
    /// Maximum error of deviation of the TCP position from the fix point in world coordinate system If
    /// not supported: • -1
    ::srci::TrackingStatus TrackingStatus;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateConveyorTrackingSendData
struct ActivateConveyorTrackingSendData : CmdHeader {
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Specifies encoder connection setup (at least one option must be supported)
    ::srci::USINT ConnectionMode = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ConfigureConveyorOutCmd
struct ConfigureConveyorOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ConfigureConveyorParCmd
struct ConfigureConveyorParCmd {
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Define the origin coordinate system of the conveyor belt, with the X-Axis pointing in the
    /// direction of the movement of the conveyor belt.
    ::srci::FrameData ConveyorOrigin;
    /// Define the type of the conveyor
    ::srci::ConveyorType ConveyorType = ::srci::ConveyorType::LINEAR_CONVEYOR_TRACKING;
    /// Relates to "ConveyorType" "Circular Tracking": Define the radius of the circular conveyor
    ::srci::REAL Radius = 0.0F;
    /// Distance [mm] from the origin of the conveyor belt to the beginning of the "SyncInZone"
    ::srci::REAL StartDistance = 0.0F;
    /// Distance [mm] from the origin of the conveyor belt to the end of the "SyncOutZone"
    ::srci::REAL EndDistance = 0.0F;
    /// Define the length of the "SyncInZone"
    ::srci::REAL SyncInLength = 0.0F;
    /// Define the length of the "SyncOutZone"
    ::srci::REAL SyncOutLength = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ConfigureConveyorRecvData
struct ConfigureConveyorRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ConfigureConveyorSendData
struct ConfigureConveyorSendData : CmdHeader {
    /// Define the origin coordinate system of the conveyor belt, with the X-Axis pointing in the
    /// direction of the movement of the conveyor belt.
    ::srci::FrameData ConveyorOrigin;
    /// ConveyorOrigin available
    ::srci::BOOL ConveyorOriginAvailable = false;
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Define the type of the conveyor
    ::srci::ConveyorType ConveyorType = ::srci::ConveyorType::LINEAR_CONVEYOR_TRACKING;
    /// Relates to "ConveyorType" "Circular Tracking": Define the radius of the circular conveyor
    ::srci::REAL Radius = 0.0F;
    /// Distance [mm] from the origin of the conveyor belt to the beginning of the "SyncInZone"
    ::srci::REAL StartDistance = 0.0F;
    /// Distance [mm] from the origin of the conveyor belt to the end of the "SyncOutZone"
    ::srci::REAL EndDistance = 0.0F;
    /// Define the length of the "SyncInZone"
    ::srci::REAL SyncInLength = 0.0F;
    /// Define the length of the "SyncOutZone"
    ::srci::REAL SyncOutLength = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RedefineTrackingPosOutCmd
struct RedefineTrackingPosOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RedefineTrackingPosParCmd
struct RedefineTrackingPosParCmd {
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Relates to ListenerID = 0: Define initial work piece position relative to the conveyor belt
    /// origin: • Origin (X, Y, Z in mm) • Orientation (RX, RY, RZ in degree) For more information refer
    /// to chapter 5.5.14.
    ::srci::ARRAY<0, 5, ::srci::REAL> InitObjectPosition;
    /// Relates to ListenerID = 0: Travel distance of assigned UCS between work piece detection
    /// (InitObjectPosition) and execution of this command.
    ::srci::REAL TrackingOffset = 0.0F;
    /// Relates to ListenerID >0 Start index of real registers containing InitObjectPosition for
    /// trigger-based execution.
    ::srci::USINT StartIndexInitPosition = 0;
    /// Define the index number of the UCS that is assigned to the conveyor by the function
    /// "ConveyorTracking". For more information refer to chapter 5.5.14.
    ::srci::USINT FrameNo = 0;
    /// Relates to ListenerID >0 Index of real register containing TrackingOffset for trigger-based
    /// execution
    ::srci::USINT IndexTrackingOffset = 0;
    /// ID of associated trigger function: • 0: No Trigger (default): No trigger related behavior • >0:
    /// Trigger: o Start executing, when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RedefineTrackingPosRecvData
struct RedefineTrackingPosRecvData : RspHeader {
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserved = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RedefineTrackingPosSendData
struct RedefineTrackingPosSendData : CmdHeader {
    /// EmitterID
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default): No trigger related behavior • >0:
    /// Trigger: o Start executing, when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Relates to ListenerID >0 Start index of real registers containing InitObjectPosition for
    /// trigger-based execution.
    ::srci::USINT StartIndexInitPosition = 0;
    /// Relates to ListenerID = 0: Travel distance of assigned UCS between work piece detection
    /// (InitObjectPosition) and execution of this command.
    ::srci::REAL TrackingOffset = 0.0F;
    /// Define the index number of the UCS that is assigned to the conveyor by the function
    /// "ConveyorTracking". For more information refer to chapter 5.5.14.
    ::srci::USINT FrameNo = 0;
    /// Relates to ListenerID >0 Index of real register containing TrackingOffset for trigger-based
    /// execution
    ::srci::USINT IndexTrackingOffset = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SyncToConveyorOutCmd
struct SyncToConveyorOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// The TCP is in synchronization with the object on the conveyor belt.
    ::srci::BOOL InSync = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SyncToConveyorParCmd
struct SyncToConveyorParCmd {
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Defines when synchronization starts.
    ::srci::SyncInMode SyncInMode = ::srci::SyncInMode::IN_SYNC_IN_ZONE;
    /// Relates to "SyncInMode" "After distance" (1) and "After time" (2): Parameter for the
    /// synchronization • "After distance" (1) • Distance in mm • "After time" (2) / • Time in ms
    ::srci::REAL SyncInParameter = 0.0F;
    /// Define the maximum adjustment velocity for the robot to catch up to the conveyor belt. The
    /// velocity must be greater than the velocity of the conveyor belt. • 0 (default): no limit o No
    /// conveyor tracking specific limit o RC internal limit applies • >0: use limit o Conveyor tracking
    /// specific limit applies
    ::srci::REAL MaxVelocity = 0.0F;
    /// Define the maximum adjustment acceleration for the robot to catch up to the conveyor belt. • 0
    /// (default): no limit o No conveyor tracking specific limit o RC internal limit applies • >0: use
    /// limit o Conveyor tracking specific limit applies
    ::srci::REAL MaxAcceleration = 0.0F;
    /// ID of associated trigger function: • 0: No Trigger (default): o No trigger related behavior •
    /// >0: Trigger: o Start executing, when the trigger function with the identical EmitterID is
    /// triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SyncToConveyorRecvData
struct SyncToConveyorRecvData : RspHeader {
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserved = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// The TCP is in synchronization with the object on the conveyor belt.
    ::srci::BOOL InSync = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SyncToConveyorSendData
struct SyncToConveyorSendData : CmdHeader {
    /// EmitterID
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default): No trigger related behavior • >0:
    /// Trigger: o Start executing, when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Index of assigned conveyor
    ::srci::USINT ConveyorNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Defines when synchronization starts
    ::srci::SyncInMode SyncInMode = ::srci::SyncInMode::IN_SYNC_IN_ZONE;
    /// Relates to "SyncInMode" "After distance" (1) and "After time" (2): Parameter for the
    /// synchronization • "After distance" (1) - Distance in mm • "After time" (2) - Time in ms
    ::srci::REAL SyncInParameter = 0.0F;
    /// Define the maximum adjustment velocity for the robot to catch up to the conveyor belt. The
    /// velocity must be greater than the velocity of the conveyor belt. • 0 (default): no limit - No
    /// conveyor tracking specific limit - RC internal limit applies • >0: use limit - Conveyor tracking
    /// specific limit applies
    ::srci::REAL MaxVelocity = 0.0F;
    /// Define the maximum adjustment acceleration for the robot to catch up to the conveyor belt. • 0
    /// (default): no limit - No conveyor tracking specific limit - RC internal limit applies • >0: use
    /// limit - Conveyor tracking specific limit applies
    ::srci::REAL MaxAcceleration = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceStatus
struct ForceStatus {
    /// TRUE, while a "ForceControl" function is enabled
    ::srci::BOOL ForceControlEnabled = false;
    /// TRUE, while a "ForceLimit" function is enabled
    ::srci::BOOL ForceLimitEnabled = false;
    /// TRUE, while robot is adjusting its movement to apply specified force
    ::srci::BOOL ApplyingForce = false;
    /// TRUE, while maximum deviation according to input parameter "MaxDeviation" is reached
    ::srci::BOOL MaxDeviationReached = false;
    /// TRUE, while currently applied force/torque is identical to specified force/torque
    ::srci::BOOL SpecifiedForceTorqueReached = false;
    /// TRUE, while currently detected force is identical to specified force limit
    ::srci::BOOL SpecifiedForceLimitReached = false;
    /// Bit 06 Reserve
    ::srci::BOOL Bit06 = false;
    /// Bit 07 Reserve
    ::srci::BOOL Bit07 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceControlOutCmd
struct ForceControlOutCmd {
    /// Current status of ForceControl and ForceLimit (chapter 6.5.24) according to Table 6-734
    ::srci::ForceStatus ForceStatus;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceControlParCmd
struct ForceControlParCmd {
    /// Defines type of reference of Force and Torque (at least one option must be supported)
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Relates to ConnectionMode 1 and 2 (Sensor connected to PLC). Currently applied force and torque
    /// detected by sensor according to ReferenceType, ToolNo and FrameNo. • [0]: X-Axis • [1]: Y-Axis •
    /// [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY) • [5]:
    /// Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorValue;
    /// Relates to ReferenceType 0 (Tool) and 1 (Frame): Force and torque to be applied by robot arm
    /// according to ReferenceType, ToolNo and FrameNo: • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis •
    /// [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY) • [5]: Rotation around Z-
    /// Axis (RZ) Set TargetValue <>-99999.9999 (default) to define setpoint
    ::srci::ARRAY<0, 5, ::srci::REAL> TargetValue = [] { ::srci::ARRAY<0, 5, ::srci::REAL> v; v[0] = -99999.9999F; v[1] = -99999.9999F; v[2] = -99999.9999F; v[3] = -99999.9999F; v[4] = -99999.9999F; v[5] = -99999.9999F; return v; }();
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Specifies encoder connection setup according to Table 6-735 (at least one option must be
    /// supported)
    ::srci::SensorConnectionMode ConnectionMode = ::srci::SensorConnectionMode::RC_SENSOR_ALGORITHM;
    /// Position of sensor relative to flange (FixedSensor FALSE) or relative to WCS (FixedSensor TRUE)
    /// • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation
    /// around Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorFrame;
    /// Index of payload data containing mass, center of gravity, orientation and inertia relative to
    /// SensorFrame. Required to calibrate system for setting up gravity compensation and sensor offset.
    ::srci::USINT CalibrationData = 0;
    /// Tolerance of TargetValue within which currently applied force/torque will return ForceStatus
    /// "Specified force/torque reached" TRUE.
    ::srci::REAL TargetWindow = 0.0F;
    /// Define axes whose position may be adjusted by the robot to apply specified force according to
    /// Table 6-733.
    ::srci::BYTE CompliantAxes = 0;
    /// Maximum allowed TCP velocity for compliant axes in % of nominal velocity. • 0% (default): no
    /// limit - RC internal limit applies • >0% use limit - Specified limit applies • 100% use maximal
    /// reference velocity For more information on nominal dynamics see chapter 5.5.7 Robot dynamics
    ::srci::UINT MaxVelocity = 0;
    /// Maximum allowed cartesian deviation according to ReferenceType, ToolNo and FrameNo. Set 0
    /// (default) to not specify a limit in this axis direction. • [0]: Deviation in X-Direction in mm •
    /// [1]: Deviation in Y- direction in mm • [2]: Deviation in Z- direction in mm • [3]: Deviation in
    /// RX- direction in ° • [4]: Deviation in RY- direction in ° • [5]: Deviation in RZ- direction in °
    ::srci::ARRAY<0, 5, ::srci::REAL> MaxDeviation;
    /// Defines reaction in case ForceControl reports error during its execution Processing of active
    /// move command is continued without active ForceControl
    ::srci::ErrorReaction ErrorReaction = ::srci::ErrorReaction::ABORT_AND_MOVE;
    /// Relates to ErrorReaction 0 (Abort and move). Defines type of reference coordinate system of
    /// ErrorVector
    ::srci::ReferenceType ErrorReferenceType = ::srci::ReferenceType::TOOL;
    /// Relates to ErrorReaction 0 (Abort and move). Vector defining robot’s movement in case of
    /// incoming error according to ErrorReferenceType, ErrorToolNo and ErrorFrameNo. • [0]: X-Axis •
    /// [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY)
    /// • [5]: Rotation around Z-Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> ErrorVector;
    /// Relates to ErrorReaction 0 (Abort and move). Index of tool. • 0 (default): Flange • 1..254: Tool
    /// frames
    ::srci::USINT ErrorToolNo = 0;
    /// Relates to ErrorReferenceType 1 (Frame) • 0: WCS (default) • 1..254: User frames
    ::srci::USINT ErrorFrameNo = 0;
    /// Defines sensor positioning: • FALSE (default): Sensor mounted on flange • TRUE: Sensor fixed
    ::srci::BOOL FixedSensor = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceControlRecvData
struct ForceControlRecvData : RspHeader {
    /// Current status of ForceControl and ForceLimit (chapter 6.5.24) according to Table 6-734
    ::srci::BYTE ForceStatus = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceControlSendData
struct ForceControlSendData : CmdHeader {
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Specifies encoder connection setup according to Table 6-735 (at least one option must be
    /// supported)
    ::srci::SensorConnectionMode ConnectionMode = ::srci::SensorConnectionMode::RC_SENSOR_ALGORITHM;
    /// Defines sensor positioning: • FALSE (default): Sensor mounted on flange • TRUE: Sensor fixed
    ::srci::BYTE FixedSensor = 0;
    /// Position of sensor relative to flange (FixedSensor FALSE) or relative to WCS (FixedSensor TRUE)
    /// • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation
    /// around Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorFrame;
    /// Index of payload data containing mass, center of gravity, orientation and inertia relative to
    /// SensorFrame. Required to calibrate system for setting up gravity compensation and sensor offset.
    ::srci::USINT CalibrationData = 0;
    /// Defines type of reference of Force and Torque (at least one option must be supported)
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Relates to ConnectionMode 1 and 2 (Sensor connected to PLC). Currently applied force and torque
    /// detected by sensor according to ReferenceType, ToolNo and FrameNo. • [0]: X-Axis • [1]: Y-Axis •
    /// [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY) • [5]:
    /// Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorValue;
    /// Relates to ReferenceType 0 (Tool) and 1 (Frame): Force and torque to be applied by robot arm
    /// according to ReferenceType, ToolNo and FrameNo: • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis •
    /// [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY) • [5]: Rotation around Z-
    /// Axis (RZ) Set TargetValue <>-99999.9999 (default) to define setpoint
    ::srci::ARRAY<0, 5, ::srci::REAL> TargetValue;
    /// Maximum allowed TCP velocity for compliant axes in % of nominal velocity. • 0% (default): no
    /// limit - RC internal limit applies • >0% use limit - Specified limit applies • 100% use maximal
    /// reference velocity For more information on nominal dynamics see chapter 5.5.7 Robot dynamics
    ::srci::UINT MaxVelocity = 0;
    /// Maximum allowed cartesian deviation according to ReferenceType, ToolNo and FrameNo. Set 0
    /// (default) to not specify a limit in this axis direction. • [0]: Deviation in X-Direction in mm •
    /// [1]: Deviation in Y- direction in mm • [2]: Deviation in Z- direction in mm • [3]: Deviation in
    /// RX- direction in ° • [4]: Deviation in RY- direction in ° • [5]: Deviation in RZ- direction in °
    ::srci::ARRAY<0, 5, ::srci::REAL> MaxDeviation;
    /// Defines reaction in case ForceControl reports error during its execution Processing of active
    /// move command is continued without active ForceControl
    ::srci::ErrorReaction ErrorReaction = ::srci::ErrorReaction::ABORT_AND_MOVE;
    /// Relates to ErrorReaction 0 (Abort and move). Defines type of reference coordinate system of
    /// ErrorVector
    ::srci::ReferenceType ErrorReferenceType = ::srci::ReferenceType::TOOL;
    /// Relates to ErrorReaction 0 (Abort and move). Vector defining robot’s movement in case of
    /// incoming error according to ErrorReferenceType, ErrorToolNo and ErrorFrameNo. • [0]: X-Axis •
    /// [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY)
    /// • [5]: Rotation around Z-Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> ErrorVector;
    /// Relates to ErrorReaction 0 (Abort and move). Index of tool. • 0 (default): Flange • 1..254: Tool
    /// frames
    ::srci::USINT ErrorToolNo = 0;
    /// Relates to ErrorReferenceType 1 (Frame) • 0: WCS (default) • 1..254: User frames
    ::srci::USINT ErrorFrameNo = 0;
    /// Define axes whose position may be adjusted by the robot to apply specified force according to
    /// Table 6-733.
    ::srci::BYTE CompliantAxes = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceLimitOutCmd
struct ForceLimitOutCmd {
    /// Current status of ForceControl and ForceLimit (chapter 6.5.25) according to Table 6-744
    ::srci::ForceStatus ForceStatus;
    /// Relates to EmitterID <> 0: Unique system-generated ID of the trigger function when the function
    /// is called by user. For more information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceLimitParCmd
struct ForceLimitParCmd {
    /// Defines type of reference of Force and Torque (at least one option must be supported)
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Relates to ConnectionMode 1 and 2 (Sensor connected to PLC). Currently applied force and torque
    /// detected by sensor according to ReferenceType, ToolNo and FrameNo. • [0]: X-Axis • [1]: Y-Axis •
    /// [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY) • [5]:
    /// Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorValue;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Maximal allowed force and torque detected by the sensor according to ReferenceType and
    /// ToolNo/FrameNo before robot reacts according to ReactionMode. Set value <>0 (default) to monitor
    /// coordinate axes • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) •
    /// [4]: Rotation around Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> ForceLimit;
    /// Specifies the sensor connection (0: RC connected, 1: PLC connected) according to Table 6-743
    /// (was 'encoder', Table 6-743) (at least one option must be supported)
    ::srci::ConnectionMode ConnectionMode = ::srci::ConnectionMode::RC_CONNECTED;
    /// Position of sensor relative to flange (FixedSensor FALSE) or relative to WCS (FixedSensor TRUE)
    /// • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation
    /// around Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorFrame;
    /// Index of payload data containing mass, center of gravity, orientation and inertia relative to
    /// SensorFrame. Required to calibrate system for setting up gravity compensation and sensor offset.
    ::srci::USINT CalibrationData = 0;
    /// Defines sensor positioning: • FALSE (default): Sensor mounted on flange • TRUE: Sensor fixed
    ::srci::BOOL FixedSensor = false;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: Undefined (default) - If no EmitterID is
    /// defined, the function returns an error message For more information see chapter 5.5.12.4
    ::srci::SINT EmitterID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceLimitRecvData
struct ForceLimitRecvData : RspHeader {
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserved = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Current status of ForceControl and ForceLimit (chapter 6.5.25) according to Table 6-744
    ::srci::BYTE ForceStatus = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ForceLimitSendData
struct ForceLimitSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: Undefined (default) - If no EmitterID is
    /// defined, the function returns an error message For more information see chapter 5.5.12.4
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger. Always 0.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Specifies encoder connection setup according to Table 6-743 (at least one option must be
    /// supported)
    ::srci::USINT ConnectionMode = 0;
    /// Defines sensor positioning: • FALSE (default): Sensor mounted on flange • TRUE: Sensor fixed
    ::srci::BYTE FixedSensor = 0;
    /// Position of sensor relative to flange (FixedSensor FALSE) or relative to WCS (FixedSensor TRUE)
    /// • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation
    /// around Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorFrame;
    /// Index of payload data containing mass, center of gravity, orientation and inertia relative to
    /// SensorFrame. Required to calibrate system for setting up gravity compensation and sensor offset.
    ::srci::USINT CalibrationData = 0;
    /// Defines type of reference of Force and Torque (at least one option must be supported)
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Relates to ConnectionMode 1 and 2 (Sensor connected to PLC). Currently applied force and torque
    /// detected by sensor according to ReferenceType, ToolNo and FrameNo. • [0]: X-Axis • [1]: Y-Axis •
    /// [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around Y-Axis (RY) • [5]:
    /// Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> SensorValue;
    /// Maximal allowed force and torque detected by the sensor according to ReferenceType and
    /// ToolNo/FrameNo before robot reacts according to ReactionMode. Set value <>0 (default) to monitor
    /// coordinate axes • [0]: X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) •
    /// [4]: Rotation around Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> ForceLimit;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualForceOutCmd
struct ReadActualForceOutCmd {
    /// Currently detected force and torque according to ReferenceType, ToolNo and FrameNo. • [0]:
    /// X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around
    /// Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> ActualForce;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualForceParCmd
struct ReadActualForceParCmd {
    /// Defines type of reference of Force and Torque (at least one option must be supported )
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Index of payload data containing mass, center of gravity, orientation and inertia relative to
    /// SensorFrame. Required to calibrate system for setting up gravity compensation and sensor offset.
    ::srci::USINT CalibrationData = 0;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualForceRecvData
struct ReadActualForceRecvData : RspHeader {
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserved = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Currently detected force and torque according to ReferenceType, ToolNo and FrameNo. • [0]:
    /// X-Axis • [1]: Y-Axis • [2]: Z- Axis • [3]: Rotation around X-Axis (RX) • [4]: Rotation around
    /// Y-Axis (RY) • [5]: Rotation around Z- Axis (RZ)
    ::srci::ARRAY<0, 5, ::srci::REAL> ActualForce;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualForceSendData
struct ReadActualForceSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: Undefined (default) - If no EmitterID is
    /// defined, the function returns an error message For more information see chapter 5.5.12.4
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ListenerID
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Define the index number of the UCS that will be assigned to the conveyor. For more information
    /// refer to chapter 5.5.14
    ::srci::USINT FrameNo = 0;
    /// Index of payload data containing mass, center of gravity, orientation and inertia relative to
    /// SensorFrame. Required to calibrate system for setting up gravity compensation and sensor offset.
    ::srci::USINT CalibrationData = 0;
    /// Defines type of reference of Force and Torque (at least one option must be supported )
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateServerLogOutCmd
struct CreateServerLogOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// ID of the newly created server log (input ServerLogID of ReadServerLog)
    ::srci::INT ServerLogID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateServerLogParCmd
struct CreateServerLogParCmd {
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateServerLogRecvData
struct CreateServerLogRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer to chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// ID of the newly created server log
    ::srci::INT ServerLogID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateServerLogSendData
struct CreateServerLogSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active (always 0)
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// EnableRobotOutCmd
struct EnableRobotOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// EnableRobotParCmd
struct EnableRobotParCmd {
    /// The robot will move while HoldToRun is set TRUE
    ::srci::BOOL HoldToRun = false;
    /// While activated the RI state switches to interrupted when a buffered command returns Done TRUE
    /// At least one of the optional modes must be supported
    ::srci::StepMode StepMode = ::srci::StepMode::DEACTIVATE;
    /// Relates to StepMode 1 (Blending) and 2 (Exact stop) Start the next buffered command with the
    /// rising edge in T1 External or T2 External
    ::srci::BOOL ManualStep = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// EnableRobotRecvData
struct EnableRobotRecvData : RspHeader {
    /// TRUE when robot is set to RA power state "Enabled".
    ::srci::BOOL Enabled = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// EnableRobotSendData
struct EnableRobotSendData : CmdHeader {
    /// Set TRUE to change RA power state to "Enabled"
    ::srci::BOOL Enable = false;
    /// The robot will move while HoldToRun is set TRUE
    ::srci::BOOL HoldToRun = false;
    /// While activated the RI state switches to interrupted when a buffered command returns Done TRUE
    /// At least one of the optional modes must be supported
    ::srci::StepMode StepMode = ::srci::StepMode::DEACTIVATE;
    /// Relates to StepMode 1 (Blending) and 2 (Exact stop) Start the next buffered command with the
    /// rising edge in T1 External or T2 External
    ::srci::BOOL ManualStep = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupResetOutCmd
struct GroupResetOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupResetParCmd
struct GroupResetParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupResetRecvData
struct GroupResetRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// GroupResetSendData
struct GroupResetSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadServerLogOutCmd
struct ReadServerLogOutCmd {
    /// Total number of log lines in the requested log
    ::srci::UDINT AvailableLogLines = 0;
    /// Number of log lines in the requested log after the ContextFilter
    ::srci::UDINT AvailableFilteredLogLines = 0;
    /// Number of log lines received and stored in LogFile (spec table 6-120: USINT)
    ::srci::UDINT ReceivedLogLines = 0;
    /// Received log lines compared to AvailableFilteredLogLines [%]
    ::srci::REAL Progress = 0.0F;
    /// The last log line of the requested log was transmitted
    ::srci::BOOL EndOfLogReached = false;
    /// Number of the log line received last
    ::srci::UDINT LogLine = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadServerLogParCmd
struct ReadServerLogParCmd {
    /// ID of the requested server log • -1 (default): latest server log • 0: oldest server log (SRCI
    /// SDK 1.1; spec table 6-119: 1) • >0: server log with this ID (OutCmd.ServerLogID of
    /// CreateServerLog)
    ::srci::INT ServerLogID = -1;
    /// First log line of the requested log that is transferred to the PLC (1: log header)
    ::srci::UDINT StartLine = 1;
    /// Only log lines of these contexts (spec table 6-118); all 0: no filter
    ::srci::ARRAY<0, 9, ::srci::USINT> ContextFilter;
    /// Target of the log: 0 = output LogFile (default), 1 = export to a file (not supported)
    ::srci::USINT ExportMode = 0;
    /// File name of the export (ExportMode 1)
    ::srci::STRING<20> ExportName;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadServerLogRecvData
struct ReadServerLogRecvData : RspHeader {
    /// Total number of log lines in the requested log
    ::srci::UDINT AvailableLogLines = 0;
    /// Number of log lines after the ContextFilter
    ::srci::UDINT AvailableFilteredLogLines = 0;
    /// Number of characters in LogContent
    ::srci::USINT LogContentLength = 0;
    /// Byte 13 Bit 0: LogContent starts a log line
    ::srci::BOOL IsStartOfLine = false;
    /// Byte 13 Bit 1: LogContent ends a log line
    ::srci::BOOL IsEndOfLine = false;
    /// Byte 13 Bit 2: the last log line was transmitted
    ::srci::BOOL EndOfLogReached = false;
    /// Number of the transmitted log line
    ::srci::UDINT LogLine = 0;
    /// Request counter of the command this response belongs to
    ::srci::UDINT Offset = 0;
    /// Part of the log line (CSV)
    ::srci::STRING<179> LogContent;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadServerLogSendData
struct ReadServerLogSendData : CmdHeader {
    /// Byte 4 Bit 0: TRUE while log lines are transferred
    ::srci::BOOL Enable = false;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// ID of the requested server log (16#FFFF: latest, 0: oldest)
    ::srci::UINT ServerLogID = 0;
    /// First log line of the requested log
    ::srci::UDINT StartLine = 0;
    /// Request counter (SRCI SDK 1.1): every new value requests the next part of the log
    ::srci::UDINT Offset = 0;
    /// Only log lines of these contexts (spec table 6-118)
    ::srci::ARRAY<0, 9, ::srci::USINT> ContextFilter;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RestartControllerOutCmd
struct RestartControllerOutCmd {
    /// TRUE when execution of command has been confirmed by RC and restart is about to be initiated.
    ::srci::BOOL RestartAccepted = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RestartControllerParCmd
struct RestartControllerParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RestartControllerRecvData
struct RestartControllerRecvData : RspHeader {
    /// TRUE when execution of command has been confirmed by RC and restart is about to be initiated.
    ::srci::BOOL RestartAccepted = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RestartControllerSendData
struct RestartControllerSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotTaskParCfgCom
struct RobotTaskParCfgCom {
    /// Maximum allowed time between incrementation of LifeSign before communication error. • <10 ms:
    /// Invalid • 50 ms: default See also chapter 5.6.6.2.
    ::srci::TIME LifeSignTimeOut = 50;
    /// Number of Bytes of the frame to be used for the telegram of the given Axisgroup. Direction
    /// client to server
    ::srci::UINT TelegramLengthPlcToRob = 256;
    /// Number of Bytes of the frame to be used for the telegram of the given Axisgroup. Direction
    /// server to client
    ::srci::UINT TelegramLengthRobToPlc = 256;
    /// Use two sequences in telegram ?
    ::srci::BOOL TwoSequences = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SynchronizationModes
struct SynchronizationModes {
    /// synchronization direction for tool
    ::srci::ARRAY<0, 1, ::srci::SyncMode> Tool;
    /// synchronization direction for frame
    ::srci::ARRAY<0, 1, ::srci::SyncMode> Frame;
    /// synchronization direction for load
    ::srci::ARRAY<0, 1, ::srci::SyncMode> Load;
    /// synchronization direction for work areas
    ::srci::ARRAY<0, 1, ::srci::SyncMode> WorkAreas;
    /// synchronization direction for SW limits
    ::srci::ARRAY<0, 1, ::srci::SyncMode> SWLimits;
    /// synchronization direction for defaul dynamics
    ::srci::ARRAY<0, 1, ::srci::SyncMode> DefaultDynamics;
    /// synchronization direction for reference dynamics
    ::srci::ARRAY<0, 1, ::srci::SyncMode> ReferenceDynamics;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SyncUserInteraction
struct SyncUserInteraction {
    /// synchronization of tool needs user interaction
    ::srci::BOOL Tool = false;
    /// synchronization of frame needs user interaction
    ::srci::BOOL Frame = false;
    /// synchronization of load needs user interaction
    ::srci::BOOL Load = false;
    /// synchronization of work areas needs user interaction
    ::srci::BOOL WorkAreas = false;
    /// synchronization of SW limits needs user interaction
    ::srci::BOOL SWLimits = false;
    /// synchronization of defaul dynamics needs user interaction
    ::srci::BOOL DefaultDynamics = false;
    /// synchronization of reference dynamics needs user interaction
    ::srci::BOOL ReferenceDynamics = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterPlcParameter
struct AxesGroupParameterPlcParameter {
    /// Manufactured ID
    ::srci::UINT ManufacturedID = 0;
    /// Order ID
    ::srci::STRING<20> OrderID;
    /// Serial Number
    ::srci::STRING<16> SerialNumber;
    /// Firmware Version
    ::srci::STRING<8> FirmwareVersion;
    /// Client Interface Version
    ::srci::STRING<8> InterfaceVersion;
    /// Synchronization Modes
    ::srci::SynchronizationModes SynchronizationModes;
    /// Synchronization needs user interaction
    ::srci::SyncUserInteraction SyncUserInteraction;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotTaskParCfgPlcParameter
struct RobotTaskParCfgPlcParameter : AxesGroupParameterPlcParameter {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterPlcOptionalCyclic
struct AxesGroupParameterPlcOptionalCyclic {
    /// Bit 00: Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via
    /// the function “CallSubprogram”
    ::srci::BOOL UseCallSubprogram = false;
    /// Bit 01: Send a short cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ),
    /// configuration bytes (Config, TurnNumber), position of first external axis (E1) and corresponding
    /// coordinate systems (ToolNo, FrameNo)
    ::srci::BOOL UseCartesianPosition = false;
    /// Bit 02: Send a short axes position with joint values (J1, J2, J3, J4, J5, J6) and position of
    /// first external axis (E1)
    ::srci::BOOL UseJointPosition = false;
    /// Bit 03: Send the force with the divided forces in the individual directions (X, Y, Z, RX, RY,
    /// RZ)
    ::srci::BOOL UseForce = false;
    /// Bit 04:
    ::srci::BOOL Bit04 = false;
    /// Bit 05:
    ::srci::BOOL Bit05 = false;
    /// Bit 06:
    ::srci::BOOL Bit06 = false;
    /// Bit 07:
    ::srci::BOOL Bit07 = false;
    /// Bit 08: Set to 1 to define two Sequences in one Telegram. If activated, 2 sequences also has to
    /// be activated in the ServerClient direction
    ::srci::BOOL UseTwoSequences = false;
    /// Bit 09: Send the external axis values for an extended cartesian position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseCartesianPositionExt = false;
    /// Bit 10: Send the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseJointPositionExt = false;
    /// Bit 11:
    ::srci::BOOL Bit11 = false;
    /// Bit 12:
    ::srci::BOOL Bit12 = false;
    /// Bit 13:
    ::srci::BOOL Bit13 = false;
    /// Bit 14:
    ::srci::BOOL Bit14 = false;
    /// Bit 15:
    ::srci::BOOL Bit15 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotTaskParCfgPlc
struct RobotTaskParCfgPlc {
    /// PLC cycle time
    ::srci::TIME CycleTime = 10;
    /// parameter
    ::srci::RobotTaskParCfgPlcParameter Parameter;
    /// Configuration of optional cyclic data send to the Robot
    ::srci::AxesGroupParameterPlcOptionalCyclic OptionalCyclic;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotTaskParCfgRobParameter
struct RobotTaskParCfgRobParameter {
    /// Defines blending behavior for single move commands. One of the optional modes must be supported.
    /// • 0 (default): Move to end position Robot moves exactly the target position independently of the
    /// selected "BlendingMode" • 1: Wait at blending parameter Robot stops its movement when the
    /// specified blending parameter is reached
    ::srci::BOOL WaitAtBlendingZone = false;
    /// Allow a sequence switch from primary to secondary while a subprogram called via CallSubprogram
    /// (6.5.18) in the sequence is in progress
    ::srci::BOOL AllowSecSeqWhileSubprogram = false;
    /// Allows blending when CallSubprogram is called in sequence and removed afterwards. For more
    /// information see chapter 6.5.18. • 0 (default): Dynamic blending is prevented • 1: Dynamic
    /// blending is allowed
    ::srci::BOOL AllowDynamicBlending = false;
    /// Defines waiting time of RC between receiving a first move command when motion queue is empty and
    /// starting the first movement. See also chapter 5.6.8.
    ::srci::UINT DelayTime = 0;
    /// Define number of points required to calculate the blending. See also chapter 5.6.8.
    ::srci::UINT WaitForNrOfCmd = 0;
    /// Defines a delay time between detecting an inconsistency of configuration data between server and
    /// client and executing the defined SyncReaction. Always positive. Default: 0 ms
    ::srci::UINT SyncDelay = 0;
    /// Specifies system reaction in case inconsistency of synchronization data is detected according to
    /// Table 6-81. For more information refer to chapter 5.6.7.2
    ::srci::SyncReaction SyncReaction = ::srci::SyncReaction::NO_REACTION;
    /// Defines up to which level of severity messages will be transmitted to the PLC’s message buffer
    ::srci::MessageLevel MessageLevel = ::srci::MessageLevel::WARNING;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterRobOptionalCyclic
struct AxesGroupParameterRobOptionalCyclic {
    /// Bit 00: Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via
    /// the function “CallSubprogram”
    ::srci::BOOL UseCallSubprogram = false;
    /// Bit 01: Send a short cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ),
    /// configuration bytes (Config, TurnNumber), position of first external axis (E1) and corresponding
    /// coordinate systems (ToolNo, FrameNo)
    ::srci::BOOL UseCartesianPosition = false;
    /// Bit 02: Send a short axes position with joint values (J1, J2, J3, J4, J5, J6) and position of
    /// first external axis (E1)
    ::srci::BOOL UseJointPosition = false;
    /// Bit 03: Send the force with the divided forces in the individual directions (X, Y, Z, RX, RY,
    /// RZ)
    ::srci::BOOL UseForce = false;
    /// Bit 04: Transmit actual axes current of individual axes (J1, J2, J3, J4, J5, J6)
    ::srci::BOOL UseCurrent = false;
    /// Bit 05:
    ::srci::BOOL Bit05 = false;
    /// Bit 06:
    ::srci::BOOL Bit06 = false;
    /// Bit 07:
    ::srci::BOOL Bit07 = false;
    /// Bit 08: Set to 1 to define two Sequences in one Telegram. If activated, 2 sequences also has to
    /// be activated in the ServerClient direction
    ::srci::BOOL UseTwoSequences = false;
    /// Bit 09: Send the external axis values for an extended cartesian position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseCartesianPositionExt = false;
    /// Bit 10: Send the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseJointPositionExt = false;
    /// Bit 11: Transmit the current force for the external axis (E1, E2, E3, E4, E5, E6)
    ::srci::BOOL UseForceExt = false;
    /// Bit 12: Transmit the actual current for the external axis (E1, E2, E3, E4, E5, E6)
    ::srci::BOOL UseCurrentExt = false;
    /// Bit 13:
    ::srci::BOOL Bit13 = false;
    /// Bit 14:
    ::srci::BOOL Bit14 = false;
    /// Bit 15:
    ::srci::BOOL Bit15 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotTaskParCfgRob
struct RobotTaskParCfgRob {
    /// Robot parameter
    ::srci::RobotTaskParCfgRobParameter Parameter;
    /// Configuration of optional cyclic data received from the Robot
    ::srci::AxesGroupParameterRobOptionalCyclic OptionalCyclic;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotTaskParCfg
struct RobotTaskParCfg {
    /// Common parameter
    ::srci::RobotTaskParCfgCom Com;
    /// PLC parameter
    ::srci::RobotTaskParCfgPlc Plc;
    /// Robot parameter
    ::srci::RobotTaskParCfgRob Rob;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetOperationModeOutCmd
struct SetOperationModeOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetOperationModeParCmd
struct SetOperationModeParCmd {
    /// Operation mode according to Table 6-211.
    ::srci::OperationMode OperationMode = ::srci::OperationMode::T1_LOCAL;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetOperationModeRecvData
struct SetOperationModeRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetOperationModeSendData
struct SetOperationModeSendData : CmdHeader {
    /// Operation mode according to Table 6-211.
    ::srci::USINT OperationMode = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetSequenceOutCmd
struct SetSequenceOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetSequenceParCmd
struct SetSequenceParCmd {
    /// Defines sequence to be activated when function is executed
    ::srci::SequenceFlag TargetSequence = ::srci::SequenceFlag::NO_SEQUENCE;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetSequenceRecvData
struct SetSequenceRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetSequenceSendData
struct SetSequenceSendData : CmdHeader {
    /// Defines sequence to be activated when function is executed
    ::srci::USINT TargetSequence = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SwitchLanguageOutCmd
struct SwitchLanguageOutCmd {
    /// Two letter code of actual language used at the original operating panel of the robot.
    ::srci::STRING<2> ActualLanguageCode;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SwitchLanguageParCmd
struct SwitchLanguageParCmd {
    /// Two letter code of language to be set at the original operating panel of the robot (default: EN)
    ::srci::STRING<2> LanguageCode;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SwitchLanguageRecvData
struct SwitchLanguageRecvData : RspHeader {
    /// Two letter code of actual language used at the original operating panel of the robot.
    ::srci::STRING<2> ActualLanguageCode;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SwitchLanguageSendData
struct SwitchLanguageSendData : CmdHeader {
    /// Two letter code of language to be set at the original operating panel of the robot (default: EN)
    ::srci::STRING<2> LanguageCode;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UserLoginOutCmd
struct UserLoginOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UserLoginParCmd
struct UserLoginParCmd {
    /// Defines the logon type (at least one option must be supported)
    ::srci::LogonMode Mode = ::srci::LogonMode::PASSWORD_ONLY;
    /// Defines the user password.
    ::srci::STRING<50> Password;
    /// Defines the name of the operator
    ::srci::STRING<50> Username;
    /// Defines the level ID of the operator (default: 0)
    ::srci::SINT LevelID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UserLoginRecvData
struct UserLoginRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UserLoginSendData
struct UserLoginSendData : CmdHeader {
    /// Defines the logon type (at least one option must be supported)
    ::srci::LogonMode Mode = ::srci::LogonMode::PASSWORD_ONLY;
    /// Defines the level ID of the operator (default: 0)
    ::srci::SINT LevelID = 0;
    /// Defines the user password.
    ::srci::STRING<50> Password;
    /// Defines the name of the operator
    ::srci::STRING<50> Username;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualPositionOutCmd
struct ReadActualPositionOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Index of tool of returned position • -1: Currently used tool on RC • 0: Flange (default) •
    /// 1..254: Tool frames
    ::srci::INT ToolNoReturn = 0;
    /// Index of frame of returned position • -1: Currently used frame on RC • 0: WCS (default) •
    /// 1..254: User frames
    ::srci::INT FrameNoReturn = 0;
    /// Absolute coordinates in the active coordinate system
    ::srci::RobotCartesianPosition ActualCartesianPosition;
    /// Absolute position of the robot in Joint position.
    ::srci::RobotJointPosition ActualJointPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualPositionParCmd
struct ReadActualPositionParCmd {
    /// Index of tool of returned position • -1: Currently used tool on RC • 0: Flange (default) •
    /// 1..254: Tool frames
    ::srci::INT ToolNo = 0;
    /// Index of frame of returned position • -1: Currently used frame on RC • 0: WCS (default) •
    /// 1..254: User frames
    ::srci::INT FrameNo = 0;
    /// ID of associated trigger function • 0: No Trigger (default) -> No trigger related behavior • >0:
    /// Trigger -> Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualPositionRecvData
struct ReadActualPositionRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Index of tool of returned position • -1: Currently used tool on RC • 0: Flange (default) •
    /// 1..254: Tool frames
    ::srci::INT ToolNoReturn = 0;
    /// Index of frame of returned position • -1: Currently used frame on RC • 0: WCS (default) •
    /// 1..254: User frames
    ::srci::INT FrameNoReturn = 0;
    /// Absolute coordinates in the active coordinate system
    ::srci::RobotCartesianPosition ActualCartesianPosition;
    /// Absolute position of the robot in Joint position.
    ::srci::RobotJointPosition ActualJointPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualPositionSendData
struct ReadActualPositionSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Index of tool of returned position • -1: Currently used tool on RC • 0: Flange (default) •
    /// 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame of returned position • -1: Currently used frame on RC • 0: WCS (default) •
    /// 1..254: User frames
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CoordinateSystem
struct CoordinateSystem {
    /// Tool index • 0: Flange • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Frame index • 0: WCS • 1..254: User frames
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotCartesianPositionExt
struct RobotCartesianPositionExt {
    /// Position of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotJointPositionShort
struct RobotJointPositionShort {
    /// Position of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Position of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Position of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Position of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Position of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Position of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
    /// Position of first external axis
    ::srci::REAL E1 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotJointPositionExt
struct RobotJointPositionExt {
    /// Position of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualPositionCyclicOutCmd
struct ReadActualPositionCyclicOutCmd {
    /// TRUE, while the output CartesianPosition returns valid values
    ::srci::BOOL ReadingCartesianPosition = false;
    /// TRUE, while the output ExtCartesianPosition returns valid values
    ::srci::BOOL ReadingCartesianPositionExt = false;
    /// TRUE, while the output JointPosition returns valid values
    ::srci::BOOL ReadingJointPosition = false;
    /// TRUE, while the output ExtJointPosition returns valid values
    ::srci::BOOL ReadingJointPositionExt = false;
    /// Tool and frame index of currently used tool and frame according to Table 6-40
    ::srci::CoordinateSystem CurrentCoordinateSystem;
    /// Cyclically returned, absolute coordinates of current position in selected coordinate systems
    /// (see input parameters ToolNo and FrameNo)
    ::srci::RobotCartesianPosition CartesianPosition;
    /// Cyclically returned, absolute coordinates of current position in selected coordinate systems
    /// (see input parameters ToolNo and FrameNo)
    ::srci::RobotCartesianPositionShort CartesianPositionShort;
    /// Cyclically returned, absolute cartesian position of the external axes of the robot
    ::srci::RobotCartesianPositionExt CartesianPositionExt;
    /// Tool and frame index of returned position according to Table 6-40
    ::srci::CoordinateSystem CoordinateSystem;
    /// Cyclically returned, absolute joint position of the robot in Joint position
    ::srci::RobotJointPosition JointPosition;
    /// Cyclically returned, absolute short joint position of the robot in Joint position
    ::srci::RobotJointPositionShort JointPositionShort;
    /// Cyclically returned, absolute extended joint position of the external axes of the robot
    ::srci::RobotJointPositionExt JointPositionExt;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualPositionCyclicParCmd
struct ReadActualPositionCyclicParCmd {
    /// Set TRUE (default) to activate cyclic transmission of cartesian position without external axes
    ::srci::BOOL ReadCartesianPosition = true;
    /// Set TRUE to activate cyclic transmission of external axes values of cartesian position -
    /// Default: False
    ::srci::BOOL ReadCartesianPositionExt = false;
    /// Index of tool of returned position • -1: Currently used tool on RC • 0: Flange (default) •
    /// 1..254: Tool frames
    ::srci::INT ToolNo = 0;
    /// Index of frame of returned position • -1: Currently used frame on RC • 0: WCS (default) •
    /// 1..254: User frames
    ::srci::INT FrameNo = 0;
    /// Set TRUE (default) to activate cyclic transmission of joint position without external axes
    ::srci::BOOL ReadJointPosition = true;
    /// Set TRUE to activate cyclic transmission of external axes values of joint position - Default:
    /// False
    ::srci::BOOL ReadJointPositionExt = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualTCPVelocityOutCmd
struct ReadActualTCPVelocityOutCmd {
    /// Absolute actual velocity of the robot’s TCP. [mm/s]
    ::srci::REAL ActualTCPVelocity = 0.0F;
    /// Index of tool of returned velocity • 0: Flange • 1..254: Tool frames
    ::srci::USINT ToolNoReturn = 0;
    /// Index of frame of returned position • 0: WCS • 1..254: User frames
    ::srci::USINT FrameNoReturn = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualTCPVelocityParCmd
struct ReadActualTCPVelocityParCmd {
    /// Index of tool of returned velocity • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// ID of associated trigger function • 0: No Trigger (default) -> No trigger related behavior • >0:
    /// Trigger -> Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualTCPVelocityRecvData
struct ReadActualTCPVelocityRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Absolute actual velocity of the robot’s TCP. [mm/s]
    ::srci::REAL ActualTCPVelocity = 0.0F;
    /// Index of tool of returned velocity • 0: Flange • 1..254: Tool frames
    ::srci::USINT ToolNoReturn = 0;
    /// Index of frame of returned position • 0: WCS • 1..254: User frames
    ::srci::USINT FrameNoReturn = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadActualTCPVelocitySendData
struct ReadActualTCPVelocitySendData : CmdHeader {
    /// Index of tool of returned velocity • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogInputOutCmd
struct ReadAnalogInputOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Returned values of digital inputs Returned values of digital inputs Unit of returned Value
    ::srci::UnitType Unit = ::srci::UnitType::VOLT;
    /// Returned value of analog input
    ::srci::REAL Value = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogInputParCmd
struct ReadAnalogInputParCmd {
    /// Number of the analog input 1..32
    ::srci::USINT Index = 0;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogInputRecvData
struct ReadAnalogInputRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Returned values of digital inputs Returned values of digital inputs Unit of returned Value
    ::srci::USINT Unit = 0;
    /// Returned value of analog input
    ::srci::REAL Value = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogInputSendData
struct ReadAnalogInputSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Number of the analog input 1..32
    ::srci::USINT Index = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogOutputOutCmd
struct ReadAnalogOutputOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Unit of returned Value: • 0: Volt • 1: Ampere
    ::srci::UnitType Unit = ::srci::UnitType::VOLT;
    /// Returned value of analog output
    ::srci::REAL Value = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogOutputParCmd
struct ReadAnalogOutputParCmd {
    /// Number of the analog output 1..32
    ::srci::USINT Index = 0;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogOutputRecvData
struct ReadAnalogOutputRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Unit of returned Value: • 0: Volt • 1: Ampere
    ::srci::USINT Unit = 0;
    /// Returned value of analog output
    ::srci::REAL Value = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadAnalogOutputSendData
struct ReadAnalogOutputSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Number of the analog output 1..32
    ::srci::USINT Index = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DHParameter
struct DHParameter {
    /// DH parameter α for each joint - 0 If not supported
    ::srci::ARRAY<0, 6, ::srci::REAL> Alpha;
    /// DH parameters A for each joint - 0 If not supported
    ::srci::ARRAY<0, 6, ::srci::REAL> A;
    /// DH parameters D for each joint - 0 If not supported
    ::srci::ARRAY<0, 6, ::srci::REAL> D;
    /// DH parameters Theta for each joint - 0 If not supported
    ::srci::ARRAY<0, 6, ::srci::REAL> Theta;
    /// Positive joint direction of each joint. TRUE when positive joint direction points to the right.
    /// See also Figure 6-16.
    ::srci::ARRAY<0, 6, ::srci::BOOL> PositiveJointDirection;
    /// Offset of zero position of joint to zero position suggested by Figure 6-17.
    ::srci::ARRAY<0, 6, ::srci::REAL> JointZeroPosition;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDHParameterOutCmd
struct ReadDHParameterOutCmd {
    /// Denavit–Hartenberg parameter
    ::srci::DHParameter DHParameter;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDHParameterParCmd
struct ReadDHParameterParCmd {
    /// Determines if returned DH parameters use modified convention or classic convention. • 0: Classic
    /// convention (default) • 1: Modified convention
    ::srci::BOOL ModifiedConvention = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDHParameterRecvData
struct ReadDHParameterRecvData : RspHeader {
    /// Denavit–Hartenberg parameter
    ::srci::DHParameter DHParameter;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDHParameterSendData
struct ReadDHParameterSendData : CmdHeader {
    /// Determines if returned DH parameters use modified convention or classic convention. • 0: Classic
    /// convention (default) • 1: Modified convention
    ::srci::BOOL ModifiedConvention = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalInputsOutCmd
struct ReadDigitalInputsOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Returned values of digital inputs
    ::srci::ARRAY<0, 4, ::srci::BYTE> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalInputsParCmd
struct ReadDigitalInputsParCmd {
    /// Specifies the desired byte addresses that shall be read
    ::srci::ARRAY<0, 4, ::srci::USINT> Index;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalInputsRecvData
struct ReadDigitalInputsRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Returned values of digital inputs
    ::srci::ARRAY<0, 4, ::srci::BYTE> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalInputsSendData
struct ReadDigitalInputsSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Specifies the desired byte addresses that shall be read
    ::srci::ARRAY<0, 4, ::srci::USINT> Index;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalOutputsOutCmd
struct ReadDigitalOutputsOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Returned values of digital inputs
    ::srci::ARRAY<0, 4, ::srci::BYTE> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalOutputsParCmd
struct ReadDigitalOutputsParCmd {
    /// Specifies the desired byte addresses that shall be read
    ::srci::ARRAY<0, 4, ::srci::USINT> Index;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalOutputsRecvData
struct ReadDigitalOutputsRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Returned values of digital inputs
    ::srci::ARRAY<0, 4, ::srci::BYTE> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadDigitalOutputsSendData
struct ReadDigitalOutputsSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Specifies the desired byte addresses that shall be read
    ::srci::ARRAY<0, 4, ::srci::USINT> Index;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadFrameDataOutCmd
struct ReadFrameDataOutCmd {
    /// Frame index
    ::srci::USINT FrameNoReturn = 0;
    /// Frame data (see chapter 5.5.6.2)
    ::srci::FrameData FrameData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadFrameDataParCmd
struct ReadFrameDataParCmd {
    /// Frame index • -1: Currently used frame on RC • 0: WCS • 1 (default)..254: UCS (User frames)
    ::srci::INT FrameNo = 1;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadFrameDataRecvData
struct ReadFrameDataRecvData : RspHeader {
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Frame index
    ::srci::USINT FrameNoReturn = 0;
    /// Frame data (see chapter 5.5.6.2)
    ::srci::FrameData FrameData;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadFrameDataSendData
struct ReadFrameDataSendData : CmdHeader {
    /// Frame index • -1: Currently used frame on RC • 0: WCS • 1 (default)..254: UCS (User frames)
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadIntegersOutCmd
struct ReadIntegersOutCmd {
    /// Returned values of integer register
    ::srci::ARRAY<0, 6, ::srci::INT> Values;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadIntegersParCmd
struct ReadIntegersParCmd {
    /// Specifies the desired target values that shall be read
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadIntegersRecvData
struct ReadIntegersRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Returned values of integer register
    ::srci::ARRAY<0, 6, ::srci::INT> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadIntegersSendData
struct ReadIntegersSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Specifies the desired target values that shall be read
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadLoadDataOutCmd
struct ReadLoadDataOutCmd {
    /// Tool index
    ::srci::USINT LoadNoReturn = 0;
    /// Load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadLoadDataParCmd
struct ReadLoadDataParCmd {
    /// Load index • -1: Currently used load on RC • 0: Not possible to read • 1 (default)..254: Load
    /// data
    ::srci::INT LoadNo = 1;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadLoadDataRecvData
struct ReadLoadDataRecvData : RspHeader {
    /// Tool index
    ::srci::USINT LoadNoReturn = 0;
    /// Load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadLoadDataSendData
struct ReadLoadDataSendData : CmdHeader {
    /// Load index • -1: Currently used load on RC • 0: Not possible to read • 1 (default)..254: Load
    /// data
    ::srci::USINT LoadNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadMessagesOutCmd
struct ReadMessagesOutCmd {
    /// ID for function specific acknowledgement mechanism
    ::srci::USINT MsgId = 0;
    /// Number of pending errors on RC
    ::srci::USINT NumberOfActiveErrors = 0;
    /// Number if pending warnings in RC
    ::srci::USINT NumberOfActiveWarnings = 0;
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Message Type
    ::srci::MessageType MsgType = ::srci::MessageType::RI;
    /// Severity of returned message according to .Table 5-49.
    ::srci::Severity Severity = ::srci::Severity::DEACTIVATE;
    /// ErrorCode
    ::srci::DWORD ErrorCode = 0;
    /// Test
    ::srci::STRING<255> Text;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadMessagesParCmd
struct ReadMessagesParCmd {
    /// ID for function specific acknowledgement mechanism
    ::srci::USINT MsgID = 0;
    /// Defines up to which level of severity messages will be transmitted to the PLC’s message buffer
    ::srci::MessageLevel MessageLevel = ::srci::MessageLevel::DEBUG;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadMessagesRecvData
struct ReadMessagesRecvData : RspHeader {
    /// Set TRUE to read messages from RC.
    ::srci::BOOL Enabled = false;
    /// ID for function specific acknowledgement mechanism
    ::srci::USINT MsgId = 0;
    /// Number of pending errors on RC
    ::srci::USINT NumberOfActiveErrors = 0;
    /// Number if pending warnings in RC
    ::srci::USINT NumberOfActiveWarnings = 0;
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Message Type
    ::srci::USINT MsgType = 0;
    /// Severity of returned message according to .Table 5-49.
    ::srci::SINT Severity = 0;
    /// ErrorCode
    ::srci::DWORD ErrorCode = 0;
    /// Test
    ::srci::STRING<255> Text;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadMessagesSendData
struct ReadMessagesSendData : CmdHeader {
    /// ID for function specific acknowledgement mechanism
    ::srci::USINT MsgID = 0;
    /// TRUE when function is returning messages from RC
    ::srci::BOOL Enable = false;
    /// Defines up to which level of severity messages will be transmitted to the PLC’s message buffer
    ::srci::USINT MessageLevel = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRealsOutCmd
struct ReadRealsOutCmd {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Returned values of real register
    ::srci::ARRAY<0, 6, ::srci::REAL> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRealsParCmd
struct ReadRealsParCmd {
    /// Specifies the desired target values that shall be read
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRealsRecvData
struct ReadRealsRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Returned values of real register
    ::srci::ARRAY<0, 6, ::srci::REAL> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRealsSendData
struct ReadRealsSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Specifies the desired target values that shall be read
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// VersionStruct
struct VersionStruct {
    /// Major version
    ::srci::USINT MajorVersion = 0;
    /// Minor version
    ::srci::USINT MinorVersion = 0;
    /// Patch version
    ::srci::USINT PatchVersion = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxisJointUsed
struct AxisJointUsed {
    /// Joint Axis 1 used
    ::srci::BOOL J1 = false;
    /// Joint Axis 2 used
    ::srci::BOOL J2 = false;
    /// Joint Axis 3 used
    ::srci::BOOL J3 = false;
    /// Joint Axis 4 used
    ::srci::BOOL J4 = false;
    /// Joint Axis 5 used
    ::srci::BOOL J5 = false;
    /// Joint Axis 6 used
    ::srci::BOOL J6 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxisExternalUsed
struct AxisExternalUsed {
    /// External Axis 1 used
    ::srci::BOOL E1 = false;
    /// External Axis 2 used
    ::srci::BOOL E2 = false;
    /// External Axis 3 used
    ::srci::BOOL E3 = false;
    /// External Axis 4 used
    ::srci::BOOL E4 = false;
    /// External Axis 5 used
    ::srci::BOOL E5 = false;
    /// External Axis 6 used
    ::srci::BOOL E6 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxisJointUnit
struct AxisJointUnit {
    /// Joint Axis 1 unit
    ::srci::AxisUnit J1 = ::srci::AxisUnit::DEG;
    /// Joint Axis 2 unit
    ::srci::AxisUnit J2 = ::srci::AxisUnit::DEG;
    /// Joint Axis 3 unit
    ::srci::AxisUnit J3 = ::srci::AxisUnit::DEG;
    /// Joint Axis 4 unit
    ::srci::AxisUnit J4 = ::srci::AxisUnit::DEG;
    /// Joint Axis 5 unit
    ::srci::AxisUnit J5 = ::srci::AxisUnit::DEG;
    /// Joint Axis 6 unit
    ::srci::AxisUnit J6 = ::srci::AxisUnit::DEG;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxisExternalUnit
struct AxisExternalUnit {
    /// External Axis 1 used
    ::srci::AxisUnit E1 = ::srci::AxisUnit::DEG;
    /// External Axis 2 used
    ::srci::AxisUnit E2 = ::srci::AxisUnit::DEG;
    /// External Axis 3 used
    ::srci::AxisUnit E3 = ::srci::AxisUnit::DEG;
    /// External Axis 4 used
    ::srci::AxisUnit E4 = ::srci::AxisUnit::DEG;
    /// External Axis 5 used
    ::srci::AxisUnit E5 = ::srci::AxisUnit::DEG;
    /// External Axis 6 used
    ::srci::AxisUnit E6 = ::srci::AxisUnit::DEG;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RCSupportedFunctions
struct RCSupportedFunctions {
    /// Byte 00 - Bit 0
    ::srci::BOOL Reserved = false;
    /// Byte 00 - Bit 1 -> must be initialized with true, because this command is part of the interface
    /// initialization
    ::srci::BOOL ReadRobotData = true;
    /// Byte 00 - Bit 2
    ::srci::BOOL EnableRobot = false;
    /// Byte 00 - Bit 3
    ::srci::BOOL GroupReset = false;
    /// Byte 00 - Bit 4
    ::srci::BOOL ReadActualPosition = false;
    /// Byte 00 - Bit 5
    ::srci::BOOL ReadActualPositionCyclic = false;
    /// Byte 00 - Bit 6 -> must be initialized with true, because this command is part of the interface
    /// initialization
    ::srci::BOOL ExchangeConfiguration = true;
    /// Byte 00 - Bit 7
    ::srci::BOOL SetSequence = false;
    /// Byte 01 - Bit 0
    ::srci::BOOL ChangeSpeedOverride = false;
    /// Byte 01 - Bit 1 -> must be initialized with true, because this command is part of the interface
    /// initialization
    ::srci::BOOL ReadMessages = true;
    /// Byte 01 - Bit 2
    ::srci::BOOL ReadRobotReferenceDynamics = false;
    /// Byte 01 - Bit 3
    ::srci::BOOL WriteFrameData = false;
    /// Byte 01 - Bit 4
    ::srci::BOOL WriteToolData = false;
    /// Byte 01 - Bit 5
    ::srci::BOOL WriteLoadData = false;
    /// Byte 01 - Bit 6
    ::srci::BOOL WriteRobotReferenceDynamics = false;
    /// Byte 01 - Bit 7
    ::srci::BOOL WriteRobotDefaultDynamics = false;
    /// Byte 02 - Bit 0
    ::srci::BOOL ReadRobotDefaultDynamics = false;
    /// Byte 02 - Bit 1
    ::srci::BOOL ReadFrameData = false;
    /// Byte 02 - Bit 2
    ::srci::BOOL ReadToolData = false;
    /// Byte 02 - Bit 3
    ::srci::BOOL ReadLoadData = false;
    /// Byte 02 - Bit 4
    ::srci::BOOL ReadRobotSWLimits = false;
    /// Byte 02 - Bit 5
    ::srci::BOOL GroupJog = false;
    /// Byte 02 - Bit 6
    ::srci::BOOL MoveLinearAbsolute = false;
    /// Byte 02 - Bit 7
    ::srci::BOOL MoveDirectAbsolute = false;
    /// Byte 03 - Bit 0
    ::srci::BOOL MoveAxesAbsolute = false;
    /// Byte 03 - Bit 1
    ::srci::BOOL GroupStop = false;
    /// Byte 03 - Bit 2
    ::srci::BOOL GroupContinue = false;
    /// Byte 03 - Bit 3
    ::srci::BOOL GroupInterrupt = false;
    /// Byte 03 - Bit 4
    ::srci::BOOL ReturnToPrimary = false;
    /// Byte 03 - Bit 5
    ::srci::BOOL MoveLinearAbsoluteJ = false;
    /// Byte 03 - Bit 6
    ::srci::BOOL MoveDirectRelative = false;
    /// Byte 03 - Bit 7
    ::srci::BOOL MoveAxesRelative = false;
    /// Byte 04 - Bit 0
    ::srci::BOOL MoveCircularAbsolute = false;
    /// Byte 04 - Bit 1
    ::srci::BOOL MoveCircularRelative = false;
    /// Byte 04 - Bit 2
    ::srci::BOOL MoveLinearOffset = false;
    /// Byte 04 - Bit 3
    ::srci::BOOL MoveDirectOffset = false;
    /// Byte 04 - Bit 4
    ::srci::BOOL WaitTime = false;
    /// Byte 04 - Bit 5
    ::srci::BOOL ReadDigitalInputs = false;
    /// Byte 04 - Bit 6
    ::srci::BOOL ReadDigitalOutputs = false;
    /// Byte 04 - Bit 7
    ::srci::BOOL WriteDigitalOutputs = false;
    /// Byte 05 - Bit 0
    ::srci::BOOL ReadIntegers = false;
    /// Byte 05 - Bit 1
    ::srci::BOOL ReadReals = false;
    /// Byte 05 - Bit 2
    ::srci::BOOL WriteIntegers = false;
    /// Byte 05 - Bit 3
    ::srci::BOOL WriteReals = false;
    /// Byte 05 - Bit 4
    ::srci::BOOL MoveLinearCam = false;
    /// Byte 05 - Bit 5
    ::srci::BOOL MoveDirectCam = false;
    /// Byte 05 - Bit 6
    ::srci::BOOL MoveCircularCam = false;
    /// Byte 05 - Bit 7
    ::srci::BOOL SetTriggerRegister = false;
    /// Byte 06 - Bit 0
    ::srci::BOOL SetTriggerLimit = false;
    /// Byte 06 - Bit 1
    ::srci::BOOL SetTriggerUser = false;
    /// Byte 06 - Bit 2
    ::srci::BOOL SetTriggerError = false;
    /// Byte 06 - Bit 3
    ::srci::BOOL ReactAtTrigger = false;
    /// Byte 06 - Bit 4
    ::srci::BOOL WaitForTrigger = false;
    /// Byte 06 - Bit 5
    ::srci::BOOL ReadSystemVariable = false;
    /// Byte 06 - Bit 6
    ::srci::BOOL WriteSystemVariable = false;
    /// Byte 06 - Bit 7
    ::srci::BOOL CalculateForwardKinematic = false;
    /// Byte 07 - Bit 0
    ::srci::BOOL CalculateInverseKinematic = false;
    /// Byte 07 - Bit 1
    ::srci::BOOL CalculateCartesianPosition = false;
    /// Byte 07 - Bit 2
    ::srci::BOOL CalculateTool = false;
    /// Byte 07 - Bit 3
    ::srci::BOOL CalculateFrame = false;
    /// Byte 07 - Bit 4
    ::srci::BOOL ActivateNextCommand = false;
    /// Byte 07 - Bit 5
    ::srci::BOOL ShiftPosition = false;
    /// Byte 07 - Bit 6
    ::srci::BOOL CallSubprogram = false;
    /// Byte 07 - Bit 7
    ::srci::BOOL MoveLinearRelative = false;
    /// Byte 08 - Bit 0
    ::srci::BOOL WriteCallSubprogramCyclic = false;
    /// Byte 08 - Bit 1
    ::srci::BOOL ReadCallSubprogramCyclic = false;
    /// Byte 08 - Bit 2
    ::srci::BOOL StopSubprogram = false;
    /// Byte 08 - Bit 3
    ::srci::BOOL ReadDHParameter = false;
    /// Byte 08 - Bit 4
    ::srci::BOOL RestartController = false;
    /// Byte 08 - Bit 5
    ::srci::BOOL ReadActualTCPVelocity = false;
    /// Byte 08 - Bit 6
    ::srci::BOOL UserLogin = false;
    /// Byte 08 - Bit 7
    ::srci::BOOL SwitchLanguage = false;
    /// Byte 09 - Bit 0
    ::srci::BOOL WriteRobotSWLimits = false;
    /// Byte 09 - Bit 1
    ::srci::BOOL SetOperationMode = false;
    /// Byte 09 - Bit 2
    ::srci::BOOL ReadWorkArea = false;
    /// Byte 09 - Bit 3
    ::srci::BOOL WriteWorkArea = false;
    /// Byte 09 - Bit 4
    ::srci::BOOL ActivateWorkArea = false;
    /// Byte 09 - Bit 5
    ::srci::BOOL MonitorWorkArea = false;
    /// Byte 09 - Bit 6
    ::srci::BOOL MoveApproachLinear = false;
    /// Byte 09 - Bit 7
    ::srci::BOOL MoveDepartLinear = false;
    /// Byte 10 - Bit 0
    ::srci::BOOL MoveApproachDirect = false;
    /// Byte 10 - Bit 1
    ::srci::BOOL MoveDepartDirect = false;
    /// Byte 10 - Bit 2
    ::srci::BOOL SearchHardstop = false;
    /// Byte 10 - Bit 3
    ::srci::BOOL SearchHardstopJ = false;
    /// Byte 10 - Bit 4
    ::srci::BOOL MovePickPlaceLinear = false;
    /// Byte 10 - Bit 5
    ::srci::BOOL MovePickPlaceDirect = false;
    /// Byte 10 - Bit 6
    ::srci::BOOL ActivateConveyorTracking = false;
    /// Byte 10 - Bit 7
    ::srci::BOOL RedefineTrackingPosition = false;
    /// Byte 11 - Bit 0
    ::srci::BOOL SyncToConveyor = false;
    /// Byte 11 - Bit 1
    ::srci::BOOL ConfigureConveyor = false;
    /// Byte 11 - Bit 2
    ::srci::BOOL MoveSuperImposed = false;
    /// Byte 11 - Bit 3
    ::srci::BOOL MoveSuperImposedDynamic = false;
    /// Byte 11 - Bit 4
    ::srci::BOOL ReadAnalogInput = false;
    /// Byte 11 - Bit 5
    ::srci::BOOL ReadAnalogOutput = false;
    /// Byte 11 - Bit 6
    ::srci::BOOL WriteAnalogOutput = false;
    /// Byte 11 - Bit 7
    ::srci::BOOL MeasuringInput = false;
    /// Byte 12 - Bit 0
    ::srci::BOOL AbortMeasuringInput = false;
    /// Byte 12 - Bit 1
    ::srci::BOOL SetTriggerMotion = false;
    /// Byte 12 - Bit 2
    ::srci::BOOL OpenBrake = false;
    /// Byte 12 - Bit 3
    ::srci::BOOL PathAccuracyMode = false;
    /// Byte 12 - Bit 4
    ::srci::BOOL AvoidSingularity = false;
    /// Byte 12 - Bit 5
    ::srci::BOOL ForceControl = false;
    /// Byte 12 - Bit 6
    ::srci::BOOL ForceLimit = false;
    /// Byte 12 - Bit 7
    ::srci::BOOL ReadActualForce = false;
    /// Byte 13 - Bit 0
    ::srci::BOOL BrakeTest = false;
    /// Byte 13 - Bit 1
    ::srci::BOOL SoftSwitchTCP = false;
    /// Byte 13 - Bit 2
    ::srci::BOOL CreateSpline = false;
    /// Byte 13 - Bit 3
    ::srci::BOOL DeleteSpline = false;
    /// Byte 13 - Bit 4
    ::srci::BOOL MoveSpline = false;
    /// Byte 13 - Bit 5
    ::srci::BOOL DynamicSpline = false;
    /// Byte 13 - Bit 6
    ::srci::BOOL LoadMeasurementAutomatic = false;
    /// Byte 13 - Bit 7
    ::srci::BOOL LoadMeasurementSequential = false;
    /// Byte 14 - Bit 0
    ::srci::BOOL CollisionDetection = false;
    /// Byte 14 - Bit 1
    ::srci::BOOL FreeDrive = false;
    /// Byte 14 - Bit 2
    ::srci::BOOL UnitMeasurement = false;
    /// Byte 14 - Bit 3
    ::srci::BOOL Byte14Bit03 = false;
    /// Byte 14 - Bit 4
    ::srci::BOOL Byte14Bit04 = false;
    /// Byte 14 - Bit 5
    ::srci::BOOL Byte14Bit05 = false;
    /// Byte 14 - Bit 6
    ::srci::BOOL Byte14Bit06 = false;
    /// Byte 14 - Bit 7
    ::srci::BOOL Byte14Bit07 = false;
    /// Byte 15 - Bit 0
    ::srci::BOOL Byte15Bit00 = false;
    /// Byte 15 - Bit 1
    ::srci::BOOL Byte15Bit01 = false;
    /// Byte 15 - Bit 2
    ::srci::BOOL Byte15Bit02 = false;
    /// Byte 15 - Bit 3
    ::srci::BOOL Byte15Bit03 = false;
    /// Byte 15 - Bit 4
    ::srci::BOOL Byte15Bit04 = false;
    /// Byte 15 - Bit 5
    ::srci::BOOL Byte15Bit05 = false;
    /// Byte 15 - Bit 6
    ::srci::BOOL Byte15Bit06 = false;
    /// Byte 15 - Bit 7
    ::srci::BOOL Byte15Bit07 = false;
    /// Byte 16 - Bit 0
    ::srci::BOOL Byte16Bit00 = false;
    /// Byte 15 - Bit 1
    ::srci::BOOL Byte16Bit01 = false;
    /// Byte 15 - Bit 2
    ::srci::BOOL Byte16Bit02 = false;
    /// Byte 15 - Bit 3
    ::srci::BOOL Byte16Bit03 = false;
    /// Byte 15 - Bit 4
    ::srci::BOOL Byte16Bit04 = false;
    /// Byte 15 - Bit 5
    ::srci::BOOL Byte16Bit05 = false;
    /// Byte 15 - Bit 6
    ::srci::BOOL Byte16Bit06 = false;
    /// Byte 15 - Bit 7
    ::srci::BOOL Byte16Bit07 = false;
    /// Byte 17 - Bit 0
    ::srci::BOOL Byte17Bit00 = false;
    /// Byte 17 - Bit 1
    ::srci::BOOL Byte17Bit01 = false;
    /// Byte 17 - Bit 2
    ::srci::BOOL Byte17Bit02 = false;
    /// Byte 17 - Bit 3
    ::srci::BOOL Byte17Bit03 = false;
    /// Byte 17 - Bit 4
    ::srci::BOOL Byte17Bit04 = false;
    /// Byte 17 - Bit 5
    ::srci::BOOL Byte17Bit05 = false;
    /// Byte 17 - Bit 6
    ::srci::BOOL Byte17Bit06 = false;
    /// Byte 17 - Bit 7
    ::srci::BOOL Byte17Bit07 = false;
    /// Byte 18 - Bit 0
    ::srci::BOOL Byte18Bit00 = false;
    /// Byte 18 - Bit 1
    ::srci::BOOL Byte18Bit01 = false;
    /// Byte 18 - Bit 2
    ::srci::BOOL Byte18Bit02 = false;
    /// Byte 18 - Bit 3
    ::srci::BOOL Byte18Bit03 = false;
    /// Byte 18 - Bit 4
    ::srci::BOOL Byte18Bit04 = false;
    /// Byte 18 - Bit 5
    ::srci::BOOL Byte18Bit05 = false;
    /// Byte 18 - Bit 6
    ::srci::BOOL Byte18Bit06 = false;
    /// Byte 18 - Bit 7
    ::srci::BOOL Byte18Bit07 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDataOutCmd
struct ReadRobotDataOutCmd {
    /// RC manufacturer name
    ::srci::STRING<20> RCManufacturer;
    /// RC part number
    ::srci::STRING<20> RCOrderID;
    /// RC serial number
    ::srci::STRING<16> RCSerialNumber;
    /// RA serial number
    ::srci::STRING<16> RASerialNumber;
    /// Robot firmware version in manufacturer -specific format
    ::srci::STRING<12> RCFirmwareVersion;
    /// Version of the server implementation in the format X.X.X (spec table 6-18) (comment missing)
    ::srci::STRING<11> RCInterpreterVersion;
    /// Version of the SRCI interpreter on the RC as numbers (spec 6.1.2 table 6-11: Major, Minor,
    /// Patch) (the text RCInterpreterVersion was decoded from single characters)
    ::srci::VersionStruct RCInterpreterVersionNumber;
    /// TRUE = Axis used in Robot FALSE = Axis NOT used. See Table 6-13 for bit assignment
    ::srci::AxisJointUsed AxisJointUsed;
    /// TRUE = Axis used by Robot FALSE = Axis NOT used. See Table 6-13 for bit assignment.
    ::srci::AxisExternalUsed AxisExternalUsed;
    /// TRUE = mm FALSE = ° See Table 6-13 for bit assignment.
    ::srci::AxisJointUnit AxisJointUnit;
    /// TRUE = mm FALSE = ° See Table 6-13 for bit assignment
    ::srci::AxisExternalUnit AxisExternalUnit;
    /// • TRUE: Function is supported by RC • FALSE: Function is not supported by RC See Table 6-14 for
    /// bit assignment.
    ::srci::RCSupportedFunctions RCSupportedFunctions;
    /// Unique and unmodifiable identification of the RA.
    ::srci::STRING<16> RobotID;
    /// Interpreter task cycle time of the RC [ms]
    ::srci::UINT InterpreterCycleTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDataParCmd
struct ReadRobotDataParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDataRecvData
struct ReadRobotDataRecvData : RspHeader {
    /// RC manufacturer name
    ::srci::STRING<20> RCManufacturer;
    /// RC part number
    ::srci::STRING<20> RCOrderID;
    /// RC serial number
    ::srci::STRING<16> RCSerialNumber;
    /// RA serial number
    ::srci::STRING<16> RASerialNumber;
    /// Robot firmware version in manufacturer -specific format
    ::srci::STRING<12> RCFirmwareVersion;
    ::srci::STRING<11> RCInterpreterVersion;
    /// Version of the SRCI interpreter on the RC as numbers (spec 6.1.2 table 6-11: Major, Minor,
    /// Patch) (the text RCInterpreterVersion was decoded from single characters)
    ::srci::VersionStruct RCInterpreterVersionNumber;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// TRUE = Axis used in Robot FALSE = Axis NOT used. See Table 6-13 for bit assignment
    ::srci::BYTE AxisJointUsed = 0;
    /// TRUE = Axis used by Robot FALSE = Axis NOT used. See Table 6-13 for bit assignment.
    ::srci::BYTE AxisExternalUsed = 0;
    /// TRUE = mm FALSE = ° See Table 6-13 for bit assignment.
    ::srci::BYTE AxisJointUnit = 0;
    /// TRUE = mm FALSE = ° See Table 6-13 for bit assignment
    ::srci::BYTE AxisExternalUnit = 0;
    /// • TRUE: Function is supported by RC • FALSE: Function is not supported by RC See Table 6-14 for
    /// bit assignment.
    ::srci::ARRAY<0, 18, ::srci::BYTE> RCSupportedFunctions;
    /// Reserve 2
    ::srci::BYTE Reserve2 = 0;
    /// Unique and unmodifiable identification of the RA.
    ::srci::STRING<16> RobotID;
    /// Interpreter task cycle time of the RC [ms]
    ::srci::UINT InterpreterCycleTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDataSendData
struct ReadRobotDataSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DefaultDynamics
struct DefaultDynamics {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Maximum velocity for the axes. Range [%]: • <0% : Use default velocity given by the user • 0% :
    /// Use internal minimal velocity • 100% : Use the entire reference velocity, given by the user
    ::srci::REAL VelocityRate = 0.0F;
    /// Maximum acceleration. Range [%]: • <0% : Use default acceleration given by the user • 0% : Use
    /// internal minimal acceleration • 100% : Use the entire reference acceleration, given by the user
    ::srci::REAL AccelerationRate = 0.0F;
    /// Maximum deceleration. Range [%] : • <0% : Use default deceleration given by the user • 0% : Use
    /// internal minimal deceleration • 100% : Use the entire reference deceleration, given by the user
    ::srci::REAL DecelerationRate = 0.0F;
    /// Maximum jerk Range [%] : • <0% : Use default jerk given by the user • 0% : Use internal minimal
    /// jerk • 100% : Use the entire reference jerk, given by the user (Trapezoidal if possible)
    ::srci::REAL JerkRate = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDefaultDynamicsOutCmd
struct ReadRobotDefaultDynamicsOutCmd {
    /// Default dynamics values according to Table 6-172.
    ::srci::DefaultDynamics DynamicValues;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDefaultDynamicsParCmd
struct ReadRobotDefaultDynamicsParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDefaultDynamicsRecvData
struct ReadRobotDefaultDynamicsRecvData : RspHeader {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Maximum velocity for the axes. Range [%]: • <0% : Use default velocity given by the user • 0% :
    /// Use internal minimal velocity • 100% : Use the entire reference velocity, given by the user
    ::srci::UINT VelocityRate = 0;
    /// Maximum acceleration. Range [%]: • <0% : Use default acceleration given by the user • 0% : Use
    /// internal minimal acceleration • 100% : Use the entire reference acceleration, given by the user
    ::srci::UINT AccelerationRate = 0;
    /// Maximum deceleration. Range [%] : • <0% : Use default deceleration given by the user • 0% : Use
    /// internal minimal deceleration • 100% : Use the entire reference deceleration, given by the user
    ::srci::UINT DecelerationRate = 0;
    /// Maximum jerk Range [%] : • <0% : Use default jerk given by the user • 0% : Use internal minimal
    /// jerk • 100% : Use the entire reference jerk, given by the user (Trapezoidal if possible)
    ::srci::UINT JerkRate = 0;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotDefaultDynamicsSendData
struct ReadRobotDefaultDynamicsSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReferenceDynamics
struct ReferenceDynamics {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Path velocity [mm/s](tangent) at 100% • <0: (default) - Do not change values • ≥0: Change values
    /// according to input value
    ::srci::REAL VelocityReference = 0.0F;
    /// Path acceleration [mm/s2] at 100% • <0: (default) - Do not change values • ≥0: Change values
    /// according to input value
    ::srci::REAL AccelerationReference = 0.0F;
    /// Path deceleration [mm/s2] at 100% • <0: (default) - Do not change values • ≥0: Change values
    /// according to input value
    ::srci::REAL DecelerationReference = 0.0F;
    /// Jerk [mm/s3] at 100% • <0: (default) - Do not change values • ≥0: Change values according to
    /// input value
    ::srci::REAL JerkReference = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotReferenceDynamicsOutCmd
struct ReadRobotReferenceDynamicsOutCmd {
    /// Reference dynamics values according to Table 6-158.
    ::srci::ReferenceDynamics DynamicValues;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotReferenceDynamicsParCmd
struct ReadRobotReferenceDynamicsParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotReferenceDynamicsRecvData
struct ReadRobotReferenceDynamicsRecvData : RspHeader {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Path velocity [mm/s](tangent) at 100% • <0: (default) - Do not change values • ≥0: Change values
    /// according to input value
    ::srci::REAL VelocityReference = 0.0F;
    /// Path acceleration [mm/s2] at 100% • <0: (default) - Do not change values • ≥0: Change values
    /// according to input value
    ::srci::REAL AccelerationReference = 0.0F;
    /// Path deceleration [mm/s2] at 100% • <0: (default) - Do not change values • ≥0: Change values
    /// according to input value
    ::srci::REAL DecelerationReference = 0.0F;
    /// Jerk [mm/s3] at 100% • <0: (default) - Do not change values • ≥0: Change values according to
    /// input value
    ::srci::REAL JerkReference = 0.0F;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotReferenceDynamicsSendData
struct ReadRobotReferenceDynamicsSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SWLimits
struct SWLimits {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Negative software limit for Joint J1 [mm/°]
    ::srci::REAL J1LowerLimit = 0.0F;
    /// Positive software limit for Joint J1 [mm/°]
    ::srci::REAL J1UpperLimit = 0.0F;
    /// Negative software limit for Joint J2 [mm/°]
    ::srci::REAL J2LowerLimit = 0.0F;
    /// Positive software limit for Joint J2 [mm/°]
    ::srci::REAL J2UpperLimit = 0.0F;
    /// Negative software limit for Joint J3 [mm/°]
    ::srci::REAL J3LowerLimit = 0.0F;
    /// Positive software limit for Joint J3 [mm/°]
    ::srci::REAL J3UpperLimit = 0.0F;
    /// Negative software limit for Joint J4 [mm/°]
    ::srci::REAL J4LowerLimit = 0.0F;
    /// Positive software limit for Joint J4 [mm/°]
    ::srci::REAL J4UpperLimit = 0.0F;
    /// Negative software limit for Joint J5 [mm/°]
    ::srci::REAL J5LowerLimit = 0.0F;
    /// Positive software limit for Joint J5 [mm/°]
    ::srci::REAL J5UpperLimit = 0.0F;
    /// Negative software limit for Joint J6 [mm/°]
    ::srci::REAL J6LowerLimit = 0.0F;
    /// Positive software limit for Joint J6 [mm/°]
    ::srci::REAL J6UpperLimit = 0.0F;
    /// Negative software limit for axis E1 [mm/°]
    ::srci::REAL E1LowerLimit = 0.0F;
    /// Positive software limit for axis E1 [mm/°]
    ::srci::REAL E1UpperLimit = 0.0F;
    /// Negative software limit for axis E2 [mm/°]
    ::srci::REAL E2LowerLimit = 0.0F;
    /// Positive software limit for axis E2 [mm/°]
    ::srci::REAL E2UpperLimit = 0.0F;
    /// Negative software limit for axis E3 [mm/°]
    ::srci::REAL E3LowerLimit = 0.0F;
    /// Positive software limit for axis E3 [mm/°]
    ::srci::REAL E3UpperLimit = 0.0F;
    /// Negative software limit for axis E4 [mm/°]
    ::srci::REAL E4LowerLimit = 0.0F;
    /// Positive software limit for axis E4 [mm/°]
    ::srci::REAL E4UpperLimit = 0.0F;
    /// Negative software limit for axis E5 [mm/°]
    ::srci::REAL E5LowerLimit = 0.0F;
    /// Positive software limit for axis E5 [mm/°]
    ::srci::REAL E5UpperLimit = 0.0F;
    /// Negative software limit for axis E6 [mm/°]
    ::srci::REAL E6LowerLimit = 0.0F;
    /// Positive software limit for axis E6 [mm/°]
    ::srci::REAL E6UpperLimit = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotSWLimitsOutCmd
struct ReadRobotSWLimitsOutCmd {
    /// DLimits for joints and external axes according to Table 6-197.
    ::srci::SWLimits LimitValues;
    /// The limits were changed on the RC since the last synchronization (byte 106 of the response)
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotSWLimitsParCmd
struct ReadRobotSWLimitsParCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotSWLimitsRecvData
struct ReadRobotSWLimitsRecvData : RspHeader {
    /// DLimits for joints and external axes according to Table 6-197.
    ::srci::SWLimits LimitValues;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadRobotSWLimitsSendData
struct ReadRobotSWLimitsSendData : CmdHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSystemVariableOutCmd
struct ReadSystemVariableOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Parameter data type as specified in Table 6-635.
    ::srci::ARRAY<0, 7, ::srci::USINT> DataType;
    /// Parameter data addressed by input values of ParameterID[0] and SubParameterID[0]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_0;
    /// Parameter data addressed by input values of ParameterID[1] and SubParameterID[1]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_1;
    /// Parameter data addressed by input values of ParameterID[2] and SubParameterID[2]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_2;
    /// Parameter data addressed by input values of ParameterID[3] and SubParameterID[3]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_3;
    /// Parameter data addressed by input values of ParameterID[4] and SubParameterID[4]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_4;
    /// Parameter data addressed by input values of ParameterID[5] and SubParameterID[5]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_5;
    /// Parameter data addressed by input values of ParameterID[6] and SubParameterID[6]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_6;
    /// Parameter data addressed by input values of ParameterID[7] and SubParameterID[7]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_7;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSystemVariableParCmd
struct ReadSystemVariableParCmd {
    /// Defines the parameter list which should be used: • FALSE: Standardized parameter list (default):
    /// - Read parameters on the RC based on a standardized parameter list • TRUE: Manufacturer specific
    /// parameter list: - Read parameters on the RC based on robot manufacturers-specific parameter
    /// lists
    ::srci::BOOL RCParameter = false;
    /// Requested parameter ID in selected parameter list. • 0: undefined (default) • 1..65 535:
    /// Parameter ID
    ::srci::ARRAY<0, 7, ::srci::UINT> ParameterID;
    /// ID of the requested sub parameter in selected parameter list. • 0: ID 0 (default) (relates only
    /// to parameters without sub parameters) • 1..255: Indices 1 to 255 (relates only to parameters
    /// with sub parameters)
    ::srci::ARRAY<0, 7, ::srci::USINT> SubParameterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSystemVariableRecvData
struct ReadSystemVariableRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Parameter data type as specified in Table 6-635.
    ::srci::ARRAY<0, 7, ::srci::USINT> DataType;
    /// Parameter data addressed by input values of ParameterID[0] and SubParameterID[0]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_0;
    /// Parameter data addressed by input values of ParameterID[1] and SubParameterID[1]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_1;
    /// Parameter data addressed by input values of ParameterID[2] and SubParameterID[2]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_2;
    /// Parameter data addressed by input values of ParameterID[3] and SubParameterID[3]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_3;
    /// Parameter data addressed by input values of ParameterID[4] and SubParameterID[4]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_4;
    /// Parameter data addressed by input values of ParameterID[5] and SubParameterID[5]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_5;
    /// Parameter data addressed by input values of ParameterID[6] and SubParameterID[6]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_6;
    /// Parameter data addressed by input values of ParameterID[7] and SubParameterID[7]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_7;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadSystemVariableSendData
struct ReadSystemVariableSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Defines the parameter list which should be used: • FALSE: Standardized parameter list (default):
    /// - Read parameters on the RC based on a standardized parameter list • TRUE: Manufacturer specific
    /// parameter list: - Read parameters on the RC based on robot manufacturers-specific parameter
    /// lists
    ::srci::BOOL RCParameter = false;
    /// Requested parameter ID in selected parameter list. • 0: undefined (default) • 1..65 535:
    /// Parameter ID
    ::srci::ARRAY<0, 7, ::srci::UINT> ParameterID;
    /// ID of the requested sub parameter in selected parameter list. • 0: ID 0 (default) (relates only
    /// to parameters without sub parameters) • 1..255: Indices 1 to 255 (relates only to parameters
    /// with sub parameters)
    ::srci::ARRAY<0, 7, ::srci::USINT> SubParameterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadToolDataOutCmd
struct ReadToolDataOutCmd {
    /// Tool index
    ::srci::USINT ToolNoReturn = 0;
    /// Tool data (see chapter 5.5.6.3)
    ::srci::ToolData ToolData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadToolDataParCmd
struct ReadToolDataParCmd {
    /// Tool index • -1: Currently used tool on RC • 0: Flange - Not possible to change • 1
    /// (default)..254: Tool Frame
    ::srci::INT ToolNo = 1;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadToolDataRecvData
struct ReadToolDataRecvData : RspHeader {
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Tool index
    ::srci::USINT ToolNoReturn = 0;
    /// Tool data (see chapter 5.5.6.3)
    ::srci::ToolData ToolData;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadToolDataSendData
struct ReadToolDataSendData : CmdHeader {
    /// Tool index • -1: Currently used tool on RC • 0: Flange - Not possible to change • 1
    /// (default)..254: Tool Frame
    ::srci::USINT ToolNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopOutCmd
struct SearchHardStopOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// The robot arm has detected an obstruction and stopped the movement
    ::srci::BOOL InClamping = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopParCmd
struct SearchHardStopParCmd {
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// Defines the type of collision detection, which parameter should be observed
    ::srci::DetectionMode DetectionMode = ::srci::DetectionMode::TORQUE;
    /// Additional parameter for the detection of an end position. Defines the limits for seven joints,
    /// where the robot stops when one of the limits is reached. Unit is depending on the
    /// "DetectionMode": • Torque (default) [Nm] - Only positive values accepted • Force [N] - Only
    /// positive values accepted • Electrical current [A] - Only positive values accepted • Following
    /// Error [mm] - >0: Robot stops when the following error reached positive limit - <0: Robot stops
    /// when the following error reaches the negative limit
    ::srci::ARRAY<0, 5, ::srci::REAL> DetectionVector;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::OriMode OriMode = ::srci::OriMode::LINEAR_INTERPOLATED;
    /// Defines the usage of the config byte inside the position according to Table 6-425
    ::srci::ArmConfigParameter ConfigMode = [] { ::srci::ArmConfigParameter v; v.Shoulder = ::srci::ArmConfigShoulder::SAME; v.Elbow = ::srci::ArmConfigElbow::SAME; v.Wrist = ::srci::ArmConfigWrist::SAME; return v; }();
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::TurnMode TurnMode = ::srci::TurnMode::FREE;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopRecvData
struct SearchHardStopRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// The robot arm has detected an obstruction and stopped the movement
    ::srci::BOOL InClamping = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopSendData
struct SearchHardStopSendData : CmdHeader {
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Absolute target coordinates in the selected coordinate system (see input parameters ToolNo and
    /// FrameNo)
    ::srci::RobotCartesianPosition Position;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::USINT OriMode = 0;
    /// Defines the type of collision detection, which parameter should be observed
    ::srci::USINT DetectionMode = 0;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Additional parameter for the detection of an end position. Defines the limits for seven joints,
    /// where the robot stops when one of the limits is reached. Unit is depending on the
    /// "DetectionMode": • Torque (default) [Nm] - Only positive values accepted • Force [N] - Only
    /// positive values accepted • Electrical current [A] - Only positive values accepted • Following
    /// Error [mm] - >0: Robot stops when the following error reached positive limit - <0: Robot stops
    /// when the following error reaches the negative limit
    ::srci::ARRAY<0, 5, ::srci::REAL> DetectionVector;
    /// Defines the usage of the config byte inside the position according to Table 6-425
    ::srci::ARRAY<0, 1, ::srci::BYTE> ConfigMode;
    /// Defines the usage of the TurnNumber byte inside the position.
    ::srci::USINT TurnMode = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopJOutCmd
struct SearchHardStopJOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// The robot arm has detected an obstruction and stopped the movement
    ::srci::BOOL InClamping = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopJParCmd
struct SearchHardStopJParCmd {
    /// Absolute end position of the robot in Joint position.
    ::srci::RobotJointPosition JointPosition;
    /// Defines the type of collision detection, which parameter should be observed
    ::srci::DetectionMode DetectionMode = ::srci::DetectionMode::TORQUE;
    /// Additional parameter for the detection of an end position. Defines the limits for seven joints,
    /// where the robot stops when one of the limits is reached. Unit is depending on the
    /// "DetectionMode": • Torque (default) [Nm] - Only positive values accepted • Force [N] - Only
    /// positive values accepted • Electrical current [A] - Only positive values accepted • Following
    /// Error [mm] - >0: Robot stops when the following error reached positive limit - <0: Robot stops
    /// when the following error reaches the negative limit
    ::srci::ARRAY<0, 5, ::srci::REAL> DetectionVector;
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = -1.0F;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = -1.0F;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = -1.0F;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = -1.0F;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopJRecvData
struct SearchHardStopJRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// The robot arm has detected an obstruction and stopped the movement
    ::srci::BOOL InClamping = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SearchHardStopJSendData
struct SearchHardStopJSendData : CmdHeader {
    /// TCP velocity in % of nominal velocity • <0%: (default) - Use default velocity • 0%: - Use
    /// internal minimal velocity • 100%: - Use maximal reference velocity See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration • <0%: (default) - Use default
    /// acceleration • 0%: - Use internal minimal acceleration • 100%: - Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration • <0%: (default) - Use default
    /// deceleration • 0%: - Use internal minimal deceleration • 100%: - Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk • <0%: (default) - Use default jerk • 0%: - Use
    /// internal minimal jerk • 100%: - Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Absolute end position of the robot in Joint position.
    ::srci::RobotJointPosition JointPosition;
    /// Parameter to describe how the orientation axes (RX, RY, RZ) will be interpolated during the
    /// movement
    ::srci::USINT OriMode = 0;
    /// Defines the type of collision detection, which parameter should be observed
    ::srci::USINT DetectionMode = 0;
    /// Set TRUE to allow manipulation of this move command through superimposing functions. For more
    /// information see chapter 5.5.9.5
    ::srci::BOOL Manipulation = false;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Additional parameter for the detection of an end position. Defines the limits for seven joints,
    /// where the robot stops when one of the limits is reached. Unit is depending on the
    /// "DetectionMode": • Torque (default) [Nm] - Only positive values accepted • Force [N] - Only
    /// positive values accepted • Electrical current [A] - Only positive values accepted • Following
    /// Error [mm] - >0: Robot stops when the following error reached positive limit - <0: Robot stops
    /// when the following error reaches the negative limit
    ::srci::ARRAY<0, 5, ::srci::REAL> DetectionVector;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateSplineOutCmd
struct CreateSplineOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SplineData
struct SplineData {
    /// Absolute target coordinates in the selected coordinate system (see ToolNo and FrameNo).
    ::srci::RobotCartesianPosition Position;
    /// TCP velocity in % of nominal velocity. • <0% : Use default velocity (default) • 0% : Use
    /// internal minimal velocity • 100% : Use maximal reference velocity • See chapter 5.5.7 Robot
    /// dynamics
    ::srci::REAL VelocityRate = 0.0F;
    /// Acceleration for movement in % of nominal acceleration. • <0% : Use default acceleration
    /// (default) • 0% : Use internal minimal acceleration • 100% : Use maximal reference acceleration •
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = 0.0F;
    /// Deceleration for movement in % of nominal deceleration. • <0% : Use default deceleration
    /// (default) • 0% : Use internal minimal deceleration • 100% : Use maximal reference deceleration •
    /// See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = 0.0F;
    /// Jerk of the movement in % of nominal jerk. <0% o Use default jerk (default) 0% o Use internal
    /// minimal jerk 100% o Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = 0.0F;
    /// Index of tool 0: Flange (default) 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame 0: WCS (default) 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// [ms] Parameter is used if it is greater than 0 (default): Parameter defines the time for the
    /// movement to reach the target position Velocity input can be ignored Acceleration, Deceleration
    /// and jerk will be ignored Define two consecutive points with identical positions and specified
    /// Time to realize waiting time on spline. Error is sent by the RC, if the time cannot be kept.
    ::srci::TIME MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateSplineParCmd
struct CreateSplineParCmd {
    /// Define the method to calculate the path trajectory for the spline movement
    ::srci::SplineMode Mode = ::srci::SplineMode::DISCRETE_POINTS;
    /// Index of the spline trajectory to be created
    ::srci::SINT SplineID = 0;
    /// Contains all data relevant to the spline trajectory • Cartesian position • Coordinate systems •
    /// Dynamic parameters For more information refer to chapter 5.5.13.3
    ::srci::ARRAY<1, ::srci::RobotLibraryParameter::SPLINE_DATA_MAX, ::srci::SplineData> SplineData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateSplineRecvData
struct CreateSplineRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SplineDataSend
struct SplineDataSend {
    /// Absolute target coordinates in the selected coordinate system (see ToolNo and FrameNo).
    ::srci::RobotCartesianPosition Position;
    /// TCP velocity in % of nominal velocity. • <0% : Use default velocity (default) • 0% : Use
    /// internal minimal velocity • 100% : Use maximal reference velocity • See chapter 5.5.7 Robot
    /// dynamics
    ::srci::UINT VelocityRate = 0;
    /// Acceleration for movement in % of nominal acceleration. • <0% : Use default acceleration
    /// (default) • 0% : Use internal minimal acceleration • 100% : Use maximal reference acceleration •
    /// See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationRate = 0;
    /// Deceleration for movement in % of nominal deceleration. • <0% : Use default deceleration
    /// (default) • 0% : Use internal minimal deceleration • 100% : Use maximal reference deceleration •
    /// See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationRate = 0;
    /// Jerk of the movement in % of nominal jerk. <0% o Use default jerk (default) 0% o Use internal
    /// minimal jerk 100% o Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkRate = 0;
    /// Index of tool 0: Flange (default) 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame 0: WCS (default) 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// [ms] Parameter is used if it is greater than 0 (default): Parameter defines the time for the
    /// movement to reach the target position Velocity input can be ignored Acceleration, Deceleration
    /// and jerk will be ignored Define two consecutive points with identical positions and specified
    /// Time to realize waiting time on spline. Error is sent by the RC, if the time cannot be kept.
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CreateSplineSendData
struct CreateSplineSendData : CmdHeader {
    /// Define the method to calculate the path trajectory for the spline movement
    ::srci::UINT Mode = 0;
    /// Index of the spline trajectory to be created
    ::srci::SINT SplineID = 0;
    /// Contains all data relevant to the spline trajectory • Cartesian position • Coordinate systems •
    /// Dynamic parameters For more information refer to chapter 5.5.13.3
    ::srci::ARRAY<1, ::srci::RobotLibraryParameter::SPLINE_DATA_MAX, ::srci::SplineDataSend> SplineData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DeleteSplineOutCmd
struct DeleteSplineOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DeleteSplineParCmd
struct DeleteSplineParCmd {
    /// Index of the spline trajectory to be deleted
    ::srci::SINT SplineID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DeleteSplineRecvData
struct DeleteSplineRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DeleteSplineSendData
struct DeleteSplineSendData : CmdHeader {
    /// Index of the spline trajectory to be deleted
    ::srci::SINT SplineID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DynamicSplineOutCmd
struct DynamicSplineOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of actual segment of spline trajectory. If not
    /// supported: -1
    ::srci::REAL SegmentProgress = 0.0F;
    /// Number of buffered, consecutive segments of spline trajectory.
    ::srci::INT Buffered = 0;
    /// Number of calculated, consecutive segments of spline trajectory. Already calculated segments can
    /// no longer be modified.
    ::srci::INT Calculated = 0;
    /// Index of the currently active segment of spline data set.
    ::srci::SINT ActiveIndex = 0;
    /// Spline movement has been finished successfully. New SplineData will start a new spline movement.
    ::srci::BOOL TrajectoryCompleted = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DynamicSplineParCmd
struct DynamicSplineParCmd {
    /// Define the method to calculate the path trajectory for the spline movement
    ::srci::SplineMode Mode = ::srci::SplineMode::DISCRETE_POINTS;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities.
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    /// • [0]: default 10 • [1]: default 0
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default): • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC, if the
    /// time cannot be kept.
    ::srci::TIME MoveTime = 0;
    /// Contains all data relevant to the spline trajectory • Cartesian position • Coordinate systems •
    /// Dynamic parameters For more information refer to chapter 5.5.13.3
    ::srci::ARRAY<1, ::srci::RobotLibraryParameter::SPLINE_DATA_MAX, ::srci::SplineData> SplineData;
    /// Starts calculation and spline motion when equal or greater to number of buffered spline
    /// positions
    ::srci::INT StartPosition = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DynamicSplineRecvData
struct DynamicSplineRecvData : RspHeader {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of actual segment of spline trajectory. If not
    /// supported: -1
    ::srci::REAL SegmentProgress = 0.0F;
    /// Number of buffered, consecutive segments of spline trajectory.
    ::srci::INT Buffered = 0;
    /// Number of calculated, consecutive segments of spline trajectory. Already calculated segments can
    /// no longer be modified.
    ::srci::INT Calculated = 0;
    /// Index of the currently active segment of spline data set.
    ::srci::SINT ActiveIndex = 0;
    /// Spline movement has been finished successfully. New SplineData will start a new spline movement.
    ::srci::BOOL TrajectoryCompleted = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// DynamicSplineSendData
struct DynamicSplineSendData : CmdHeader {
    /// Define the method to calculate the path trajectory for the spline movement
    ::srci::UINT Mode = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities.
    ::srci::USINT BlendingMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    /// • [0]: default 10 • [1]: default 0
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter;
    /// Parameter is used if it is greater than 0 (default): • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC, if the
    /// time cannot be kept.
    ::srci::UINT MoveTime = 0;
    /// Starts calculation and spline motion when equal or greater to number of buffered spline
    /// positions
    ::srci::INT StartPosition = 0;
    /// Contains all data relevant to the spline trajectory • Cartesian position • Coordinate systems •
    /// Dynamic parameters For more information refer to chapter 5.5.13.3
    ::srci::ARRAY<1, ::srci::RobotLibraryParameter::SPLINE_DATA_MAX, ::srci::SplineDataSend> SplineData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSplineOutCmd
struct MoveSplineOutCmd {
    /// Index of the currently active segment of spline data set.
    ::srci::SINT ActualIndex = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSplineParCmd
struct MoveSplineParCmd {
    /// Index of the spline data set, on which the spline trajectory is based
    ::srci::SINT SplineID = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities.
    ::srci::BlendingMode BlendingMode = ::srci::BlendingMode::EXACT_STOP;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    /// • [0]: default 10 • [1]: default 0
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter = [] { ::srci::ARRAY<0, 1, ::srci::REAL> v; v[0] = 10.0F; v[1] = 0.0F; return v; }();
    /// Parameter is used if it is greater than 0 (default): • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC, if the
    /// time cannot be kept.
    ::srci::TIME MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSplineRecvData
struct MoveSplineRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSplineSendData
struct MoveSplineSendData : CmdHeader {
    /// Index of the spline data set, on which the spline trajectory is based
    ::srci::SINT SplineID = 0;
    /// Parameter which determines the transition behavior at the end of the movement to be sent to the
    /// next command. The user can choose a transition type between exact stop and different blend
    /// possibilities.
    ::srci::USINT BlendingMode = 0;
    /// Additional parameter for the blending mode, to define i.e. velocity limit (%) or blending radius
    /// • [0]: default 10 • [1]: default 0
    ::srci::ARRAY<0, 1, ::srci::REAL> BlendingParameter;
    /// Parameter is used if it is greater than 0 (default): • Velocity input is ignored • Parameter
    /// defines the time for the movement to reach the target position Error is sent by the RC, if the
    /// time cannot be kept.
    ::srci::UINT MoveTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedOutCmd
struct MoveSuperImposedOutCmd {
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::DINT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedParCmd
struct MoveSuperImposedParCmd {
    /// Additional distance and orientation for superimposed positioning:
    ::srci::RobotCartesianPosition Offset;
    /// Defines type of reference coordinate system of the offset position.
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Value of the maximum velocity difference of the additional motion (not necessary reached). • >
    /// 0% Use specified value. • ≤ 0% Use the velocity defined by the move command that is
    /// superimposed. If no motion is active, use internal minimal velocity. (default) See chapter 5.5.7
    /// Robot dynamics
    ::srci::REAL VelocityDiffRate = 0.0F;
    /// Value of the maximum acceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default acceleration (default) • 0% Use internal minimal acceleration • 100% Use maximal
    /// reference acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationDiffRate = -1.0F;
    /// Value of the maximum deceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default deceleration (default) • 0% Use internal minimal deceleration • 100% Use maximal
    /// reference deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationDiffRate = -1.0F;
    /// Value of the maximum jerk difference of the additional motion (not necessary reached). • <0% Use
    /// default jerk (default) • 0% Use internal minimal jerk • 100% Use maximal reference jerk See
    /// chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkDiffRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default) - Start executing
    /// this function immediately. • >0: Trigger - Start executing when the trigger function with the
    /// identical positive EmitterID is called - Stop executing when the trigger function with the
    /// identical negative EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedRecvData
struct MoveSuperImposedRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedSendData
struct MoveSuperImposedSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of the trigger function that may be triggered: • 0: Immediately (default). - Start executing
    /// THIS function immediately. • >0: Triggero Start executing when the trigger function with the
    /// identical EmitterID is called. For more information see chapter 5.5.12.4.
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Value of the maximum velocity difference of the additional motion (not necessary reached). • >
    /// 0% Use specified value. • ≤ 0% Use the velocity defined by the move command that is
    /// superimposed. If no motion is active, use internal minimal velocity. (default) See chapter 5.5.7
    /// Robot dynamics
    ::srci::UINT VelocityDiffRate = 0;
    /// Value of the maximum acceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default acceleration (default) • 0% Use internal minimal acceleration • 100% Use maximal
    /// reference acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationDiffRate = 0;
    /// Value of the maximum deceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default deceleration (default) • 0% Use internal minimal deceleration • 100% Use maximal
    /// reference deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationDiffRate = 0;
    /// Value of the maximum jerk difference of the additional motion (not necessary reached). • <0% Use
    /// default jerk (default) • 0% Use internal minimal jerk • 100% Use maximal reference jerk See
    /// chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkDiffRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Additional distance and orientation for superimposed positioning:
    ::srci::RobotCartesianPosition Offset;
    /// Defines type of reference coordinate system of the offset position
    ::srci::USINT ReferenceType = 0;
    /// Reserve2
    ::srci::BYTE Reserve2 = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedDynamicOutCmd
struct MoveSuperImposedDynamicOutCmd {
    /// Distance-to-go [mm] of the current job • -1: No valid value because move command is not yet
    /// active (valid values are pending) or not supported by RC • >0: Actual distance between current
    /// and target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// Percentage of already traversed superimposed offset. If not supported : • -1
    ::srci::REAL Progress = 0.0F;
    /// TRUE if the offset for superimposed positioning is reached.
    ::srci::BOOL OffsetReached = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedDynamicParCmd
struct MoveSuperImposedDynamicParCmd {
    /// Additional distance and orientation for superimposed positioning
    ::srci::RobotCartesianPosition Offset;
    /// Defines type of reference coordinate system of the offset position.
    ::srci::ReferenceType ReferenceType = ::srci::ReferenceType::TOOL;
    /// Value of the maximum velocity difference of the additional motion (not necessary reached). • >
    /// 0% Use specified value. • ≤ 0% Use the velocity defined by the move command that is
    /// superimposed. If no motion is active, use internal minimal velocity. (default) See chapter 5.5.7
    /// Robot dynamics
    ::srci::REAL VelocityDiffRate = 0.0F;
    /// Value of the maximum acceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default acceleration (default) • 0% Use internal minimal acceleration • 100% Use maximal
    /// reference acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationDiffRate = -1.0F;
    /// Value of the maximum deceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default deceleration (default) • 0% Use internal minimal deceleration • 100% Use maximal
    /// reference deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationDiffRate = -1.0F;
    /// Value of the maximum jerk difference of the additional motion (not necessary reached). • <0% Use
    /// default jerk (default) • 0% Use internal minimal jerk • 100% Use maximal reference jerk See
    /// chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkDiffRate = -1.0F;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Define the interpolation mode for the superimposed motion
    ::srci::InterpolationMode InterpolationMode = ::srci::InterpolationMode::Linear_interpolation;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedDynamicRecvData
struct MoveSuperImposedDynamicRecvData : RspHeader {
    /// Percentage of already traversed distance of current job. If not supported : • -1
    ::srci::UINT Progress = 0;
    /// Distance-to-go of the current job. • -1: No valid value because move command is not yet active
    /// (valid values are pending) or not supported by RC • >0: Actual distance between current and
    /// target position • 0: Target position reached
    ::srci::REAL RemainingDistance = 0.0F;
    /// TRUE if the offset for superimposed positioning is reached.
    ::srci::BOOL OffsetReached = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MoveSuperImposedDynamicSendData
struct MoveSuperImposedDynamicSendData : CmdHeader {
    /// Value of the maximum velocity difference of the additional motion (not necessary reached). • >
    /// 0% Use specified value. • ≤ 0% Use the velocity defined by the move command that is
    /// superimposed. If no motion is active, use internal minimal velocity. (default) See chapter 5.5.7
    /// Robot dynamics
    ::srci::UINT VelocityDiffRate = 0;
    /// Value of the maximum acceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default acceleration (default) • 0% Use internal minimal acceleration • 100% Use maximal
    /// reference acceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT AccelerationDiffRate = 0;
    /// Value of the maximum deceleration difference of the additional motion (not necessary reached). •
    /// <0% Use default deceleration (default) • 0% Use internal minimal deceleration • 100% Use maximal
    /// reference deceleration See chapter 5.5.7 Robot dynamics
    ::srci::UINT DecelerationDiffRate = 0;
    /// Value of the maximum jerk difference of the additional motion (not necessary reached). • <0% Use
    /// default jerk (default) • 0% Use internal minimal jerk • 100% Use maximal reference jerk See
    /// chapter 5.5.7 Robot dynamics
    ::srci::UINT JerkDiffRate = 0;
    /// Index of tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Reserve X
    ::srci::REAL Reserve_X = 0.0F;
    /// Additional distance and orientation for superimposed positioning
    ::srci::RobotCartesianPosition Offset;
    /// Defines type of reference coordinate system of the offset position.
    ::srci::USINT ReferenceType = 0;
    /// Define the interpolation mode for the superimposed motion
    ::srci::USINT InterpolationMode = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReactAtTriggerOutCmd
struct ReactAtTriggerOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReactAtTriggerParCmd
struct ReactAtTriggerParCmd {
    /// Defines RC’s and robot’s behavior when the"Action" is executed.
    ::srci::TriggerReactionMode ReactionMode = ::srci::TriggerReactionMode::NO_REACTION;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReactAtTriggerRecvData
struct ReactAtTriggerRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReactAtTriggerSendData
struct ReactAtTriggerSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Defines RC’s and robot’s behavior when the"Action" is executed.
    ::srci::TriggerReactionMode ReactionMode = ::srci::TriggerReactionMode::NO_REACTION;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerErrorOutCmd
struct SetTriggerErrorOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the trigger function when the function is called by user. For more
    /// information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerErrorParCmd
struct SetTriggerErrorParCmd {
    /// Defines error origin through which the associated Action will be triggered
    ::srci::ErrorTriggerMode Mode = ::srci::ErrorTriggerMode::ANY_COMMAND;
    /// Defines message codes through which the associated Action will be triggered (relates to Mode 6
    /// and 7)
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::MESSAGE_CODES_MAX, ::srci::DWORD> MessageCodes;
    /// Defines if parametrization messages are included (relates to Mode 0 to 5) • FALSE (default): Do
    /// not include incorrect parametrization • TRUE: Include incorrect parametrization
    ::srci::BOOL IncludeParameterValidation = false;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// ID of the Action function that will be executed when the trigger condition is met • >0: Start
    /// Action - Start executing the Action function with the identical ListenerID. • <0: Stop Action -
    /// Stop executing the Action function with the identical ListenerID. • 0: Undefined (default) - If
    /// no EmitterID is defined, the function returns an error message For more information see chapter
    /// 5.5.12.4
    ::srci::SINT EmitterID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerErrorRecvData
struct SetTriggerErrorRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerErrorSendData
struct SetTriggerErrorSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Defines error origin through which the associated Action will be triggered
    ::srci::SINT Mode = 0;
    /// Defines if parametrization messages are included (relates to Mode 0 to 5) • FALSE (default): Do
    /// not include incorrect parametrization • TRUE: Include incorrect parametrization
    ::srci::BOOL IncludeParameterValidation = false;
    /// Defines message codes through which the associated Action will be triggered (relates to Mode 6
    /// and 7)
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::MESSAGE_CODES_MAX, ::srci::DWORD> MessageCodes;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerLimitOutCmd
struct SetTriggerLimitOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the trigger function when the function is called by user. For more
    /// information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
    /// Actual values of the monitored data (spec output Data)
    ::srci::ARRAY<0, 11, ::srci::REAL> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerLimitParCmd
struct SetTriggerLimitParCmd {
    /// Specifies the trigger event by exceeding of the following limit values (one of the following
    /// options must be supported)
    ::srci::TriggerModeLimit TriggerMode = ::srci::TriggerModeLimit::INVALID;
    /// Determines whether the start condition is evaluated or not. • FALSE: Start condition is not
    /// evaluated (default). • TRUE: Start condition is evaluated
    ::srci::BOOL EvaluateStartCondition = false;
    /// If the tolerance limits for the respective actual data values from the RC are exceeded, the
    /// Action function that will be executed. For "TriggerMode" 1, 2 and 4 the tolerance limits must be
    /// entered as follows: • [0..5]: relates to axes 1 to 6 • [6..11]: relates to external axes 1 to 6.
    /// For "TriggerMode" 3 the tolerance limits must be entered as follows: • [0]: Following Error in
    /// mm. • [1..11]: Undefined and not relevant. For all array entries default: 999999
    ::srci::ARRAY<0, 11, ::srci::REAL> Data_1 = [] { ::srci::ARRAY<0, 11, ::srci::REAL> v; v[0] = 999999.0F; v[1] = 999999.0F; v[2] = 999999.0F; v[3] = 999999.0F; v[4] = 999999.0F; v[5] = 999999.0F; v[6] = 999999.0F; v[7] = 999999.0F; v[8] = 999999.0F; v[9] = 999999.0F; v[10] = 999999.0F; v[11] = 999999.0F; return v; }();
    /// If the respective actual data values from the RC are under the defined limit, the Action
    /// function will be stopped. For "TriggerMode" 1, 2 and 4 the tolerance limits must be entered as
    /// follows: • [0..5]: relates to axes 1 to 6. • [6..11]: relates to external axes 1 to 6. For
    /// "TriggerMode" 3 the tolerance limits must be entered as follows: • [0]: Following Error in mm. •
    /// [1..11]: Undefined and not relevant. For all array entries default: 999999
    ::srci::ARRAY<0, 11, ::srci::REAL> Data_2 = [] { ::srci::ARRAY<0, 11, ::srci::REAL> v; v[0] = 999999.0F; v[1] = 999999.0F; v[2] = 999999.0F; v[3] = 999999.0F; v[4] = 999999.0F; v[5] = 999999.0F; v[6] = 999999.0F; v[7] = 999999.0F; v[8] = 999999.0F; v[9] = 999999.0F; v[10] = 999999.0F; v[11] = 999999.0F; return v; }();
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// ID of the Action function that will be executed when the trigger condition is met • >0: Start
    /// Action - Start executing the Action function with the identical ListenerID. • <0: Stop Action -
    /// Stop executing the Action function with the identical ListenerID. • 0: Undefined (default) - If
    /// no EmitterID is defined, the function returns an error message For more information see chapter
    /// 5.5.12.4
    ::srci::SINT EmitterID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerLimitRecvData
struct SetTriggerLimitRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// The respective actual data values from the RC that depend on "TriggerMode".
    ::srci::ARRAY<0, 11, ::srci::REAL> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerLimitSendData
struct SetTriggerLimitSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// If the tolerance limits for the respective actual data values from the RC are exceeded, the
    /// Action function that will be executed. For "TriggerMode" 1, 2 and 4 the tolerance limits must be
    /// entered as follows: • [0..5]: relates to axes 1 to 6 • [6..11]: relates to external axes 1 to 6.
    /// For "TriggerMode" 3 the tolerance limits must be entered as follows: • [0]: Following Error in
    /// mm. • [1..11]: Undefined and not relevant. For all array entries default: 999999
    ::srci::ARRAY<0, 11, ::srci::REAL> Data_1;
    /// If the respective actual data values from the RC are under the defined limit, the Action
    /// function will be stopped. For "TriggerMode" 1, 2 and 4 the tolerance limits must be entered as
    /// follows: • [0..5]: relates to axes 1 to 6. • [6..11]: relates to external axes 1 to 6. For
    /// "TriggerMode" 3 the tolerance limits must be entered as follows: • [0]: Following Error in mm. •
    /// [1..11]: Undefined and not relevant. For all array entries default: 999999
    ::srci::ARRAY<0, 11, ::srci::REAL> Data_2;
    /// Specifies the trigger event by exceeding of the following limit values (one of the following
    /// options must be supported)
    ::srci::SINT TriggerMode = 0;
    /// Determines whether the start condition is evaluated or not. • FALSE: Start condition is not
    /// evaluated (default). • TRUE: Start condition is evaluated
    ::srci::BOOL EvaluateStartCondition = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerMotionOutCmd
struct SetTriggerMotionOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the trigger function when the function is called by user. For more
    /// information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerMotionParCmd
struct SetTriggerMotionParCmd {
    /// Defines the trigger condition on which the related Action function will be started:
    ::srci::TriggerCondition TriggerMode_1 = ::srci::TriggerCondition::UNDEFINED;
    /// This parameter depends on the input parameter "TriggerMode_1": • 1: Distance value of trajectory
    /// in %. • 2: Distance value of trajectory in mm. • 3: TCP velocity value of reference velocity in
    /// % • 4: TCP velocity value of reference velocity in mm. • 5: Time in ms The value of the
    /// parameter must be positive
    ::srci::REAL TriggerParameter_1 = 0.0F;
    /// Defines the trigger condition on which the related Action function will be started:
    ::srci::TriggerCondition TriggerMode_2 = ::srci::TriggerCondition::UNDEFINED;
    /// This parameter depends on the input parameter "TriggerMode_1": • 1: Distance value of trajectory
    /// in %. • 2: Distance value of trajectory in mm. • 3: TCP velocity value of reference velocity in
    /// % • 4: TCP velocity value of reference velocity in mm. • 5: Time in ms The value of the
    /// parameter must be positive
    ::srci::REAL TriggerParameter_2 = 0.0F;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// ID of the Action function that will be executed when the trigger condition is met • >0: Start
    /// Action - Start executing the Action function with the identical ListenerID. • <0: Stop Action -
    /// Stop executing the Action function with the identical ListenerID. • 0: Undefined (default) - If
    /// no EmitterID is defined, the function returns an error message For more information see chapter
    /// 5.5.12.4
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerMotionRecvData
struct SetTriggerMotionRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerMotionSendData
struct SetTriggerMotionSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// If the tolerance limits for the respective actual data values from the RC are exceeded, the
    /// Action function that will be executed. For "TriggerMode" 1, 2 and 4 the tolerance limits must be
    /// entered as follows: • [0..5]: relates to axes 1 to 6 • [6..11]: relates to external axes 1 to 6.
    /// For "TriggerMode" 3 the tolerance limits must be entered as follows: • [0]: Following Error in
    /// mm. • [1..11]: Undefined and not relevant. For all array entries default: 999999 Defines the
    /// trigger condition on which the related Action function will be started:
    ::srci::SINT TriggerMode_1 = 0;
    /// Defines the trigger condition on which the related Action function will be started:
    ::srci::SINT TriggerMode_2 = 0;
    /// This parameter depends on the input parameter "TriggerMode_1": • 1: Distance value of trajectory
    /// in %. • 2: Distance value of trajectory in mm. • 3: TCP velocity value of reference velocity in
    /// % • 4: TCP velocity value of reference velocity in mm. • 5: Time in ms The value of the
    /// parameter must be positive
    ::srci::REAL TriggerParameter_1 = 0.0F;
    /// This parameter depends on the input parameter "TriggerMode_1": • 1: Distance value of trajectory
    /// in %. • 2: Distance value of trajectory in mm. • 3: TCP velocity value of reference velocity in
    /// % • 4: TCP velocity value of reference velocity in mm. • 5: Time in ms The value of the
    /// parameter must be positive
    ::srci::REAL TriggerParameter_2 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerRegisterOutCmd
struct SetTriggerRegisterOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the trigger function when the function is called by user. For more
    /// information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerRegisterParCmd
struct SetTriggerRegisterParCmd {
    /// Specifies the trigger event according to Table 6-596. For more information about registers on
    /// the RC see chapters 6.4.4 and 6.4.5.
    ::srci::TriggerModeIo TriggerMode = ::srci::TriggerModeIo::INVALID;
    /// Determines whether the start condition is evaluated or not. • FALSE: Start condition is not
    /// evaluated (default). • TRUE: Start condition is evaluated.
    ::srci::BOOL EvaluateStartCondition = false;
    /// Depending on "TriggerMode": • Digital (refers to "TriggerMode" 10-13, 20-23): Specifies the
    /// desired byte address of the input or output signal that shall be read. • Analog/Integer/Real
    /// (refers to "TriggerMode" 30-37, 40-47, 50-57, 60- 67): Specifies the target values that shall be
    /// read. For more information about registers refer to Figure 6-206.
    ::srci::USINT Index = 0;
    /// Depending on "TriggerMode": • Digital (refers to TriggerMode 10-13,20-23): Specifies the desired
    /// bit address of the input or output signal that shall be read. • Analog/Integer/Real (refers to
    /// TriggerMode 30-37, 40-47, 50-57, 60- 67): Not relevant and deactivated for user input. For more
    /// information about registers refer to Figure 6-206
    ::srci::USINT BitIndex = 0;
    /// Reference integer value, for triggering the Action function with the EmitterID. • Relates to
    /// "TriggerMode" 50-57
    ::srci::ARRAY<1, 2, ::srci::INT> IntValue;
    /// Reference real value, analog input or output value, for triggering the Action function with the
    /// EmitterID. • Relates to "TriggerMode" 30-37, 40-47,60-67
    ::srci::ARRAY<1, 2, ::srci::REAL> RealValue;
    /// ID of associated trigger function: • 0: Immediately (default). - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// ID of the Action function that will be executed when the trigger condition is met • >0: Start
    /// Action - Start executing the Action function with the identical ListenerID. • <0: Stop Action -
    /// Stop executing the Action function with the identical ListenerID. • 0: Undefined (default) - If
    /// no EmitterID is defined, the function returns an error message For more information see chapter
    /// 5.5.12.4
    ::srci::SINT EmitterID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerRegisterRecvData
struct SetTriggerRegisterRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerRegisterSendData
struct SetTriggerRegisterSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Reference integer value, for triggering the Action function with the EmitterID. • Relates to
    /// "TriggerMode" 50-57
    ::srci::ARRAY<1, 2, ::srci::INT> IntValue;
    /// Reference real value, analog input or output value, for triggering the Action function with the
    /// EmitterID. • Relates to "TriggerMode" 30-37, 40-47,60-67
    ::srci::ARRAY<1, 2, ::srci::REAL> RealValue;
    /// Specifies the trigger event according to Table 6-596. For more information about registers on
    /// the RC see chapters 6.4.4 and 6.4.5.
    ::srci::SINT TriggerMode = 0;
    /// Depending on "TriggerMode": • Digital (refers to "TriggerMode" 10-13, 20-23): Specifies the
    /// desired byte address of the input or output signal that shall be read. • Analog/Integer/Real
    /// (refers to "TriggerMode" 30-37, 40-47, 50-57, 60- 67): Specifies the target values that shall be
    /// read. For more information about registers refer to Figure 6-206.
    ::srci::USINT Index = 0;
    /// Depending on "TriggerMode": • Digital (refers to TriggerMode 10-13,20-23): Specifies the desired
    /// bit address of the input or output signal that shall be read. • Analog/Integer/Real (refers to
    /// TriggerMode 30-37, 40-47, 50-57, 60- 67): Not relevant and deactivated for user input. For more
    /// information about registers refer to Figure 6-206
    ::srci::USINT BitIndex = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerUserOutCmd
struct SetTriggerUserOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Unique system-generated ID of the trigger function when the function is called by user. For more
    /// information see chapter 5.5.12.4.
    ::srci::DINT FollowID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerUserParCmd
struct SetTriggerUserParCmd {
    /// ID of the Action function that will be executed when the trigger condition is met • >0: Start
    /// Action - Start executing the Action function with the identical ListenerID. • <0: Stop Action -
    /// Stop executing the Action function with the identical ListenerID. • 0: Undefined (default) - If
    /// no EmitterID is defined, the function returns an error message For more information see chapter
    /// 5.5.12.4
    ::srci::SINT EmitterID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerUserRecvData
struct SetTriggerUserRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SetTriggerUserSendData
struct SetTriggerUserSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Reference integer value, for triggering the Action function with the EmitterID. • Relates to
    /// "TriggerMode" 50-57
    ::srci::ARRAY<1, 2, ::srci::INT> IntValue;
    /// Reference real value, analog input or output value, for triggering the Action function with the
    /// EmitterID. • Relates to "TriggerMode" 30-37, 40-47,60-67
    ::srci::ARRAY<1, 2, ::srci::REAL> RealValue;
    /// Specifies the trigger event according to Table 6-596. For more information about registers on
    /// the RC see chapters 6.4.4 and 6.4.5.
    ::srci::SINT TriggerMode = 0;
    /// Depending on "TriggerMode": • Digital (refers to "TriggerMode" 10-13, 20-23): Specifies the
    /// desired byte address of the input or output signal that shall be read. • Analog/Integer/Real
    /// (refers to "TriggerMode" 30-37, 40-47, 50-57, 60- 67): Specifies the target values that shall be
    /// read. For more information about registers refer to Figure 6-206.
    ::srci::USINT Index = 0;
    /// Depending on "TriggerMode": • Digital (refers to TriggerMode 10-13,20-23): Specifies the desired
    /// bit address of the input or output signal that shall be read. • Analog/Integer/Real (refers to
    /// TriggerMode 30-37, 40-47, 50-57, 60- 67): Not relevant and deactivated for user input. For more
    /// information about registers refer to Figure 6-206
    ::srci::USINT BitIndex = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitForTriggerOutCmd
struct WaitForTriggerOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitForTriggerParCmd
struct WaitForTriggerParCmd {
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Defines the time at which the trigger can be reacted to • 0: Conditional - Trigger signal
    /// accepted as soon as the function is BUFFERED • 1: Absolute - Trigger signal accepted as soon as
    /// the function is ACTIVE
    ::srci::BOOL ConditionalWait = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitForTriggerRecvData
struct WaitForTriggerRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitForTriggerSendData
struct WaitForTriggerSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: Immediately (default) - Start executing this function
    /// immediately. • >0: Trigger - Start executing, when the trigger function with the identical
    /// EmitterID is triggered. Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Defines the time at which the trigger can be reacted to • 0: Conditional - Trigger signal
    /// accepted as soon as the function is BUFFERED • 1: Absolute - Trigger signal accepted as soon as
    /// the function is ACTIVE
    ::srci::BOOL ConditionalWait = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitTimeOutCmd
struct WaitTimeOutCmd {
    /// Current value of time [ms] that has elapsed since processing of the command has started.
    ::srci::UDINT ElapsedTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitTimeParCmd
struct WaitTimeParCmd {
    /// Duration [ms] of the waiting time. The value of the parameter must be positive
    ::srci::UDINT WaitTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitTimeRecvData
struct WaitTimeRecvData : RspHeader {
    /// Current value of time [ms] that has elapsed since processing of the command has started.
    ::srci::UDINT ElapsedTime = 0;
    /// Reserve
    ::srci::BYTE Reserve1 = 0;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Reserve
    ::srci::BYTE Reserve3 = 0;
    /// Reserve
    ::srci::BYTE Reserve4 = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WaitTimeSendData
struct WaitTimeSendData : CmdHeader {
    /// Duration [ms] of the waiting time. The value of the parameter must be positive
    ::srci::UDINT WaitTime = 0;
    /// Reserve
    ::srci::BYTE Reserve1 = 0;
    /// Reserve
    ::srci::BYTE Reserve2 = 0;
    /// Reserve
    ::srci::BYTE Reserve3 = 0;
    /// Reserve
    ::srci::BYTE Reserve4 = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateWorkAreaOutCmd
struct ActivateWorkAreaOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateWorkAreaParCmd
struct ActivateWorkAreaParCmd {
    /// Index of the robot work area to be activated • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
    /// Set to activate work area defined by Index. Reset to deactivate work area defined by Index.
    ::srci::BOOL ActivateArea = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateWorkAreaRecvData
struct ActivateWorkAreaRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ActivateWorkAreaSendData
struct ActivateWorkAreaSendData : CmdHeader {
    /// Index of the robot work area to be activated • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
    /// Set to activate work area defined by Index. Reset to deactivate work area defined by Index.
    ::srci::BOOL ActivateArea = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MonitorWorkAreaOutCmd
struct MonitorWorkAreaOutCmd {
    /// Bits return TRUE when work area defined by Index is active
    ::srci::WORD ActivationState = 0;
    /// Bits return TRUE when violation is reported.
    ::srci::WORD MonitoringState = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MonitorWorkAreaParCmd
struct MonitorWorkAreaParCmd {
    /// Index of robot work area to be monitored • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MonitorWorkAreaRecvData
struct MonitorWorkAreaRecvData : RspHeader {
    /// Bits return TRUE when work area defined by Index is active
    ::srci::WORD ActivationState = 0;
    /// Bits return TRUE when violation is reported.
    ::srci::WORD MonitoringState = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// MonitorWorkAreaSendData
struct MonitorWorkAreaSendData : CmdHeader {
    /// Set TRUE to activate monitoring of work areas
    ::srci::BOOL Enable = false;
    /// Index of robot work area to be monitored • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotWorkAreaDataLimitCartesian
struct RobotWorkAreaDataLimitCartesian {
    /// Relates to AreaType Box, Cylinder and Sphere. Distance in negative Direction - Default 0
    ::srci::REAL LowerLimit = 0.0F;
    /// Relates to AreaType Box, Cylinder and Sphere. Distance in positive Direction - Default 0
    ::srci::REAL UpperLimit = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotWorkAreaDataLimitJoint
struct RobotWorkAreaDataLimitJoint {
    /// Relates to AreaType Axes. Negative work area limit for Joint • 0 (default) : No work area
    /// restriction of joint if lower and upper limit are set to 0 • 16#FFFF_FFFF: No lower work area
    /// restrictions for Joint
    ::srci::REAL LowerLimit = 0.0F;
    /// Relates to AreaType Axes. positive work area limit for Joint • 0 (default) : No work area
    /// restriction of joint if lower and upper limit of are set to 0 • 16#FFFF_FFFF: No lower work area
    /// restrictions for Joint
    ::srci::REAL UpperLimit = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotWorkAreaData
struct RobotWorkAreaData {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Defines type of work area
    ::srci::AreaType AreaType = ::srci::AreaType::BOX;
    /// Defines violation condition • FALSE (default) : Robot must not leave defined area • TRUE : Robot
    /// must not enter defined area
    ::srci::BOOL AreaMode = false;
    /// Defines RC’s and robot’s behavior when robot violates work area
    ::srci::WorkAreaReactionMode ReactionMode = ::srci::WorkAreaReactionMode::NO_REACTION;
    /// Specifies whether an active work area can be edited by function WriteWorkArea TRUE :
    /// Modification of active work area possible FALSE (default) : Modification of active work areas
    /// not possible
    ::srci::BOOL ActiveModification = false;
    /// Relates to AreaType Box, Cylinder and Sphere.
    ::srci::DefinitionMode DefinitionMode = ::srci::DefinitionMode::Center;
    /// Relates to AreaType Box, Cylinder and Sphere. Index of reference frame • 0: WCS (default) •
    /// 1..254: User frames
    ::srci::USINT FrameNo = 0;
    /// Relates to AreaType Box, Cylinder and Sphere. X-value of reference point in specified frame -
    /// Default: 0
    ::srci::REAL ZeroPointX = 0.0F;
    /// Relates to AreaType Box, Cylinder and Sphere. Y-value of reference point in specified frame -
    /// Default: 0
    ::srci::REAL ZeroPointY = 0.0F;
    /// Relates to AreaType Box, Cylinder and Sphere. Z-value of reference point in specified frame -
    /// Default: 0
    ::srci::REAL ZeroPointZ = 0.0F;
    /// Limit for cartesian X
    ::srci::RobotWorkAreaDataLimitCartesian X;
    /// Limit for cartesian Y
    ::srci::RobotWorkAreaDataLimitCartesian Y;
    /// Limit for cartesian Z
    ::srci::RobotWorkAreaDataLimitCartesian Z;
    /// Relates to AreaType Sphere. Radius of cylinder or sphere - Default 0
    ::srci::REAL Radius = 0.0F;
    /// Limits for Joint J1
    ::srci::RobotWorkAreaDataLimitJoint J1Limit;
    /// Limits for Joint J2
    ::srci::RobotWorkAreaDataLimitJoint J2Limit;
    /// Limits for Joint J3
    ::srci::RobotWorkAreaDataLimitJoint J3Limit;
    /// Limits for Joint J4
    ::srci::RobotWorkAreaDataLimitJoint J4Limit;
    /// Limits for Joint J5
    ::srci::RobotWorkAreaDataLimitJoint J5Limit;
    /// Limits for Joint J6
    ::srci::RobotWorkAreaDataLimitJoint J6Limit;
    /// Limits for Joint E1
    ::srci::RobotWorkAreaDataLimitJoint E1Limit;
    /// Limits for Joint E2
    ::srci::RobotWorkAreaDataLimitJoint E2Limit;
    /// Limits for Joint E3
    ::srci::RobotWorkAreaDataLimitJoint E3Limit;
    /// Limits for Joint E4
    ::srci::RobotWorkAreaDataLimitJoint E4Limit;
    /// Limits for Joint E5
    ::srci::RobotWorkAreaDataLimitJoint E5Limit;
    /// Limits for Joint E6
    ::srci::RobotWorkAreaDataLimitJoint E6Limit;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadWorkAreaOutCmd
struct ReadWorkAreaOutCmd {
    /// Index of the robot work area
    ::srci::USINT WorkAreaNoReturn = 0;
    /// Data specific to the work area requested by Index.
    ::srci::RobotWorkAreaData WorkAreaData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadWorkAreaParCmd
struct ReadWorkAreaParCmd {
    /// Index of the robot work area • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadWorkAreaRecvData
struct ReadWorkAreaRecvData : RspHeader {
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Index of the robot work area
    ::srci::USINT WorkAreaNoReturn = 0;
    /// Data specific to the work area requested by Index.
    ::srci::RobotWorkAreaData WorkAreaData;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ReadWorkAreaSendData
struct ReadWorkAreaSendData : CmdHeader {
    /// Index of the robot work area • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteWorkAreaOutCmd
struct WriteWorkAreaOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteWorkAreaParCmd
struct WriteWorkAreaParCmd {
    /// Index of the robot work area • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
    /// Data specific to the work area requested by Index.
    ::srci::RobotWorkAreaData WorkAreaData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteWorkAreaRecvData
struct WriteWorkAreaRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteWorkAreaSendData
struct WriteWorkAreaSendData : CmdHeader {
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Index of the robot work area • 0 (default)..254
    ::srci::USINT WorkAreaNo = 0;
    /// Data specific to the work area requested by Index.
    ::srci::RobotWorkAreaData WorkAreaData;
    /// The status bit "DataChanged" represents the modification state
    ::srci::BOOL DataChanged = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteAnalogOutputOutCmd
struct WriteAnalogOutputOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteAnalogOutputParCmd
struct WriteAnalogOutputParCmd {
    /// Number of the analog input 1..32
    ::srci::USINT Index = 0;
    /// Value of analog output
    ::srci::REAL Value = 0.0F;
    /// Unit of set Value:
    ::srci::UnitType Unit = ::srci::UnitType::VOLT;
    /// Set TRUE to prioritize the execution of this command in the defined target sequence.
    ::srci::BOOL HighPriority = false;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteAnalogOutputRecvData
struct WriteAnalogOutputRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteAnalogOutputSendData
struct WriteAnalogOutputSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Number of the analog input 1..32
    ::srci::USINT Index = 0;
    /// Unit of set Value:
    ::srci::USINT Unit = 0;
    /// Value of analog output
    ::srci::REAL Value = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteDigitalOutputsOutCmd
struct WriteDigitalOutputsOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteDigitalOutputsParCmd
struct WriteDigitalOutputsParCmd {
    /// Specifies the desired byte addresses that shall be read
    ::srci::ARRAY<0, 4, ::srci::USINT> Index;
    /// Specifies which outputs may be written
    ::srci::ARRAY<0, 4, ::srci::BYTE> OutputBitmask;
    /// Array value of Digital Output
    ::srci::ARRAY<0, 4, ::srci::BYTE> Values;
    /// Set TRUE to prioritize the execution of this command in the defined target sequence.
    ::srci::BOOL HighPriority = false;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteDigitalOutputsRecvData
struct WriteDigitalOutputsRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteDigitalOutputsSendData
struct WriteDigitalOutputsSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Specifies the desired byte addresses that shall be read
    ::srci::ARRAY<0, 4, ::srci::USINT> Index;
    /// Specifies which outputs may be written
    ::srci::ARRAY<0, 4, ::srci::BYTE> OutputBitmask;
    /// Array value of Digital Output
    ::srci::ARRAY<0, 4, ::srci::BYTE> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteFrameDataOutCmd
struct WriteFrameDataOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteFrameDataParCmd
struct WriteFrameDataParCmd {
    /// Frame index M • 0: WCS (default) O • 1..254: UCS (User frames)
    ::srci::USINT FrameNo = 0;
    /// Frame data (see chapter 5.5.6.2)
    ::srci::FrameData FrameData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteFrameDataRecvData
struct WriteFrameDataRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteFrameDataSendData
struct WriteFrameDataSendData : CmdHeader {
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Frame data (see chapter 5.5.6.2)
    ::srci::FrameData FrameData;
    /// Frame index M • 0: WCS (default) O • 1..254: UCS (User frames)
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteIntegersOutCmd
struct WriteIntegersOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteIntegersParCmd
struct WriteIntegersParCmd {
    /// Specifies the desired target values that shall be written
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
    /// Array value of integers
    ::srci::ARRAY<0, 6, ::srci::INT> Values;
    /// Set TRUE to prioritize the execution of this command in the defined target sequence.
    ::srci::BOOL HighPriority = false;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteIntegersRecvData
struct WriteIntegersRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteIntegersSendData
struct WriteIntegersSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Specifies the desired target values that shall be written
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
    /// Array value of integers
    ::srci::ARRAY<0, 6, ::srci::INT> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteLoadDataOutCmd
struct WriteLoadDataOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteLoadDataParCmd
struct WriteLoadDataParCmd {
    /// Specifies the desired target values that shall be written Load index • 0: (default) - Not
    /// possible to write • 1..254: Load data
    ::srci::USINT LoadNo = 0;
    /// Load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteLoadDataRecvData
struct WriteLoadDataRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteLoadDataSendData
struct WriteLoadDataSendData : CmdHeader {
    /// Specifies the desired target values that shall be written Load index • 0: (default) - Not
    /// possible to write • 1..254: Load data
    ::srci::USINT LoadNo = 0;
    /// Load data (see chapter 5.5.6.4)
    ::srci::LoadData LoadData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRealsOutCmd
struct WriteRealsOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4.
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRealsParCmd
struct WriteRealsParCmd {
    /// Specifies the desired target values that shall be written
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
    /// Array value of reas
    ::srci::ARRAY<0, 6, ::srci::REAL> Values;
    /// Set TRUE to prioritize the execution of this command in the defined target sequence.
    ::srci::BOOL HighPriority = false;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRealsRecvData
struct WriteRealsRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRealsSendData
struct WriteRealsSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Specifies the desired target values that shall be written
    ::srci::ARRAY<0, 6, ::srci::USINT> Index;
    /// Array value of reas
    ::srci::ARRAY<0, 6, ::srci::REAL> Values;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotDefaultDynamicsOutCmd
struct WriteRobotDefaultDynamicsOutCmd {
    /// Commanded dynamics values according to Table 6-165.
    ::srci::DefaultDynamics DefaultDynamicValues;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotDefaultDynamicsParCmd
struct WriteRobotDefaultDynamicsParCmd {
    /// Default dynamics values according to Table 6-165.
    ::srci::DefaultDynamics DynamicValues = [] { ::srci::DefaultDynamics v; v.VelocityRate = -1.0F; v.AccelerationRate = -1.0F; v.DecelerationRate = -1.0F; v.JerkRate = -1.0F; return v; }();
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotDefaultDynamicsRecvData
struct WriteRobotDefaultDynamicsRecvData : RspHeader {
    /// Maximum velocity for the axes. Range [%]: • <0% : Use default velocity given by the user • 0% :
    /// Use internal minimal velocity • 100% : Use the entire reference velocity, given by the user
    ::srci::UINT VelocityRate = 0;
    /// Maximum acceleration. Range [%]: • <0% : Use default acceleration given by the user • 0% : Use
    /// internal minimal acceleration • 100% : Use the entire reference acceleration, given by the user
    ::srci::UINT AccelerationRate = 0;
    /// Maximum deceleration. Range [%] : • <0% : Use default deceleration given by the user • 0% : Use
    /// internal minimal deceleration • 100% : Use the entire reference deceleration, given by the user
    ::srci::UINT DecelerationRate = 0;
    /// Maximum jerk Range [%] : • <0% : Use default jerk given by the user • 0% : Use internal minimal
    /// jerk • 100% : Use the entire reference jerk, given by the user (Trapezoidal if possible)
    ::srci::UINT JerkRate = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotDefaultDynamicsSendData
struct WriteRobotDefaultDynamicsSendData : CmdHeader {
    /// Timestamp
    ::srci::IEC_TIMESTAMP Timestamp;
    /// Maximum velocity for the axes. Range [%]: • <0% : Use default velocity given by the user • 0% :
    /// Use internal minimal velocity • 100% : Use the entire reference velocity, given by the user
    ::srci::UINT VelocityRate = 0;
    /// Maximum acceleration. Range [%]: • <0% : Use default acceleration given by the user • 0% : Use
    /// internal minimal acceleration • 100% : Use the entire reference acceleration, given by the user
    ::srci::UINT AccelerationRate = 0;
    /// Maximum deceleration. Range [%] : • <0% : Use default deceleration given by the user • 0% : Use
    /// internal minimal deceleration • 100% : Use the entire reference deceleration, given by the user
    ::srci::UINT DecelerationRate = 0;
    /// Maximum jerk Range [%] : • <0% : Use default jerk given by the user • 0% : Use internal minimal
    /// jerk • 100% : Use the entire reference jerk, given by the user (Trapezoidal if possible)
    ::srci::UINT JerkRate = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotReferenceDynamicsOutCmd
struct WriteRobotReferenceDynamicsOutCmd {
    /// Commanded reference dynamics values according to Table 6-158
    ::srci::ReferenceDynamics ReferenceDynamicValues;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotReferenceDynamicsParCmd
struct WriteRobotReferenceDynamicsParCmd {
    /// Reference dynamics values according TO Table 6-158.
    ::srci::ReferenceDynamics DynamicValues = [] { ::srci::ReferenceDynamics v; v.VelocityReference = -1.0F; v.AccelerationReference = -1.0F; v.DecelerationReference = -1.0F; v.JerkReference = -1.0F; return v; }();
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotReferenceDynamicsRecvData
struct WriteRobotReferenceDynamicsRecvData : RspHeader {
    /// Commanded reference dynamics values according to Table 6-158
    ::srci::ReferenceDynamics ReferenceDynamicValues;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotReferenceDynamicsSendData
struct WriteRobotReferenceDynamicsSendData : CmdHeader {
    ::srci::ReferenceDynamics DynamicValues;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotSWLimitsOutCmd
struct WriteRobotSWLimitsOutCmd {
    /// TRUE, when Software limits were overwritten but not activated on RC until a restart of the RC
    ::srci::BOOL RestartRequested = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotSWLimitsParCmd
struct WriteRobotSWLimitsParCmd {
    /// Limits for joints and external axes according to Table 6-204.
    ::srci::SWLimits LimitValues;
    /// Reset limits to RC specific factory settings
    ::srci::BOOL ResetToFactoryDefaults = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotSWLimitsRecvData
struct WriteRobotSWLimitsRecvData : RspHeader {
    /// TRUE, when Software limits were overwritten but not activated on RC until a restart of the RC
    ::srci::BOOL RestartRequested = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteRobotSWLimitsSendData
struct WriteRobotSWLimitsSendData : CmdHeader {
    /// Limits for joints and external axes according to Table 6-204.
    ::srci::SWLimits LimitValues;
    /// Reset limits to RC specific factory settings
    ::srci::BOOL ResetToFactoryDefaults = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteSystemVariableOutCmd
struct WriteSystemVariableOutCmd {
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger function with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// Relates to ListenerID >0 Number of successful trigger -based command invocations For more
    /// information refer to chapter 5.5.12.4.
    ::srci::USINT InvocationCounter = 0;
    /// TRUE, when Software limits were overwritten but not activated on RC until a restart of the RC
    ::srci::BOOL RestartRequested = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteSystemVariableParCmd
struct WriteSystemVariableParCmd {
    /// Defines the parameter list which should be used: • FALSE: Standardized parameter list (default):
    /// - Read parameters on the RC based on a standardized parameter list • TRUE: Manufacturer specific
    /// parameter list: - Read parameters on the RC based on robot manufacturers-specific parameter
    /// lists
    ::srci::BOOL RCParameter = false;
    /// Requested parameter ID in selected parameter list. • 0: undefined (default) • 1..65 535:
    /// Parameter ID
    ::srci::ARRAY<0, 7, ::srci::UINT> ParameterID;
    /// ID of the requested sub parameter in selected parameter list. • 0: ID 0 (default) (relates only
    /// to parameters without sub parameters) • 1..255: Indices 1 to 255 (relates only to parameters
    /// with sub parameters)
    ::srci::ARRAY<0, 7, ::srci::USINT> SubParameterID;
    /// Parameter data type as specified in Table 6-643.
    ::srci::ARRAY<0, 7, ::srci::DataType> DataType = [] { ::srci::ARRAY<0, 7, ::srci::DataType> v; v.fill(::srci::DataType::TYPE_BOOL); return v; }();
    /// Parameter data addressed by input values of ParameterID[0] and SubParameterID[0]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_0;
    /// Parameter data addressed by input values of ParameterID[1] and SubParameterID[1]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_1;
    /// Parameter data addressed by input values of ParameterID[2] and SubParameterID[2]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_2;
    /// Parameter data addressed by input values of ParameterID[3] and SubParameterID[3]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_3;
    /// Parameter data addressed by input values of ParameterID[4] and SubParameterID[4]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_4;
    /// Parameter data addressed by input values of ParameterID[5] and SubParameterID[5]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_5;
    /// Parameter data addressed by input values of ParameterID[6] and SubParameterID[6]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_6;
    /// Parameter data addressed by input values of ParameterID[7] and SubParameterID[7]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_7;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteSystemVariableRecvData
struct WriteSystemVariableRecvData : RspHeader {
    /// Relates to ListenerID >0 Number of successful trigger-based command invocations - For more
    /// information refer TO chapter 5.5.12.4
    ::srci::USINT InvocationCounter = 0;
    /// Reserve
    ::srci::SINT Reserve = 0;
    /// Unique system-generated ID of the "Action" when the function is triggered. • >0: The "Action" is
    /// started by the trigger funcrion with identical FollowID. • <0: The "Action" is stopped by the
    /// trigger function with identical FollowID. For more information see chapter 5.5.12.4 EmitterID,
    /// ListenerID, FollowID and OriginID
    ::srci::INT OriginID = 0;
    /// TRUE, when Software limits were overwritten but not activated on RC until a restart of the RC
    ::srci::BOOL RestartRequested = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteSystemVariableSendData
struct WriteSystemVariableSendData : CmdHeader {
    /// ID of Action that will be executed when this command is active • >0: Start Action - Start
    /// executing the Action function with the identical ListenerID. • <0: Stop Action - Stop executing
    /// the Action function with the identical ListenerID. • 0: No trigger (default)- If no EmitterID is
    /// defined, the function will not trigger any Action during its execution For more information see
    /// section Triggers of this chapter or chapter 5.5.12.4.
    ::srci::ARRAY<0, 3, ::srci::SINT> EmitterID;
    /// ID of associated trigger function: • 0: No Trigger (default) No trigger related behavior • >0:
    /// Trigger - Start executing when the trigger function with the identical EmitterID is triggered.
    /// Always positive. For more information, see chapter 5.5.12 Triggers
    ::srci::SINT ListenerID = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Requested parameter ID in selected parameter list. • 0: undefined (default) • 1..65 535:
    /// Parameter ID
    ::srci::ARRAY<0, 7, ::srci::UINT> ParameterID;
    /// ID of the requested sub parameter in selected parameter list. • 0: ID 0 (default) (relates only
    /// to parameters without sub parameters) • 1..255: Indices 1 to 255 (relates only to parameters
    /// with sub parameters)
    ::srci::ARRAY<0, 7, ::srci::USINT> SubParameterID;
    /// Parameter data type as specified in Table 6-643.
    ::srci::ARRAY<0, 7, ::srci::USINT> DataType;
    /// Parameter data addressed by input values of ParameterID[0] and SubParameterID[0]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_0;
    /// Parameter data addressed by input values of ParameterID[1] and SubParameterID[1]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_1;
    /// Parameter data addressed by input values of ParameterID[2] and SubParameterID[2]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_2;
    /// Parameter data addressed by input values of ParameterID[3] and SubParameterID[3]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_3;
    /// Parameter data addressed by input values of ParameterID[4] and SubParameterID[4]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_4;
    /// Parameter data addressed by input values of ParameterID[5] and SubParameterID[5]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_5;
    /// Parameter data addressed by input values of ParameterID[6] and SubParameterID[6]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_6;
    /// Parameter data addressed by input values of ParameterID[7] and SubParameterID[7]
    ::srci::ARRAY<0, 3, ::srci::BYTE> Data_7;
    /// • FALSE: Standardized parameter list (default): - Read parameters on the RC based on a
    /// standardized parameter list • TRUE: Manufacturer specific parameter list: - Read parameters on
    /// the RC based on robot manufacturers-specific parameter lists
    ::srci::BOOL RCParameter = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteToolDataOutCmd
struct WriteToolDataOutCmd {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteToolDataParCmd
struct WriteToolDataParCmd {
    /// Tool index • 0: Flange (default) Not possible to change • 1..254: Tool Frame
    ::srci::USINT ToolNo = 0;
    /// Tool data (see chapter 5.5.6.3)
    ::srci::ToolData ToolData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteToolDataRecvData
struct WriteToolDataRecvData : RspHeader {
};
#pragma pack(pop)

#pragma pack(push, 1)
/// WriteToolDataSendData
struct WriteToolDataSendData : CmdHeader {
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Tool index • 0: Flange (default) Not possible to change • 1..254: Tool Frame
    ::srci::USINT ToolNo = 0;
    /// Tool data (see chapter 5.5.6.3)
    ::srci::ToolData ToolData;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// SystemTime
struct SystemTime {
    /// Date of the system
    ::srci::DATE SystemDate = 0;
    /// Time of the system
    ::srci::TOD SystemTime_ = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupAcyclicAcrEntryCmdBuffer
struct AxesGroupAcyclicAcrEntryCmdBuffer {
    /// Timestamp
    ::srci::SystemTime Timestamp;
    /// Buffer state
    ::srci::BufferStateCmd State = ::srci::BufferStateCmd::EMPTY;
    /// Payload defined by type per CMD definition. Processed by Appl. Layer Task.
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::PARAMETER_PAYLOAD_MAX, ::srci::BYTE> Payload;
    /// Payload length
    ::srci::UDINT PayloadLen = 0;
    /// Payload poiner position
    ::srci::UINT PayLoadPtr = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupAcyclicAcrEntryRspBuffer
struct AxesGroupAcyclicAcrEntryRspBuffer {
    /// Timestamp
    ::srci::SystemTime Timestamp;
    ::srci::BufferStateRsp State = ::srci::BufferStateRsp::EMPTY;
    /// Payload defined by type per CMD definition. Processed by Appl. Layer Task.
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::RESPONSE_PAYLOAD_MAX, ::srci::BYTE> Payload;
    /// Payload length
    ::srci::UDINT PayloadLen = 0;
    /// Payload poiner
    ::srci::DWORD PayLoadPtr = 0;
};
#pragma pack(pop)

/// AxesGroupAcyclicAcrEntry
struct AxesGroupAcyclicAcrEntry {
    /// Unique indentifier
    ::srci::UINT UniqueID = 0;
    /// State of the command entry
    ::srci::ActiveCommandRegisterState State = ::srci::ActiveCommandRegisterState::IS_FREE;
    /// Command data ( 1 = DataToSend 2 = DataInBuffer )
    ::srci::ARRAY<1, 2, ::srci::AxesGroupAcyclicAcrEntryCmdBuffer> Command;
    /// response data ( 1 = DataRecv 2 = DataInRecvBuffer )
    ::srci::ARRAY<1, 2, ::srci::AxesGroupAcyclicAcrEntryRspBuffer> Response;
    /// Pointer to the corresponding command-FB to enable a callback mechanism
    ::srci::RobotLibraryBaseFB* pCommandFB = nullptr;
};

#pragma pack(push, 1)
/// AxesGroupAcyclicExecutionOrderList
struct AxesGroupAcyclicExecutionOrderList {
    /// Command
    ::srci::ARRAY<1, ::srci::RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, ::srci::UINT> Command;
    /// Response
    ::srci::ARRAY<1, ::srci::RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, ::srci::UINT> Response;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicPlcToRob
struct AxesGroupCyclicPlcToRob {
    /// Version of SRCI specification Bit 0-4 : Minor version = Features (0..31) Bit 5-7 : Major version
    /// = Breaking change (0..07)
    ::srci::VersionStruct SRCIVersion;
    /// Fast stop trigger
    ::srci::BYTE FastStop = 0;
    /// Connection alive signal
    ::srci::BYTE LifeSign = 0;
    /// Number of Bytes of the frame to be used for the telegram of the given Axisgroup. Direction
    /// client to server
    ::srci::UINT TelegramLengthPlcToRob = 0;
    /// Number of Bytes of the frame to be used for the telegram of the given Axisgroup. Direction
    /// server to client
    ::srci::UINT TelegramLengthRobToPlc = 0;
    /// Control AxesGroupID Telegtam state control
    ::srci::BYTE AxesGroupID = 0;
    /// Telegram state control
    ::srci::ControlHalfByte Control = ::srci::ControlHalfByte::NONE;
    /// Reserved for later versions
    ::srci::BYTE Reserved = 0;
    /// Configuration of the optional cyclic data. Direction client to server
    ::srci::UINT TelegramNumberPlcToRob = 0;
    /// Configuration of the optional cyclic data. Direction server to client
    ::srci::UINT TelegramNumberRobToPlc = 0;
    /// Date of the client in the format days since 1990.01.01
    ::srci::UINT ClientDate = 0;
    /// Time in the clients time zone in the format milliseconds since start of day
    ::srci::TOD ClientTime = 0;
    /// Index of tool of returned position • -1: Currently used tool on RC • 0: Flange (default) •
    /// 1..254: Tool frames
    ::srci::INT ToolNo = 0;
    /// Index of frame of returned position • -1: Currently used frame on RC • 0: WCS (default) •
    /// 1..254: User frames
    ::srci::INT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RaStatusWord
struct RaStatusWord {
    /// Bit 00: TRUE, when robot’s axes values change due to physical movement of axes
    ::srci::BOOL IsMoving = false;
    /// Bit 01: TRUE, when move commands buffered by the primary sequence are currently not processed
    ::srci::BOOL PrimarySequencePaused = false;
    /// Bit 02: TRUE, when robot is moving in the primary sequence, FALSE when robot leaves its position
    /// by other means Switches back to TRUE in the following two scenarios: 1. During a change to the
    /// primary sequence the current TCP position is equal to - position when the primary sequence was
    /// left - target position of an interrupted move command of the primary sequence (see
    /// "ReturnToPrimary": "ReturnMode" "End position" chapter 6.3.11) 2. The primary sequence is
    /// active, and the buffer is empty while a new command is buffered by the primary sequence
    /// Independent of RA state
    ::srci::BOOL InPrimaryPos = false;
    /// Bit 03: Secondary sequence is active, either by user selection or by implicit behavior
    ::srci::BOOL SecondarySequenceActive = false;
    /// Bit 04: TRUE, when robot is currently blending between two move commands
    ::srci::BOOL IsBlending = false;
    /// Bit 05: Shows that an error acknowledgement by the client is necessary
    ::srci::BOOL ErrorPending = false;
    /// Bit 06: RC is restarting
    ::srci::BOOL RestartInProgress = false;
    /// Bit 07: RA power state
    ::srci::BOOL Enabled = false;
    /// Bit 08 - 09: RA sequence states: Idle, Interrupt active, Axes controlled
    ::srci::RaSequenceState RaSequenceState = ::srci::RaSequenceState::IDLE;
    /// Bit 10 - Bit 12: Operation Mode: T1 Local, T2 Local, Auto, Auto Ext, T1 Ext, T2 Ext
    ::srci::OperationMode OperationMode = ::srci::OperationMode::T1_LOCAL;
    /// not in the status word (telegram table 5-105), always FALSE - see
    /// UserData.CollisionDetectionEnabled (bit numbers of the decoder DwordToRaStatusWord, telegram
    /// table 5-105) TRUE, while CollisionDetection is enabled (see chapter 6.5.35)
    ::srci::BOOL CollisionDetectedEnabled = false;
    /// Bit 13: (bit numbers of the decoder DwordToRaStatusWord, telegram table 5-105) TRUE, when a
    /// collision was detected while CollisionDetection is enabled
    ::srci::BOOL CollisionDetected = false;
    /// Bit 14: (bit numbers of the decoder DwordToRaStatusWord, telegram table 5-105) TRUE, when the RC
    /// request a restart of the RCinduced through the functions "WriteRobotSWLimits" or
    /// "WriteSystemVariable"
    ::srci::BOOL RestartRequested = false;
    /// Bit 15: (bit numbers of the decoder DwordToRaStatusWord, telegram table 5-105) RA is currently
    /// accelerating. Support of this value is returned via exchangeConfig.
    ::srci::BOOL Accelerating = false;
    /// Bit 16: (bit numbers of the decoder DwordToRaStatusWord, telegram table 5-105) RA is currently
    /// decelerating. Support of this value is returned via exchangeConfig.
    ::srci::BOOL Decelerating = false;
    /// Bit 17: (bit 18 reserved) (bit numbers of the decoder DwordToRaStatusWord, telegram table 5-105)
    /// RA is currently not accelerating nor decelerating. Support of this value is returned via
    /// exchangeConfig.
    ::srci::BOOL ConstantVelocity = false;
    /// Bit 19
    ::srci::BOOL Bit19 = false;
    /// Bit 20
    ::srci::BOOL Bit20 = false;
    /// Bit 21
    ::srci::BOOL Bit21 = false;
    /// Bit 22
    ::srci::BOOL Bit22 = false;
    /// Bit 23
    ::srci::BOOL Bit23 = false;
    /// Bit 24
    ::srci::BOOL Bit24 = false;
    /// Bit 25
    ::srci::BOOL Bit25 = false;
    /// Bit 26
    ::srci::BOOL Bit26 = false;
    /// Bit 27
    ::srci::BOOL Bit27 = false;
    /// Bit 28
    ::srci::BOOL Bit28 = false;
    /// Bit 29
    ::srci::BOOL Bit29 = false;
    /// Bit 30
    ::srci::BOOL Bit30 = false;
    /// Bit 31
    ::srci::BOOL Bit31 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicRobToPlc
struct AxesGroupCyclicRobToPlc {
    /// Version of SRCI specification Bit 0-4 : Minor version = Features (0..31) Bit 5-7 : Major version
    /// = Breaking change (0..07)
    ::srci::VersionStruct SRCIVersion;
    /// Connection alive signal
    ::srci::BYTE LifeSign = 0;
    /// Reserved byte
    ::srci::BYTE Reserved = 0;
    /// Initialization and Telegram control state
    ::srci::TelegramState TelegramState = ::srci::TelegramState::UNDEFINED;
    /// Combination of various RA related states.
    ::srci::RaStatusWord StatusRobotArm;
    /// Actual override in percentage encoding
    ::srci::UINT Override = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclic
struct AxesGroupCyclic {
    /// Cyclic data from PLC to Robot
    ::srci::AxesGroupCyclicPlcToRob PlcToRob;
    /// Cyclic data from Robot to PLC
    ::srci::AxesGroupCyclicRobToPlc RobToPlc;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotCoordinateSystemParameters
struct RobotCoordinateSystemParameters {
    /// Index of target tool • 0: Flange (default) • 1..254: Tool frames
    ::srci::USINT ToolNo = 0;
    /// Index of target frame • 0: WCS (default) • 1..254: User frames
    ::srci::USINT FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataCartesianPosition
struct AxesGroupCyclicOptionalDataCartesianPosition : RobotCartesianPositionShort {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
    /// corresponding coordinate systems
    ::srci::RobotCoordinateSystemParameters CoordinateSystem;
    /// Tool and frame currently used by the RC (bytes 36..37 of the optional cyclic Cartesian position)
    /// (CoordinateSystem is the tool/frame of the returned position (bytes 34..35), the currently used
    /// tool/frame needs an own field (spec table 5-89, 6.1.6))
    ::srci::RobotCoordinateSystemParameters CurrentCoordinateSystem;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataCartesianPositionExt
struct AxesGroupCyclicOptionalDataCartesianPositionExt : RobotCartesianPositionExt {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotJointCurrentShort
struct RobotJointCurrentShort {
    /// Current of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Current of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Current of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Current of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Current of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Current of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataCurrent
struct AxesGroupCyclicOptionalDataCurrent : RobotJointCurrentShort {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotJointCurrentExt
struct RobotJointCurrentExt {
    /// Current of first external joint of the robot
    ::srci::REAL E1 = 0.0F;
    /// Current of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Current of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Current of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Current of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Current of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataCurrentExt
struct AxesGroupCyclicOptionalDataCurrentExt : RobotJointCurrentExt {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotCartesianForceShort
struct RobotCartesianForceShort {
    /// Force on the X-Axis
    ::srci::REAL X = 0.0F;
    /// Force on the Y-Axis
    ::srci::REAL Y = 0.0F;
    /// Force on the Z-Axis
    ::srci::REAL Z = 0.0F;
    /// Force around the X-Axis (RX)
    ::srci::REAL Rx = 0.0F;
    /// Force around the Y-Axis (RY)
    ::srci::REAL Ry = 0.0F;
    /// Force around the Z-Axis (RZ)
    ::srci::REAL Rz = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataForce
struct AxesGroupCyclicOptionalDataForce : RobotCartesianForceShort {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotCartesianForceExt
struct RobotCartesianForceExt {
    /// Force on the first external axis
    ::srci::REAL E1 = 0.0F;
    /// Force of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Force of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Force of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Force of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Force of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataForceExt
struct AxesGroupCyclicOptionalDataForceExt : RobotCartesianForceExt {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataJointPosition
struct AxesGroupCyclicOptionalDataJointPosition : RobotJointPositionShort {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataJointPositionExt
struct AxesGroupCyclicOptionalDataJointPositionExt : RobotJointPositionExt {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotSubProgramData
struct RobotSubProgramData {
    /// Sub program data size from RobotLibraryConstants.CYCLIC_SUB_PROGRAM_DATA_MAX
    ::srci::ARRAY<0, 25, ::srci::BYTE> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataSubProgram
struct AxesGroupCyclicOptionalDataSubProgram : RobotSubProgramData {
    /// indicates that this optional parameter will be used
    ::srci::BOOL Active = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataPlcToRob
struct AxesGroupCyclicOptionalDataPlcToRob {
    /// Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via the
    /// function “CallSubprogram”
    ::srci::AxesGroupCyclicOptionalDataSubProgram SubProgramData;
    /// short cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ), configuration bytes
    /// (Config, TurnNumber), position of first external axis (E1) and corresponding coordinate systems
    /// (ToolNo, FrameNo)
    ::srci::AxesGroupCyclicOptionalDataCartesianPosition CartesianPosition;
    /// the external axis values for an extended cartesian position (E2, E3, E4, E5, E6) When selected,
    /// Tool and Frame will automatically cyclically be sent from client to server.
    ::srci::AxesGroupCyclicOptionalDataCartesianPositionExt CartesianPositionExt;
    /// short axes position with joint values (J1, J2, J3,J4, J5, J6) and position of first external
    /// axis (E1)
    ::srci::AxesGroupCyclicOptionalDataJointPosition JointPosition;
    /// the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::AxesGroupCyclicOptionalDataJointPositionExt JointPositionExt;
    /// force with the divided forces in the individual directions (X, Y, Z, RX, RY, RZ)
    ::srci::AxesGroupCyclicOptionalDataForce Force;
    /// current force for the external axis (E1, E2, E3, E4, E5, E6)
    ::srci::AxesGroupCyclicOptionalDataForceExt ForceExt;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalDataRobToPlc
struct AxesGroupCyclicOptionalDataRobToPlc {
    /// Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via the
    /// function “CallSubprogram”
    ::srci::AxesGroupCyclicOptionalDataSubProgram SubProgramData;
    /// short cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ), configuration bytes
    /// (Config, TurnNumber), position of first external axis (E1) and corresponding coordinate systems
    /// (ToolNo, FrameNo)
    ::srci::AxesGroupCyclicOptionalDataCartesianPosition CartesianPosition;
    /// the external axis values for an extended cartesian position (E2, E3, E4, E5, E6) When selected,
    /// Tool and Frame will automatically cyclically be sent from client to server.
    ::srci::AxesGroupCyclicOptionalDataCartesianPositionExt CartesianPositionExt;
    /// short axes position with joint values (J1, J2, J3,J4, J5, J6) and position of first external
    /// axis (E1)
    ::srci::AxesGroupCyclicOptionalDataJointPosition JointPosition;
    /// the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::AxesGroupCyclicOptionalDataJointPositionExt JointPositionExt;
    /// force with the divided forces in the individual directions (X, Y, Z, RX, RY, RZ)
    ::srci::AxesGroupCyclicOptionalDataForce Force;
    /// current force for the external axis (E1, E2, E3, E4, E5, E6)
    ::srci::AxesGroupCyclicOptionalDataForceExt ForceExt;
    /// ctual axes current of individual axes (J1, J2, J3, J4, J5, J6)
    ::srci::AxesGroupCyclicOptionalDataCurrent Current;
    /// actual current for the external axis (E1, E2,E3, E4, E5, E6)
    ::srci::AxesGroupCyclicOptionalDataCurrentExt CurrentExt;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupCyclicOptionalData
struct AxesGroupCyclicOptionalData {
    /// Optional cyclic data from PLC to Robot
    ::srci::AxesGroupCyclicOptionalDataPlcToRob PlcToRob;
    /// Optional cyclic data from Robot to PLC
    ::srci::AxesGroupCyclicOptionalDataRobToPlc RobToPlc;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AlarmMessage
struct AlarmMessage {
    /// Timestamp
    ::srci::SystemTime Timestamp;
    /// Type of message according to Table 5-48:
    ::srci::MessageType MessageType = ::srci::MessageType::RI;
    /// Severity of message according to Table 5-49: Debug, Info, Warning, Error, Fatal error
    ::srci::Severity Severity = ::srci::Severity::DEACTIVATE;
    /// Code of messages
    ::srci::DWORD MessageCode = 0;
    /// Entry in the ACR of the command from which the message originated (0: no command) (spec 5.5.11
    /// Fig. 5-137)
    ::srci::UINT AcrID = 0;
    /// Type of the command from which the message originated (0: no command) (spec 5.5.11 Fig. 5-137)
    ::srci::UINT CmdType = 0;
    /// Static text of message
    ::srci::STRING<255> MessageText;
};
#pragma pack(pop)

/// AxesGroupMessageLog
struct AxesGroupMessageLog {
    /// Amount of system log entries
    ::srci::UINT SystemLogEntries = 32;
    /// Amount of message log entries
    ::srci::UINT MessagesEntries = 100;
    /// Logging level
    ::srci::Severity LogLevel = ::srci::Severity::DEACTIVATE;
    /// System log
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::SYSTEM_LOG_MAX, ::srci::STRING<255>> SystemLog;
    /// Message Log
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::MESSAGE_LOG_MAX, ::srci::AlarmMessage> Messages;
    /// Interface to an external logger
    ::srci::IMessageLogger* ExternalLogger = nullptr;
};

#pragma pack(push, 1)
/// AxesGroupParameterOptionalCyclicPlcToRob
struct AxesGroupParameterOptionalCyclicPlcToRob {
    /// Bit 00: Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via
    /// the function “CallSubprogram”
    ::srci::BOOL UseCallSubprogram = false;
    /// Bit 01: Send a short cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ),
    /// configuration bytes (Config, TurnNumber), position of first external axis (E1) and corresponding
    /// coordinate systems (ToolNo, FrameNo)
    ::srci::BOOL UseCartesianPosition = false;
    /// Bit 02: Send a short axes position with joint values (J1, J2, J3, J4, J5, J6) and position of
    /// first external axis (E1)
    ::srci::BOOL UseJointPosition = false;
    /// Bit 03: Send the force with the divided forces in the individual directions (X, Y, Z, RX, RY,
    /// RZ)
    ::srci::BOOL UseForce = false;
    /// Bit 04:
    ::srci::BOOL Bit04 = false;
    /// Bit 05:
    ::srci::BOOL Bit05 = false;
    /// Bit 06:
    ::srci::BOOL Bit06 = false;
    /// Bit 07:
    ::srci::BOOL Bit07 = false;
    /// Bit 08: Set to 1 to define two Sequences in one Telegram. If activated, 2 sequences also has to
    /// be activated in the ServerClient direction
    ::srci::BOOL UseTwoSequences = false;
    /// Bit 09: Send the external axis values for an extended cartesian position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseCartesianPositionExt = false;
    /// Bit 10: Send the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseJointPositionExt = false;
    /// Bit 11:
    ::srci::BOOL Bit11 = false;
    /// Bit 12:
    ::srci::BOOL Bit12 = false;
    /// Bit 13:
    ::srci::BOOL Bit13 = false;
    /// Bit 14:
    ::srci::BOOL Bit14 = false;
    /// Bit 15:
    ::srci::BOOL Bit15 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterOptionalCyclicRobToPlc
struct AxesGroupParameterOptionalCyclicRobToPlc {
    /// Bit 00: Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via
    /// the function “CallSubprogram”
    ::srci::BOOL UseCallSubprogram = false;
    /// Bit 01: Send a short cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ),
    /// configuration bytes (Config, TurnNumber), position of first external axis (E1) and corresponding
    /// coordinate systems (ToolNo, FrameNo)
    ::srci::BOOL UseCartesianPosition = false;
    /// Bit 02: Send a short axes position with joint values (J1, J2, J3, J4, J5, J6) and position of
    /// first external axis (E1)
    ::srci::BOOL UseJointPosition = false;
    /// Bit 03: Send the force with the divided forces in the individual directions (X, Y, Z, RX, RY,
    /// RZ)
    ::srci::BOOL UseForce = false;
    /// Bit 04: Transmit actual axes current of individual axes (J1, J2, J3, J4, J5, J6)
    ::srci::BOOL UseCurrent = false;
    /// Bit 05:
    ::srci::BOOL Bit05 = false;
    /// Bit 06:
    ::srci::BOOL Bit06 = false;
    /// Bit 07:
    ::srci::BOOL Bit07 = false;
    /// Bit 08: Set to 1 to define two Sequences in one Telegram. If activated, 2 sequences also has to
    /// be activated in the ServerClient direction
    ::srci::BOOL UseTwoSequences = false;
    /// Bit 09: Send the external axis values for an extended cartesian position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseCartesianPositionExt = false;
    /// Bit 10: Send the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::BOOL UseJointPositionExt = false;
    /// Bit 11: Transmit the current force for the external axis (E1, E2, E3, E4, E5, E6)
    ::srci::BOOL UseForceExt = false;
    /// Bit 12: Transmit the actual current for the external axis (E1, E2, E3, E4, E5, E6)
    ::srci::BOOL UseCurrentExt = false;
    /// Bit 13:
    ::srci::BOOL Bit13 = false;
    /// Bit 14:
    ::srci::BOOL Bit14 = false;
    /// Bit 15:
    ::srci::BOOL Bit15 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterOptionalCyclic
struct AxesGroupParameterOptionalCyclic {
    /// Configuration of optional cyclic data send to the Robot
    ::srci::AxesGroupParameterOptionalCyclicPlcToRob PlcToRob;
    /// Configuration of optional cyclic data received from the Robot
    ::srci::AxesGroupParameterOptionalCyclicRobToPlc RobToPlc;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterPlc
struct AxesGroupParameterPlc {
    /// Parameter
    ::srci::AxesGroupParameterPlcParameter Parameter;
    /// Optional cyclic
    ::srci::AxesGroupParameterPlcOptionalCyclic OptionalCyclic;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterRobParameter
struct AxesGroupParameterRobParameter {
    /// User defined robot name
    ::srci::STRING<20> RobotName;
    /// Returns a metric of how many CMDs it can receive and manage at the same time must be initialized
    /// with a value > 3, because during the interface initialization at least 3 commands are executed
    /// after ReadRobotData command the value is set to the correct ACR length wich is supported by the
    /// RC.
    ::srci::UINT LengthACR = 50;
    /// Highest index of available tools on the RC.
    ::srci::USINT HighestToolIndex = 0;
    /// Highest index of available frames on the RC.
    ::srci::USINT HighestFrameIndex = 0;
    /// Highest index of available loads on the RC.
    ::srci::USINT HighestLoadIndex = 0;
    /// Highest index of available work areas on the RC.
    ::srci::USINT HighestWorkAreaIndex = 0;
    /// Datas which are synchronized
    ::srci::DataInSync DataInSync;
    /// Index of tool changed on RC
    ::srci::USINT ChangeIndexTool = 0;
    /// Index of frame changed on RC
    ::srci::USINT ChangeIndexFrame = 0;
    /// Index of load changed on RC
    ::srci::USINT ChangeIndexLoad = 0;
    /// Index of work area changed on RC
    ::srci::USINT ChangeIndexWorkArea = 0;
    /// Working hours of an RA connected to the RC
    ::srci::UDINT RAWorkingHours = 0;
    /// Signals that a brake test is required in the defined monitoring time (see chapter 6.5.27)
    ::srci::BOOL BrakeTestRequired = false;
    /// StepMode is active and set to ExactStop (see chapter 6.1.3)
    ::srci::BOOL StepModeExactStopActive = false;
    /// StepMode is active and set to Blending (see chapter 6.1.3)
    ::srci::BOOL StepModeBlendingActive = false;
    /// PathAccuracyMode is active (see chapter 6.5.22)
    ::srci::BOOL PathAccuracyMode = false;
    /// AvoidSingularity is active (see chapter 6.5.23)
    ::srci::BOOL AvoidSingularity = false;
    /// CollisionDetection is active (see chapter 6.5.35)
    ::srci::BOOL CollisionDetectionEnabled = false;
    /// Cyclic dynamics status bit Accelerating is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL AcceleratingSupported = false;
    /// Cyclic dynamics status bit Decelerating is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL DecceleratingSupported = false;
    /// Cyclic dynamics status bit ConstantVelocity is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL ConstantVelocitySupported = false;
    /// Signals that a safe referencing is required (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequired = false;
    /// Signals that a safe referencing is required soon (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequiredSoon = false;
    /// Total system hours of an RA connected to the RC. Must not be modifiable by the user. • 0:
    /// Invalid • >1: Total system hours
    ::srci::UDINT RCWorkingHours = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameterRob
struct AxesGroupParameterRob {
    /// Parameter
    ::srci::AxesGroupParameterRobParameter Parameter;
    /// Optional cyclic
    ::srci::AxesGroupParameterRobOptionalCyclic OptionalCyclic;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupParameter
struct AxesGroupParameter {
    /// PLC specific data
    ::srci::AxesGroupParameterPlc Plc;
    /// RC data read by the function "ReadRobotData" (see chapter 6.1.2)
    ::srci::AxesGroupParameterRob Rob;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupStateDataChanged
struct AxesGroupStateDataChanged {
    /// indicates that tool data has changed
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::TOOL_MAX - 1, ::srci::BOOL> Tool;
    /// indicates that frame data has changed
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::FRAME_MAX - 1, ::srci::BOOL> Frame;
    /// indicates that load data has changed
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::LOAD_MAX - 1, ::srci::BOOL> Load;
    /// indicates that work area has changed
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::WORK_AREAS_MAX - 1, ::srci::BOOL> WorkArea;
    /// indicates that default dynamic has changed
    ::srci::BOOL DefaultDynamics = false;
    /// indicates that reference dynamic has changed
    ::srci::BOOL ReferenceDynamics = false;
    /// indicates that software limits has changed
    ::srci::BOOL SwLimits = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupStateSynchronizing
struct AxesGroupStateSynchronizing {
    /// indicates that the tooldata are synchronized
    ::srci::BOOL Tool = false;
    /// indicates that the framedata are synchronized
    ::srci::BOOL Frame = false;
    /// indicates that the loaddata are synchronized
    ::srci::BOOL Load = false;
    /// indicates that the work areas are synchronized
    ::srci::BOOL WorkAreas = false;
    /// indicates that the reference-dynamics are synchronized
    ::srci::BOOL ReferenceDynamics = false;
    /// indicates that the default-dynamics are synchronized
    ::srci::BOOL DefaultDynamics = false;
    /// indicates that the software limits are synchronized
    ::srci::BOOL SwLimits = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupStateSyncState
struct AxesGroupStateSyncState {
    /// Bit 00: Tool
    ::srci::BOOL Tool = false;
    /// Bit 01: Frame
    ::srci::BOOL Frame = false;
    /// Bit 02: Load
    ::srci::BOOL Load = false;
    /// Bit 03: WorkArea
    ::srci::BOOL WorkArea = false;
    /// Bit 04: SwLimits
    ::srci::BOOL SwLimits = false;
    /// Bit 05: DefaultDynamics
    ::srci::BOOL DefaultDynamics = false;
    /// Bit 06: ReferenceDynamics
    ::srci::BOOL ReferenceDynamics = false;
    /// Bit 07:
    ::srci::BOOL Bit07 = false;
    /// Bit 08:
    ::srci::BOOL Bit08 = false;
    /// Bit 09:
    ::srci::BOOL Bit09 = false;
    /// Bit 10:
    ::srci::BOOL Bit10 = false;
    /// Bit 11:
    ::srci::BOOL Bit11 = false;
    /// Bit 12:
    ::srci::BOOL Bit12 = false;
    /// Bit 13:
    ::srci::BOOL Bit13 = false;
    /// Bit 14:
    ::srci::BOOL Bit14 = false;
    /// Bit 15:
    ::srci::BOOL Bit15 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupStateSyncStateNo
struct AxesGroupStateSyncStateNo {
    /// Ammount of unsynchronized tool data
    ::srci::USINT Tool = 0;
    /// Ammount of unsynchronized frame data
    ::srci::USINT Frame = 0;
    /// Ammount of unsynchronized load data
    ::srci::USINT Load = 0;
    /// Ammount of unsynchronized word areas
    ::srci::USINT WorkArea = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupStateSyncStatePlc
struct AxesGroupStateSyncStatePlc {
    /// Synchronisation state of the datasets
    ::srci::AxesGroupStateSyncState InSync;
    /// Number of the dataset which has been changed locally
    ::srci::AxesGroupStateSyncStateNo UnSyncNo;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// AxesGroupStateSyncStateRob
struct AxesGroupStateSyncStateRob {
    /// Synchronisation state of the datasets
    ::srci::AxesGroupStateSyncState InSync;
    /// Number of the dataset which has been changed locally
    ::srci::AxesGroupStateSyncStateNo UnSyncNo;
};
#pragma pack(pop)

/// AxesGroupState
struct AxesGroupState {
    /// Client reports a fatal error
    ::srci::BOOL FatalErrorClient = false;
    /// Invalid frames counter
    ::srci::UDINT InvalidFrames = 0;
    /// PLC and RC are synchronized
    ::srci::BOOL Synchronized = false;
    /// Synchronizing is running
    ::srci::AxesGroupStateSynchronizing Synchronizing;
    /// Data exchange is running ( Liftebit toggles )
    ::srci::BOOL AliveOk = false;
    /// Bit that indicated that is possible to execute commands
    ::srci::BOOL CMDsEnabled = false;
    /// Configuration is exchanged
    ::srci::BOOL ConfigExchanged = false;
    /// Highest available tool index of RC and PLC in combination
    ::srci::USINT UnifiedToolIndex = 0;
    /// Highest available frame index of RC and PLC in combination
    ::srci::USINT UnifiedFrameIndex = 0;
    /// Highest available load index of RC and PLC in combination
    ::srci::USINT UnifiedLoadIndex = 0;
    /// Highest available workarea index of RC and PLC in combination
    ::srci::USINT UnifiedWorkAreaIndex = 0;
    /// Enable datas to synchronize
    ::srci::DataEnableSync DataEnableSync;
    /// Flags that indicates which element has changed
    ::srci::AxesGroupStateDataChanged DataChanged;
    /// Synchronization state of the PLC
    ::srci::AxesGroupStateSyncStatePlc SyncStatePlc;
    /// Synchronization state of the RC
    ::srci::AxesGroupStateSyncStateRob SyncStateRc;
    /// Current System Time
    ::srci::SystemTime SystemTime;
    /// Read Robot data
    ::srci::ReadRobotDataOutCmd RobotData;
    /// Status of Robot Arm
    ::srci::RaStatusWord StatusRobotArm;
    /// Read configuration data
    ::srci::ExchangeConfigurationOutCmd ConfigurationData;
    /// TRUE, while the CartesianPosition is returned cyclically
    ::srci::BOOL ReadingCartesianPosition = false;
    /// TRUE, while the ExtCartesianPosition is returned cyclically
    ::srci::BOOL ReadingCartesianPositionExt = false;
    /// TRUE, while the JointPosition is returned cyclically
    ::srci::BOOL ReadingJointPosition = false;
    /// TRUE, while the ExtJointPosition is returned cyclically
    ::srci::BOOL ReadingJointPositionExt = false;
    /// Robot is initialized
    ::srci::BOOL Initialized = false;
    /// Online Change detected
    ::srci::BOOL OnlineChange = false;
    /// Rising edge for Online Change detected
    ::srci::R_TRIG OnlineChange_R;
    /// Falling edge for Online Change detected
    ::srci::F_TRIG OnlineChange_F;
    /// GroupReset active
    ::srci::BOOL GroupReset = false;
    /// Rising edge for GroupReset
    ::srci::R_TRIG GroupReset_R;
    /// Falling edge for GroupReset
    ::srci::F_TRIG GroupReset_F;
    /// Counter of sequences to send
    ::srci::DINT SequenceCountSend = 0;
    /// Counter of sequences received
    ::srci::DINT SequenceCountRecv = 0;
    /// Counter of fragments to send
    ::srci::ARRAY<0, 1, ::srci::DINT> FragmentCountSend;
    /// Counter of fragments received
    ::srci::ARRAY<0, 1, ::srci::DINT> FragmentCountRecv;
    /// Current Sequence ID
    ::srci::ARRAY<0, 1, ::srci::UINT> CurrentSEQ;
    /// Current acknowledge ID
    ::srci::ARRAY<0, 1, ::srci::UINT> CurrentACK;
    /// Current Sequence ID has changed -> send new data
    ::srci::ARRAY<0, 1, ::srci::BOOL> NewSEQ;
    /// Last received acknowledge ID
    ::srci::ARRAY<0, 1, ::srci::UINT> LastACK;
    /// instance of the RobotTask that uses this axes group (0 = none)
    ::srci::UDINT RobotTaskId = 0;
};

#pragma pack(push, 1)
/// RobotCartesianForce
struct RobotCartesianForce {
    /// Force on the X-Axis
    ::srci::REAL X = 0.0F;
    /// Force on the Y-Axis
    ::srci::REAL Y = 0.0F;
    /// Force on the Z-Axis
    ::srci::REAL Z = 0.0F;
    /// Force around the X-Axis (RX)
    ::srci::REAL Rx = 0.0F;
    /// Force around the Y-Axis (RY)
    ::srci::REAL Ry = 0.0F;
    /// Force around the Z-Axis (RZ)
    ::srci::REAL Rz = 0.0F;
    /// Force of first external axis
    ::srci::REAL E1 = 0.0F;
    /// Force of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Force of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Force of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Force of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Force of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// LogParameter
struct LogParameter {
    /// Log level setting for creating commands
    ::srci::Severity CreateCmd = ::srci::Severity::DEACTIVATE;
    /// Log level setting for updating commands
    ::srci::Severity UpdateCmd = ::srci::Severity::DEACTIVATE;
    /// Log level setting for generating sequence
    ::srci::Severity GenSeq = ::srci::Severity::DEACTIVATE;
    /// Log level for ??? sequence
    ::srci::Severity DecSeq = ::srci::Severity::DEACTIVATE;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// Frame
struct Frame {
    /// Frame is available
    ::srci::BOOL Available = false;
    /// Frame data
    ::srci::FrameData Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// Load
struct Load {
    /// Load is available
    ::srci::BOOL Available = false;
    /// Load data
    ::srci::LoadData Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// Tool
struct Tool {
    /// Tool is available
    ::srci::BOOL Available = false;
    /// Tool data
    ::srci::ToolData Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// UserData
struct UserData {
    /// state of the synchronizationrelated comparison mechanism
    ::srci::DataEnableSync EnableSync;
    /// TRUE if two sequences in one Telegram are active
    ::srci::BOOL ActivateTwoSequences = false;
    /// Synchronisation modes
    ::srci::SynchronizationModes SynchronizationModes;
    /// Defines waiting time [ms] of RC between receiving a first move command when motion queue is
    /// empty and starting the first movement. See also chapter 5.6.8.
    ::srci::UINT DelayTime = 0;
    /// Define number of points required to calculate the blending. See also chapter 5.6.8
    ::srci::UINT WaitForNrOfCmd = 0;
    /// Defines blending behavior for single move commands • 0 (default): Move to end position : Robot
    /// moves exactly the target position independently of the selected "BlendingMode" • 1: Wait at
    /// blending parameter : Robot stops its movement when the specified blending parameter is reached
    ::srci::BOOL WaitAtBlendingZone = false;
    /// Allow a sequence switch from primary to secondary while a subprogram called via CallSubprogram
    /// (6.5.18) in the sequence is in progress
    ::srci::BOOL AllowSecSeqWhileSubprogram = false;
    /// Allows blending when CallSubprogram is called in sequence and removed afterwards. For more
    /// information see chapter 6.5.18. • 0 (default): Dynamic blending is prevented • 1: Dynamic
    /// blending is allowed
    ::srci::BOOL AllowDynamicBlending = false;
    /// Maximum allowed time [ms] between incrementation of LifeSign before communication error. • <10
    /// ms: Invalid • 50 ms: default See also chapter 5.6.6.2.
    ::srci::TIME LifeSignTimeOut = 0;
    /// Specifies system reaction in case inconsistency of synchronization data is detected according to
    /// Table 6-81. For more information refer to chapter 5.6.7.2
    ::srci::USINT SyncReaction = 0;
    /// Defines a delay time [ms] between detecting an inconsistency of configuration data between
    /// server and client an executing the defined SyncReaction. Always positive. • Default: 0 ms
    ::srci::UINT SyncDelay = 0;
    /// Defines up to which level of severity messages will be logged in the RC's server log
    ::srci::Severity LogLevel = ::srci::Severity::DEACTIVATE;
    /// Defines up to which level of severity messages will be transmitted to the PLC’s message buffer
    ::srci::MessageLevel MessageLevel = ::srci::MessageLevel::DEBUG;
    /// Manufactured ID
    ::srci::UINT PLCManufacturedID = 0;
    /// Order ID
    ::srci::STRING<20> PLCOrderID;
    /// Serial Number
    ::srci::STRING<16> PLCSerialNumber;
    /// Firmware Version
    ::srci::STRING<8> PLCFirmwareVersion;
    /// Client Interface Version
    ::srci::STRING<8> PLCInterfaceVersion;
    /// Version of client implementation in format (X.X.X)
    ::srci::VersionStruct PLCLibraryVersion;
    /// RC manufacturer name
    ::srci::STRING<20> RCManufacturer;
    /// RC part number
    ::srci::STRING<20> RCOrderID;
    /// RC serial number
    ::srci::STRING<16> RCSerialNumber;
    /// RA serial number
    ::srci::STRING<16> RASerialNumber;
    /// Robot firmware version in manufacturer-specific format
    ::srci::STRING<12> RCFirmwareVersion;
    /// Version of server implementation in format (X.X.X)
    ::srci::VersionStruct RCInterpreterVersion;
    /// Version of SRCI specification on which server implementation is based in format (X.X.X)
    ::srci::VersionStruct RCSRCIVersion;
    /// TRUE = Axis used in Robot, FALSE = Axis NOT used. See Table 6-13 for bit assignment.
    ::srci::AxisJointUsed AxisJointUsed;
    /// TRUE = Axis used by Robot, FALSE = Axis NOT used. See Table 6-13 for bit assignment.
    ::srci::AxisExternalUsed AxisExternalUsed;
    /// TRUE = mm, FALSE = °. See Table 6-13 for bit assignment.
    ::srci::AxisJointUnit AxisJointUnit;
    /// TRUE = mm, FALSE = °. See Table 6-13 for bit assignment.
    ::srci::AxisExternalUnit AxisExternalUnit;
    /// Interface is initialized and ready to process commands.
    ::srci::BOOL Initialized = false;
    /// All synchronization-related configuration data between client and server is synchronized.
    ::srci::BOOL Synchronized = false;
    /// ToolData synchronization is activated.
    ::srci::BOOL ToolDataSynchronizing = false;
    /// FrameData synchronization is activated.
    ::srci::BOOL FrameDataSynchronizing = false;
    /// LoadData synchronization is activated.
    ::srci::BOOL LoadDataSynchronizing = false;
    /// WorkAreaData synchronization is activated.
    ::srci::BOOL WorkAreaDataSynchronizing = false;
    /// SWLimits synchronization is activated.
    ::srci::BOOL SWLimitsSynchronizing = false;
    /// DefaultDynamics synchronization is activated.
    ::srci::BOOL DefaultDynamicsSynchronizing = false;
    /// ReferenceDynamics synchronization is activated.
    ::srci::BOOL ReferenceDynamicsSynchronizing = false;
    /// TRUE, when robot’s axes values change due to physical movement of axes. Can only be TRUE in
    /// sequence state "Executing". Default: FALSE
    ::srci::BOOL IsMoving = false;
    /// TRUE, when move commands buffered by the primary sequence are currently not processed. Default:
    /// FALSE
    ::srci::BOOL PrimarySequencePaused = false;
    /// TRUE, when robot is moving in the primary sequence. FALSE, when robot leaves its position by
    /// other means than move commands in the primary sequence. Default: FALSE
    ::srci::BOOL InPrimaryPos = false;
    /// TRUE, when secondary sequence is active. Default: FALSE
    ::srci::BOOL SecondarySequenceActive = false;
    /// Shows that an error acknowledgement by the client is necessary. Default: FALSE
    ::srci::BOOL ErrorPending = false;
    /// TRUE, when RC is restarting. Default: FALSE
    ::srci::BOOL RestartInProgress = false;
    /// Signals that a brake test is required in the defined monitoring time (see chapter 6.5.27).
    ::srci::BOOL BrakeTestRequired = false;
    /// Signals that a safe referencing is required (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequired = false;
    /// Signals that a safe referencing is required soon (see chapter 6.5.39).
    ::srci::BOOL SafeReferencingRequiredSoon = false;
    /// RA power state. Default: FALSE
    ::srci::BOOL Enabled = false;
    /// TRUE, while RA sequence states returns Idle. Default: FALSE
    ::srci::BOOL Idle = false;
    /// TRUE, while RA sequence states returns Executing. Default: FALSE
    ::srci::BOOL Executing = false;
    /// TRUE, while RA sequence states returns Interrupted. Default: FALSE
    ::srci::BOOL Interrupted = false;
    /// TRUE, when robot is currently blending between to move commands. Can only be TRUE in sequence
    /// state "Executing". Default: FALSE
    ::srci::BOOL IsBlending = false;
    /// Operation Mode (see chapter 5.5.1)
    ::srci::OperationMode OperationMode = ::srci::OperationMode::T1_LOCAL;
    /// PathAccuracyMode is active (see chapter 6.5.22)
    ::srci::BOOL PathAccuracyMode = false;
    /// AvoidSingularity is active (see chapter 6.5.23)
    ::srci::BOOL AvoidSingularity = false;
    /// TRUE, while CollisionDetection is enabled (see chapter 6.5.35) Default: FALSE
    ::srci::BOOL CollisionDetectionEnabled = false;
    /// TRUE, when a collision was detected while CollisionDetection is enabled (see chapter 6.5.35)
    /// Default: FALSE
    ::srci::BOOL CollisionDetected = false;
    /// TRUE, when the RC requests a restart of the RC induced through the functions
    /// "WriteRobotSWLimits" (chapter 6.2.20) or "WriteSystemVariable" (chapter 6.5.8) Default: FALSE
    ::srci::BOOL RestartRequested = false;
    /// Actual override
    ::srci::REAL ActualOverride = 0.0F;
    /// StepMode is active and set to ExactStop (see chapter 6.1.3)
    ::srci::BOOL StepModeExactStopActive = false;
    /// StepMode is active and set to Blending (see chapter 6.1.3)
    ::srci::BOOL StepModeBlendingActive = false;
    /// Cyclic dynamics status bit Accelerating is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL AcceleratingSupported = false;
    /// TRUE, when the robot is currently accelerating Default: FALSE
    ::srci::BOOL Accelerating = false;
    /// Cyclic dynamics status bit Decelerating is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL DeceleratingSupported = false;
    /// TRUE, when the robot is currently decelerating Default: FALSE
    ::srci::BOOL Decelerating = false;
    /// Cyclic dynamics status bit ConstantVelocity is supported by RC (see chapter 5.5.3.2)
    ::srci::BOOL ConstantVelocitySupported = false;
    /// TRUE, while the robot velocity is constant Default: FALSE
    ::srci::BOOL ConstantVelocity = false;
    /// TRUE, while the CartesianPosition is returned cyclically
    ::srci::BOOL ReadingCartesianPosition = false;
    /// TRUE, while the ExtCartesianPosition is returned cyclically
    ::srci::BOOL ReadingExtCartesianPosition = false;
    /// TRUE, while the JointPosition is returned cyclically
    ::srci::BOOL ReadingJointPosition = false;
    /// TRUE, while the ExtJointPosition is returned cyclically
    ::srci::BOOL ReadingExtJointPosition = false;
    /// Cyclically returned, absolute coordinates of current position in selected coordinate systems
    /// (see input parameters ToolNo and FrameNo of function ReadActualPositionCyclic 6.1.6)
    ::srci::RobotCartesianPositionShort CartesianPosition;
    /// Cyclically returned, absolute cartesian position of the external axes of the robot in selected
    /// coordinate systems (see input parameters ToolNo and FrameNo of function ReadActualPositionCyclic
    /// 6.1.6)
    ::srci::RobotCartesianPositionExt ExtCartesianPosition;
    /// Cyclically returned, absolute position of the robot in Joint position
    ::srci::RobotJointPositionShort JointPosition;
    /// Cyclically returned, absolute joint position of the external axes of the robot
    ::srci::RobotJointPositionExt ExtJointPosition;
    /// TRUE: Function is supported by RC FALSE: Function is not supported by RC See Table 6-14 for bit
    /// assignment.
    ::srci::RCSupportedFunctions RCSupportedFunctions;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotWorkArea
struct RobotWorkArea {
    /// Workarea is available
    ::srci::BOOL Available = false;
    /// Workarea data
    ::srci::RobotWorkAreaData Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// CyclicStateData
struct CyclicStateData {
    /// Combination of various RA related states.
    ::srci::RaStatusWord StatusWord;
    /// Actual override in percentage multiplied by 100 (see chapter 5.6.2 for more information about
    /// the percentage encoding)
    ::srci::UINT Override = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotDynamics
struct RobotDynamics {
    /// TCP velocity in % of nominal velocity • <0% (default) o Use default velocity • 0% o Use internal
    /// minimal velocity • 100% o Use maximal reference velocity See chapter 5.5.7 Robot dynamics
    ::srci::REAL VelocityRate = 0.0F;
    /// Acceleration for movement in % of nominal acceleration • <0% (default) o Use default
    /// acceleration • 0% o Use internal minimal acceleration • 100%: o Use maximal reference
    /// acceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL AccelerationRate = 0.0F;
    /// Deceleration for movement in % of nominal deceleration • <0% (default) o Use default
    /// deceleration • 0% o Use internal minimal deceleration • 100% o Use maximal reference
    /// deceleration See chapter 5.5.7 Robot dynamics
    ::srci::REAL DecelerationRate = 0.0F;
    /// Jerk of the movement in % of nominal jerk • <0% (default) o Use default jerk • 0% o Use internal
    /// minimal jerk • 100% o Use maximal reference jerk See chapter 5.5.7 Robot dynamics
    ::srci::REAL JerkRate = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// RobotJointCurrent
struct RobotJointCurrent {
    /// Current of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Current of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Current of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Current of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Current of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Current of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
    /// Current of first external joint of the robot
    ::srci::REAL E1 = 0.0F;
    /// Current of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Current of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Current of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Current of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Current of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ExecutionModeAllowed
struct ExecutionModeAllowed {
    ::srci::BOOL PRIMARY_SEQ = false;
    ::srci::BOOL PRIMARY_SEQ_ABORT = false;
    ::srci::BOOL SECONDARY_SEQ = false;
    ::srci::BOOL SECONDARY_SEQ_ABORT = false;
    ::srci::BOOL PAR = true;
    ::srci::BOOL PAR_TASK = false;
    ::srci::BOOL PAR_TRIGGER = false;
    ::srci::BOOL PAR_TRIGGER_TASK = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// FragmentAction
struct FragmentAction {
    /// Bit 00 : Command Message is completely received – Flag to trigger processing of the payload
    ::srci::BOOL Complete = false;
    /// Bit 01 :(only client->server): The first message fragment of a new CMD resets (set all ACR
    /// values of this CMD ID to 0) the ACR entry
    ::srci::BOOL Reset = false;
    /// Bit 02: Clears the receiving buffer by setting all of its Bytes to 0.
    ::srci::BOOL Clear = false;
    /// Bit 03
    ::srci::BOOL BIT03 = false;
    /// Bit 04
    ::srci::BOOL BIT04 = false;
    /// Bit 05
    ::srci::BOOL BIT05 = false;
    /// Bit 06
    ::srci::BOOL BIT06 = false;
    /// Bit 07
    ::srci::BOOL BIT07 = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// ProcessingModeAllowed
struct ProcessingModeAllowed {
    /// Command is buffered in sequence buffer and executed once
    ::srci::BOOL BUFFERED = false;
    /// Command is buffered in sequence buffer, aborts and empties previous commands in sequence buffer,
    /// and is executed once
    ::srci::BOOL ABORTING = false;
    /// Command is buffered in parallel buffer and executed once
    ::srci::BOOL PARALLEL = false;
    /// Command is buffered in parallel buffer and executed repeatedly until deliberate deactivation by
    /// user
    ::srci::BOOL CONTINUOUS = false;
    /// CMD execution is stopped and/or CMD is removed from the buffer
    ::srci::BOOL DEACTIVATE = false;
    /// Command is buffered in sequence buffer and executed once (Trigger based)
    ::srci::BOOL TRIGGER_BUFFERED = false;
    /// Command is buffered in sequence buffer, aborts and empties previous commands in sequence buffer,
    /// and is executed once (Trigger based)
    ::srci::BOOL TRIGGER_ABORTING = false;
    /// Command is buffered in parallel buffer and executed once (Trigger based)
    ::srci::BOOL TRIGGER_ONCE = false;
    /// Command is buffered in parallel buffer and executed repeatedly until deliberate deactivation by
    /// user (Trigger based)
    ::srci::BOOL TRIGGER_CONTINUOUS = false;
    /// Command is buffered and executed multiple times when triggered. The CMD remains in the buffer
    /// until removed by the user.
    ::srci::BOOL TRIGGER_MULTIPLE = false;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCommandHeader
struct TelegramPlcToRobCommandHeader {
    /// Command type
    ::srci::CmdType CmdType = ::srci::CmdType::RobotTask;
    /// CMD priority level
    ::srci::PriorityLevel Prio = ::srci::PriorityLevel::VERY_HIGH;
    /// Execution Mode
    ::srci::ExecutionMode ExecMode = ::srci::ExecutionMode::SEQUENCE_PRIMARY;
    /// Parameter Sequence
    ::srci::BYTE ParSequence = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCommand
struct TelegramPlcToRobCommand {
    /// Header
    ::srci::TelegramPlcToRobCommandHeader Header;
    /// Payload
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::PARAMETER_PAYLOAD_MAX, ::srci::BYTE> Payload;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicData
struct TelegramPlcToRobCyclicData {
    /// Current Tool
    ::srci::BYTE ToolNo = 0;
    /// Current Frame
    ::srci::BYTE FrameNo = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalCartesianPosition
struct TelegramPlcToRobCyclicOptionalCartesianPosition {
    /// TCP Position on the X-Axis
    ::srci::REAL X = 0.0F;
    /// TCP Position on the Y-Axis
    ::srci::REAL Y = 0.0F;
    /// TCP Position on the Z-Axis
    ::srci::REAL Z = 0.0F;
    /// Rotation around the X-Axis (RX)
    ::srci::REAL Rx = 0.0F;
    /// Rotation around the Y-Axis (RY)
    ::srci::REAL Ry = 0.0F;
    /// Rotation around the Z-Axis (RZ)
    ::srci::REAL Rz = 0.0F;
    /// Configuration
    ::srci::WORD Config = 0;
    /// Turns of J1 and J2
    ::srci::BYTE Turns_J2_J1 = 0;
    /// Turns of J3 and J4
    ::srci::BYTE Turns_J4_J3 = 0;
    /// Turns of J6 and J5
    ::srci::BYTE Turns_J6_J5 = 0;
    /// Turns of E1
    ::srci::BYTE Turns_E1 = 0;
    /// Position of first external axis
    ::srci::REAL E1 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalCartesianPositionExt
struct TelegramPlcToRobCyclicOptionalCartesianPositionExt {
    /// Position of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalCurrent
struct TelegramPlcToRobCyclicOptionalCurrent {
    /// Current of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Current of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Current of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Current of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Current of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Current of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalCurrentExt
struct TelegramPlcToRobCyclicOptionalCurrentExt {
    /// Current of first external joint of the robot
    ::srci::REAL E1 = 0.0F;
    /// Current of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Current of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Current of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Current of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Current of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalForce
struct TelegramPlcToRobCyclicOptionalForce {
    /// Force on the X-Axis
    ::srci::REAL X = 0.0F;
    /// Force on the Y-Axis
    ::srci::REAL Y = 0.0F;
    /// Force on the Z-Axis
    ::srci::REAL Z = 0.0F;
    /// Force around the X-Axis (RX)
    ::srci::REAL Rx = 0.0F;
    /// Force around the Y-Axis (RY)
    ::srci::REAL Ry = 0.0F;
    /// Force around the Z-Axis (RZ)
    ::srci::REAL Rz = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalForceExt
struct TelegramPlcToRobCyclicOptionalForceExt {
    /// Force on the external axis 1
    ::srci::REAL E1 = 0.0F;
    /// Force on the external axis 2
    ::srci::REAL E2 = 0.0F;
    /// Force on the external axis 3
    ::srci::REAL E3 = 0.0F;
    /// Force om the external axis 4
    ::srci::REAL E4 = 0.0F;
    /// Force on the external axis 5
    ::srci::REAL E5 = 0.0F;
    /// Force on the external axis 6
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalJointPosition
struct TelegramPlcToRobCyclicOptionalJointPosition {
    /// Position of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Position of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Position of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Position of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Position of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Position of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
    /// Position of first external axis
    ::srci::REAL E1 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalJointPositionExt
struct TelegramPlcToRobCyclicOptionalJointPositionExt {
    /// Position of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalSubProgramData
struct TelegramPlcToRobCyclicOptionalSubProgramData {
    /// Sub program data size from RobotLibraryConstants.CYCLIC_SUB_PROGRAM_DATA_MAX
    ::srci::ARRAY<0, 25, ::srci::BYTE> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobCyclicOptionalData
struct TelegramPlcToRobCyclicOptionalData {
    /// Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via the
    /// function “CallSubprogram”
    ::srci::TelegramPlcToRobCyclicOptionalSubProgramData SubProgramData;
    /// short cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ), configuration bytes
    /// (Config, TurnNumber), position of first external axis (E1) and corresponding coordinate systems
    /// (ToolNo, FrameNo)
    ::srci::TelegramPlcToRobCyclicOptionalCartesianPosition CartesianPosition;
    /// the external axis values for an extended cartesian position (E2, E3, E4, E5, E6) When selected,
    /// Tool and Frame will automatically cyclically be sent from client to server.
    ::srci::TelegramPlcToRobCyclicOptionalCartesianPositionExt CartesianPositionExt;
    /// short axes position with joint values (J1, J2, J3,J4, J5, J6) and position of first external
    /// axis (E1)
    ::srci::TelegramPlcToRobCyclicOptionalJointPosition JointPosition;
    /// the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::TelegramPlcToRobCyclicOptionalJointPositionExt JointPositionExt;
    /// force with the divided forces in the individual directions (X, Y, Z, RX, RY, RZ)
    ::srci::TelegramPlcToRobCyclicOptionalForce Force;
    /// current force for the external axis (E1, E2, E3, E4, E5, E6)
    ::srci::TelegramPlcToRobCyclicOptionalForceExt ForceExt;
    /// ctual axes current of individual axes (J1, J2, J3, J4, J5, J6)
    ::srci::TelegramPlcToRobCyclicOptionalCurrent Current;
    /// actual current for the external axis (E1, E2,E3, E4, E5, E6)
    ::srci::TelegramPlcToRobCyclicOptionalCurrentExt CurrentExt;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobFooter
struct TelegramPlcToRobFooter {
    /// Life Sign
    ::srci::BYTE LifeSign = 0;
    /// Reserve
    ::srci::BYTE Reserve = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobFragmentHeader
struct TelegramPlcToRobFragmentHeader {
    /// Command Instance Identifier used to assign the CMD payload to a specific CMD instance
    ::srci::UINT CmdID = 0;
    /// Empty reserve byte
    ::srci::BYTE Reserve = 0;
    /// Fragment Action Byte
    ::srci::BYTE FragmentAction = 0;
    /// Append received payload in the receive buffer at this position
    ::srci::UINT PayloadPointer = 0;
    /// Length of the CMD payload
    ::srci::UINT PayloadLength = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobFragment
struct TelegramPlcToRobFragment {
    /// Header
    ::srci::TelegramPlcToRobFragmentHeader Header;
    /// Command
    ::srci::TelegramPlcToRobCommand Command;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobHeader
struct TelegramPlcToRobHeader {
    /// Version of SRCI specification Bit 0-4 : Minor version = Features (0..31) Bit 5-7 : Major version
    /// = Breaking change (0..07)
    ::srci::BYTE SRCIVersion = 0;
    /// Fast stop trigger | LifeSign
    ::srci::BYTE FastStop_LifeSign = 0;
    /// Number of Bytes of the frame to be used for the telegram of the given Axisgroup. Direction
    /// client to server
    ::srci::UINT TelegramLengthPlcToRob = 0;
    /// Number of Bytes of the frame to be used for the telegram of the given Axisgroup. Direction
    /// server to client
    ::srci::UINT TelegramLengthRobToPlc = 0;
    /// Control AxesGroupID | Telegtam state control
    ::srci::BYTE AxesGroupID_Control = 0;
    /// Reserved for later versions
    ::srci::BYTE Reserved = 0;
    /// Configuration of the optional cyclic data. Direction client to server
    ::srci::UINT TelegramNumberPlcToRob = 0;
    /// Configuration of the optional cyclic data. Direction server to client
    ::srci::UINT TelegramNumberRobToPlc = 0;
    /// Date of the client in the format days since 1990.01.01
    ::srci::UINT ClientDate = 0;
    /// Time in the clients time zone in the format milliseconds since start of day
    ::srci::TOD ClientTime = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobSequenceHeader
struct TelegramPlcToRobSequenceHeader {
    /// Telegram Sequence and Acknowledgement number
    ::srci::UINT SEQ_ACK = 0;
    /// Length of the Telegram Sequence excluding this Telegram Sequence Header
    ::srci::UINT PayloadLength = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRobSequence
struct TelegramPlcToRobSequence {
    /// Header
    ::srci::TelegramPlcToRobSequenceHeader Header;
    /// Fragment
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::FRAGMENT_MAX, ::srci::TelegramPlcToRobFragment> Fragment;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramPlcToRob
struct TelegramPlcToRob {
    /// Header
    ::srci::TelegramPlcToRobHeader Header;
    /// Cyclic optional data
    ::srci::TelegramPlcToRobCyclicData Cyclic;
    /// Cyclic optional data
    ::srci::TelegramPlcToRobCyclicOptionalData CyclicOptional;
    /// Sequence Data
    ::srci::ARRAY<0, 1, ::srci::TelegramPlcToRobSequence> Sequence;
    /// Footer
    ::srci::TelegramPlcToRobFooter Footer;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCommandHeader
struct TelegramRobToPlcCommandHeader {
    /// Parameter squence
    ::srci::BYTE ParSeq = 0;
    /// message Staet
    ::srci::CmdMessageState State = ::srci::CmdMessageState::EMPTY;
    /// Alarm Message Severity
    ::srci::SINT AlarmMessageSeverity = 0;
    /// Alarm Message Code
    ::srci::UINT AlarmMessageCode = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCommand
struct TelegramRobToPlcCommand {
    /// Header
    ::srci::TelegramRobToPlcCommandHeader Header;
    /// Payload
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::RESPONSE_PAYLOAD_MAX, ::srci::BYTE> Payload;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalCartesianPosition
struct TelegramRobToPlcCyclicOptionalCartesianPosition {
    /// TCP Position on the X-Axis
    ::srci::REAL X = 0.0F;
    /// TCP Position on the Y-Axis
    ::srci::REAL Y = 0.0F;
    /// TCP Position on the Z-Axis
    ::srci::REAL Z = 0.0F;
    /// Rotation around the X-Axis (RX)
    ::srci::REAL Rx = 0.0F;
    /// Rotation around the Y-Axis (RY)
    ::srci::REAL Ry = 0.0F;
    /// Rotation around the Z-Axis (RZ)
    ::srci::REAL Rz = 0.0F;
    /// Configuration
    ::srci::WORD Config = 0;
    /// Turns of J1 and J2
    ::srci::BYTE Turns_J2_J1 = 0;
    /// Turns of J3 and J4
    ::srci::BYTE Turns_J4_J3 = 0;
    /// Turns of J6 and J5
    ::srci::BYTE Turns_J6_J5 = 0;
    /// Turns of E1
    ::srci::BYTE Turns_E1 = 0;
    /// Position of first external axis
    ::srci::REAL E1 = 0.0F;
    /// Tool Number
    ::srci::USINT ToolNo = 0;
    /// Frane Number
    ::srci::USINT FrameNo = 0;
    /// Currently used tool number
    ::srci::USINT CurrentlyUsedToolNo = 0;
    /// Currently used frame number
    ::srci::USINT CurrentlyUsedFrameNo = 0;
    /// Reserve
    ::srci::BYTE Reserve_1 = 0;
    /// Reserve
    ::srci::BYTE Reserve_2 = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalCartesianPositionExt
struct TelegramRobToPlcCyclicOptionalCartesianPositionExt {
    /// Position of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalCurrent
struct TelegramRobToPlcCyclicOptionalCurrent {
    /// Current of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Current of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Current of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Current of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Current of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Current of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalCurrentExt
struct TelegramRobToPlcCyclicOptionalCurrentExt {
    /// Current of first external joint of the robot
    ::srci::REAL E1 = 0.0F;
    /// Current of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Current of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Current of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Current of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Current of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalForce
struct TelegramRobToPlcCyclicOptionalForce {
    /// Force on the X-Axis
    ::srci::REAL X = 0.0F;
    /// Force on the Y-Axis
    ::srci::REAL Y = 0.0F;
    /// Force on the Z-Axis
    ::srci::REAL Z = 0.0F;
    /// Force around the X-Axis (RX)
    ::srci::REAL Rx = 0.0F;
    /// Force around the Y-Axis (RY)
    ::srci::REAL Ry = 0.0F;
    /// Force around the Z-Axis (RZ)
    ::srci::REAL Rz = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalForceExt
struct TelegramRobToPlcCyclicOptionalForceExt {
    /// Force on the external axis 1
    ::srci::REAL E1 = 0.0F;
    /// Force on the external axis 2
    ::srci::REAL E2 = 0.0F;
    /// Force on the external axis 3
    ::srci::REAL E3 = 0.0F;
    /// Force om the external axis 4
    ::srci::REAL E4 = 0.0F;
    /// Force on the external axis 5
    ::srci::REAL E5 = 0.0F;
    /// Force on the external axis 6
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalJointPosition
struct TelegramRobToPlcCyclicOptionalJointPosition {
    /// Position of first joint of the robot
    ::srci::REAL J1 = 0.0F;
    /// Position of second joint of the robot
    ::srci::REAL J2 = 0.0F;
    /// Position of third joint of the robot
    ::srci::REAL J3 = 0.0F;
    /// Position of fourth joint of the robot
    ::srci::REAL J4 = 0.0F;
    /// Position of fifth joint of the robot
    ::srci::REAL J5 = 0.0F;
    /// Position of sixth joint of the robot
    ::srci::REAL J6 = 0.0F;
    /// Position of first external axis
    ::srci::REAL E1 = 0.0F;
    /// Reserve
    ::srci::WORD E1_Reserve = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalJointPositionExt
struct TelegramRobToPlcCyclicOptionalJointPositionExt {
    /// Position of second external axis
    ::srci::REAL E2 = 0.0F;
    /// Position of third external axis
    ::srci::REAL E3 = 0.0F;
    /// Position of fourth external axis
    ::srci::REAL E4 = 0.0F;
    /// Position of fifth external axis
    ::srci::REAL E5 = 0.0F;
    /// Position of sixth external axis
    ::srci::REAL E6 = 0.0F;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalSubProgramData
struct TelegramRobToPlcCyclicOptionalSubProgramData {
    /// Sub program data size from RobotLibraryConstants.CYCLIC_SUB_PROGRAM_DATA_MAX (was 0..25 with a
    /// warning pragma)
    ::srci::ARRAY<0, 25, ::srci::BYTE> Data;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcCyclicOptionalData
struct TelegramRobToPlcCyclicOptionalData {
    /// Transmit cyclic data from PLC to RC for the usage in a subprogram on the RC called via the
    /// function “CallSubprogram”
    ::srci::TelegramRobToPlcCyclicOptionalSubProgramData SubProgramData;
    /// cartesian position with TCP position (X, Y,Z), rotation (RX, RY, RZ), configuration bytes
    /// (Config, TurnNumber), position of first external axis (E1) and corresponding coordinate systems
    /// (ToolNo, FrameNo)
    ::srci::TelegramRobToPlcCyclicOptionalCartesianPosition CartesianPosition;
    /// axes position with joint values (J1, J2, J3,J4, J5, J6) and position of first external axis (E1)
    ::srci::TelegramRobToPlcCyclicOptionalJointPosition JointPosition;
    /// force with the divided forces in the individual directions (X, Y, Z, RX, RY, RZ)
    ::srci::TelegramRobToPlcCyclicOptionalForce Force;
    /// Transmit actual axes current of individual axes (J1, J2, J3, J4, J5, J6)
    ::srci::TelegramRobToPlcCyclicOptionalCurrent Current;
    /// Set to 1 to define two Sequences in one Telegram. If activated, 2 sequences also has to be
    /// activated in the ClientServer direction.
    ::srci::BYTE TwoSequences = 0;
    /// Transmit the external axis values for an extended cartesian position (E2, E3, E4, E5, E6) When
    /// selected, Tool and Frame will automatically cyclically be sent from client to server.
    ::srci::TelegramRobToPlcCyclicOptionalCartesianPositionExt CartesianPositionExt;
    /// Transmit the external axis values for an extended joint position (E2, E3, E4, E5, E6)
    ::srci::TelegramRobToPlcCyclicOptionalJointPositionExt JointPositionExt;
    /// Transmit actual axes force of individual axes (E1, E2, E3, E4, E5, E6)
    ::srci::TelegramRobToPlcCyclicOptionalCurrentExt ForceExt;
    /// Transmit actual axes current of individual axes (E1, E2, E3, E4, E5, E6)
    ::srci::TelegramRobToPlcCyclicOptionalCurrentExt CurrentExt;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcFooter
struct TelegramRobToPlcFooter {
    /// Reserve
    ::srci::BYTE Reserve = 0;
    /// Life Sign
    ::srci::BYTE LifeSign = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcFragmentHeader
struct TelegramRobToPlcFragmentHeader {
    /// Command Instance Identifier used to assign the CMD payload to a specific CMD instance
    ::srci::UINT CmdID = 0;
    /// Empty reserve byte
    ::srci::BYTE Reserve = 0;
    /// Fragment Action Byte
    ::srci::BYTE FragmentAction = 0;
    /// Append received payload in the receive buffer at this position
    ::srci::UINT PayloadPointer = 0;
    /// Length of the CMD payload
    ::srci::UINT PayloadLength = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcFragment
struct TelegramRobToPlcFragment {
    /// Header
    ::srci::TelegramRobToPlcFragmentHeader Header;
    /// Command
    ::srci::TelegramRobToPlcCommand Command;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcHeader
struct TelegramRobToPlcHeader {
    /// Version of SRCI specification Bit 0-4 : Minor version = Features (0..31) Bit 5-7 : Major version
    /// = Breaking change (0..07)
    ::srci::VersionStruct SRCIVersion;
    /// Connection alive signal
    ::srci::BYTE LifeSign = 0;
    /// Reserved byte
    ::srci::BYTE Reserved = 0;
    /// Initialization and Telegram control state
    ::srci::TelegramState TelegramState = ::srci::TelegramState::UNDEFINED;
    /// Combination of various RA related states.
    ::srci::DWORD StatusRobotArm = 0;
    /// Actual override in percentage encoding
    ::srci::UINT Override = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcSequenceHeader
struct TelegramRobToPlcSequenceHeader {
    /// Telegram Sequence and Acknowledgement number
    ::srci::UINT SEQ_ACK = 0;
    /// Length of the Telegram Sequence excluding this Telegram Sequence Header
    ::srci::UINT PayloadLength = 0;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlcSequence
struct TelegramRobToPlcSequence {
    /// Header
    ::srci::TelegramRobToPlcSequenceHeader Header;
    /// Fragment
    ::srci::ARRAY<0, ::srci::RobotLibraryParameter::FRAGMENT_MAX, ::srci::TelegramRobToPlcFragment> Fragment;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// TelegramRobToPlc
struct TelegramRobToPlc {
    /// Telegram Header
    ::srci::TelegramRobToPlcHeader Header;
    /// Cyclic optional data
    ::srci::TelegramRobToPlcCyclicOptionalData CyclicOptional;
    /// Sequence Data
    ::srci::ARRAY<0, 1, ::srci::TelegramRobToPlcSequence> Sequence;
    /// Footer
    ::srci::TelegramRobToPlcFooter Footer;
};
#pragma pack(pop)

#pragma pack(push, 1)
/// Telegram
struct Telegram {
    /// PLC to Robot
    ::srci::TelegramPlcToRob PlcToRob;
    /// Robot to PLC
    ::srci::TelegramRobToPlc RobToPlc;
};
#pragma pack(pop)

}  // namespace srci
