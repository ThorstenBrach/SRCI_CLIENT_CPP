// SRCI Robot Library - C++ client: enumerations
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/iec/types.hpp"

namespace srci {

/// ArmConfigElbow
enum class ArmConfigElbow : INT {
    /// Use config in position
    USE_CONFIG = 0,
    /// Do not change config with this movement. (default)
    SAME = 1,
    /// Configuration in position is not used but the Robot is free to change config
    FREE = 2,
    /// Set elbow configuration in position to Down
    DOWN = 3,
    /// Set elbow configuration in position to up
    UP = 4,
};

/// ArmConfigShoulder
enum class ArmConfigShoulder : INT {
    /// Use config in position
    USE_CONFIG = 0,
    /// Do not change config with this movement. (default)
    SAME = 1,
    /// Configuration in position is not used but the Robot is free to change config
    FREE = 2,
    /// Set shoulder configuration in position to Back
    BACK = 3,
    /// Set shoulder configuration in position to Front
    FRONT = 4,
};

/// ArmConfigWrist
enum class ArmConfigWrist : INT {
    /// Use config in position
    USE_CONFIG = 0,
    /// Do not change config with this movement. (default)
    SAME = 1,
    /// Configuration in position is not used but the Robot is free to change config
    FREE = 2,
    /// Set wrist configuration in position to Flip
    FLIP = 3,
    /// Set wrist configuration in position to Non-Flip
    NON_FLIP = 4,
};

/// RobotLibraryErrorIdEnum
enum class RobotLibraryErrorIdEnum : WORD {
    NO_ERROR = 0,
    /// START Program fault : Invalid step
    ERR_INVALID_STEP = 1,
    /// Program fault : Invalid library parameter
    ERR_INVALID_LIBRARY_PARA = 2,
    /// Program fault : Invalid axes groups ID
    ERR_INVALID_AXES_GROUP_ID = 3,
    /// Function is not supported
    ERR_FUNCTION_NOT_SUPPORTED = 5,
    /// Program fault : Timeout during command execution
    ERR_TIMEOUT_CMD = 6,
    /// Parameter fault : Invalid command parameter SyncReaction
    ERR_INVALID_PAR_CMD_SYNC_REACTION = 7,
    /// Invalid command parameter - see log file for details (LogLevel Error)
    ERR_INVALID_PAR_CMD = 8,
    /// Synchronisation state prohibits command execution
    ERR_SYNC_STATE_PROHIBITS_COMMAND = 9,
    /// Client Invalid parameter value - LoadNo not available on RC Commands using the parameter
    /// "LoadNo"
    ERR_LOADNO_UNAVAILABLE = 11,
    /// Client Invalid parameter value - WorkAreaNo outside of the allowed range -1..254 Commands using
    /// the parameter "WorkAreaNo"
    ERR_WORKAREANO_RANGE = 12,
    /// Client Invalid parameter value - LoadNo not available on RC Commands using the parameter
    /// "LoadNo"
    ERR_WORKAREANO_UNAVAILABLE = 13,
    /// Client Specified TriggerMode not allowed Commands using the parameter "TriggerMode"
    ERR_TRIGGERMODE_NOT_ALLOWED = 14,
    /// Client Specified Frame calculation mode not valid Commands using the parameter
    /// "FrameCalculationMode"
    ERR_FRAMECALCULATIONMODE_INVALID = 15,
    /// RC tool count higher than PLC tool count -> Synchronization not possible
    ERR_SYNC_TOOL_COUNT_RC_HIGHER_THAN_PLC = 16,
    /// RC load count higher than PLC load count -> Synchronization not possible
    ERR_SYNC_LOAD_COUNT_RC_HIGHER_THAN_PLC = 17,
    /// RC frame count higher than PLC frame count -> Synchronization not possible
    ERR_SYNC_FRAME_COUNT_RC_HIGHER_THAN_PLC = 18,
    /// RC workarea count higher than PLC workarea count -> Synchronization not possible
    ERR_SYNC_WORKAREA_COUNT_RC_HIGHER_THAN_PLC = 19,
    /// END Telegram control does not match the telegram state
    ERR_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE_0xA1 = 161,
    /// Initialization lost for unknown reason. See message log after reinitializing
    ERR_INIT_LOST_UNKNOWN_0xA2 = 162,
    /// Telegram length does not match the length provided in the communication interface.
    ERR_TELEGRAM_LENGTH_MISMATCH_0xA3 = 163,
    /// Incompatible major SRCI version
    ERR_SRCI_MAJOR_VERSION_INCOMPATIBLE_0xA4 = 164,
    /// Lifesign timeout
    ERR_LIFESIGN_TIMEOUT_0xA5 = 165,
    /// The selected optional cyclic data does not fit in the given telegram size
    ERR_CYCLIC_DATA_TOO_LARGE_0xA6 = 166,
    /// The robot interface was reset after being initialized
    ERR_INTERFACE_WAS_RESET_AFTER_INIT_0xA7 = 167,
    /// Telegram sequence timeout
    ERR_TELEGRAM_SEQ_TIMEOUT_0xA8 = 168,
    /// The telegram number changed after initialization
    ERR_TELEGRAM_NO_CHANGED_AFTER_INIT_0xA9 = 169,
    /// Invalid AxesGroupID
    ERR_AXESGROUP_ID_INVALID_0xAA = 170,
    /// Telegram number is invalid. E.g. TwoSequences is only activated in one direction
    ERR_TELEGRAM_NUMBER_INVALID_0xAB = 171,
    /// Telegram Number is not supported
    ERR_TELEGRAM_NUMBER_NOT_SUPPORTED_0xAC = 172,
    /// Server Connection to the communication partner was lost
    ERR_SERVER_CONNECTION_LOST_0xAD = 173,
    /// Table 5-103: Telegram and Initialization State Initialization may fail due to several reasons,
    /// described in the following table. T he failure is signaled using the telegram state byte. 7.1
    /// Table "A" – Command ErrorIDs If an error related to the execution of a function block occurs,
    /// the function block returns an ErrorID to specify the error. The errors are stored in the PLC
    /// message buffer and are displayed on the function block outputs. In the PLC message buffer, they
    /// are dynamically arranged by the client to be displayed as follows: <Origin> <MessageType>
    /// <Command name> <Description> More information about the general message handling mechanism can
    /// be found in 5.5.11 Diagnostics. The following table gives an overview over the existing ErrorIDs
    /// reported by commands and the corresponding description.
    /// ------------------------------------------------------ CLIENT ErrorIDs
    /// ------------------------------------------------------ Client Specified Velocity not valid
    /// Commands using the parameter "Velocity"
    ERR_VELOCITY_INVALID = 33793,
    /// Client Specified Acceleration not valid Commands using the parameter "Acceleration"
    ERR_ACCELERATION_INVALID = 33794,
    /// Client Specified Deceleration not valid Commands using the parameter "Deceleration"
    ERR_DECELERATION_INVALID = 33795,
    /// Client Specified Jerk not valid Commands using the parameter "Jerk"
    ERR_JERK_INVALID = 33796,
    /// Client Invalid parameter value - ConfigMode Elbow Commands using the parameter "ConfigMode"
    ERR_CONFIGMODE_ELBOW_INVALID = 33797,
    /// Client Invalid parameter value - ConfigMode Shoulder Commands using the parameter "ConfigMode"
    ERR_CONFIGMODE_SHOULDER_INVALID = 33798,
    /// Client Invalid parameter value - ConfigMode Wrist Commands using the parameter "ConfigMode"
    ERR_CONFIGMODE_WRIST_INVALID = 33799,
    /// Client Invalid parameter value - TrajectoryMode Commands using the parameter "TrajectoryMode"
    ERR_TRAJECTORYMODE_INVALID = 33801,
    /// Client Invalid parameter value - Override Commands using the parameter "Override"
    ERR_OVERRIDE_INVALID = 33808,
    /// Client Invalid parameter value - AbortingMode. Only 0: Buffer / 1: Abort are valid. Commands
    /// using the parameter "AbortingMode"
    ERR_ABORTINGMODE_INVALID = 33809,
    /// Client Invalid parameter value - ToolNo outside of the allowed range -1..254 Commands using the
    /// parameter "ToolNo"
    ERR_TOOLNO_RANGE = 33810,
    /// Client Invalid parameter value - ToolNo not available on RC Commands using the parameter
    /// "ToolNo"
    ERR_TOOLNO_UNAVAILABLE = 33811,
    /// Client Invalid parameter value - FrameNo outside of the allowed range -1..254 Commands using the
    /// parameter "FrameNo"
    ERR_FRAMENO_RANGE = 33812,
    /// Client Invalid parameter value - FrameNo not available on RC Commands using the parameter
    /// "FrameNo"
    ERR_FRAMENO_UNAVAILABLE = 33813,
    /// Client The array specified for AcyclicData exceeds the supported maximum length of 190 bytes
    /// Command "CallSubprogram"
    ERR_ACYCLICDATA_TOO_LARGE = 33814,
    /// Client The array length specified for ReturnAcyclicData is not sufficient for the returned data.
    /// The data has been truncated Command "CallSubprogram"
    ERR_RETURNACYCLICDATA_TRUNCATED = 33815,
    /// Client Invalid parameter value - LoadNo outside of the allowed range -1..254 All commands
    ERR_LOADNO_RANGE = 33816,
    /// Invalid parameter value - the requested ExportMode does not exist
    ERR_EXPORTMODE_NOT_EXIST = 33817,
    /// Invalid parameter value - the requested ExportName does not exist
    ERR_EXPORTNAME_NOT_EXIST = 33824,
    /// The given ExportName is already exist
    ERR_EXPORTNAME_ALREADY_EXISTS = 33825,
    /// No memory is left for data log
    ERR_DATALOG_NO_MEMORY_LEFT = 33826,
    /// An Error occurred during data loging . Message encludes Error ID
    ERR_DATALOG_ERROR_OCCURRED = 33829,
    /// Internal System Error "Undefined Step"
    ERR_INTERNAL_UNDEFINED_STEP = 34305,
    /// Client Specified ProcessingMode not defined Commands using the parameter "ProcessingMode"
    ERR_PROCESSINGMODE_NOT_DEFINED = 34306,
    /// Client Specified ProcessingMode not allowed Commands using the parameter "ProcessingMode"
    ERR_PROCESSINGMODE_NOT_ALLOWED = 34307,
    /// Client Specified Emitter ID not allowed Commands using the parameter "EmitterID"
    ERR_EMITTERID_NOT_ALLOWED = 34308,
    /// Client Specified Listener ID not allowed Commands using the parameter "ListenerID"
    ERR_LISTENERID_NOT_ALLOWED = 34309,
    /// Client ProcessingMode or SequenceFlag changed during execution Commands using the parameter
    /// "ProcessingMode" or "SequenceFlag"
    ERR_PROCSEQFLAG_CHANGED = 34313,
    /// Specified priority to high
    ERR_PRIORITY_TOO_LOW = 34320,
    /// Specified priority to low
    ERR_PRIORITY_TOO_HIGH = 34321,
    /// Client Commands are not Enabled (First Robot must be initialized) All commands
    ERR_COMMANDS_NOT_ENABLED = 34322,
    /// Client Error received from robot without error ID All commands
    ERR_ROBOT_ERROR_NO_ID = 34323,
    /// Client AxesGroup changed during execution All commands
    ERR_AXESGROUP_CHANGED = 34324,
    /// Internal System Error "Error without Error ID
    ERR_INTERNAL_ERROR_WITHOUT_ID = 34325,
    /// Client Specified SEQ Flag not allowed Commands using the parameter "SequenceFlag"
    ERR_SEQFLAG_NOT_ALLOWED = 34326,
    /// Client AxesGroup cleared during execution All commands
    ERR_AXESGROUP_CLEARED = 34327,
    /// Client No free ACR entry available All commands
    ERR_NO_FREE_ACR_ENTRY = 34328,
    /// Client Sequence flag must be 0 in the selected ProcessingMode Commands using the parameter
    /// "ProcessingMode" or "SequenceFlag"
    ERR_SEQFLAG_INVALID_IN_PROC_MODE = 34341,
    /// Client Specified Listener ID must be > 0 for selected trigger based ProcessingMode Commands
    /// using the parameter "ListenerID"
    ERR_LISTENERID_MUST_BE_GREATER_THAN_ZERO = 34342,
    /// Client Specified Emitter ID must be 0 Commands using the parameter "EmitterID"
    ERR_EMITTERID_MUST_BE_ZERO = 34343,
    /// Client Specified Listener ID must be a positive value (>= 0) Commands using the parameter
    /// "ListenerID"
    ERR_LISTENERID_MUST_BE_POSITIVE = 34357,
    /// ------------------------------------------------------ SERVER ErrorIDs
    /// ------------------------------------------------------ Server Continue not possible - robot is
    /// not enabled Command "GroupContinue"
    ERROR_CONTINUE_NOT_POSSIBLE_BY_NOT_ENABLED = 35841,
    /// Server Continue not possible - robot is not inPrimaryPosition Command "GroupContinue"
    ERROR_CONTINUE_NOT_POSSIBLE_BY_NOT_IN_PRIMARY_POS = 35842,
    /// Server Robot disabled Command "EnableRobot"
    ERR_ROBOT_DISABLED = 35843,
    /// Server Robot disabled due to an error Command "EnableRobot"
    ERR_ROBOT_DISABLED_BY_ERROR = 35844,
    /// Server Not all mandatory commands have been called yet Command "EnableRobot"
    ERR_MANDATORY_CMDS_MISSING = 35845,
    /// Server RI state is NOT_SYNCHRONIZED and the respective syncReaction denies enabling in this
    /// state Command "EnableRobot"
    ERR_RI_NOT_SYNCHRONIZED = 35846,
    /// Server Limit exceeded. Move closer to return position Command "ReturnToPrimary"
    ERR_LIMIT_EXCEEDED_RETURN_POS = 35847,
    /// Server Invalid parameter value - Must switch to T1Ext when changing between AutoExt and T2Ext
    /// Command "SetOperationMode"
    ERR_SET_OPMODE_T1EXT_REQUIRED = 35848,
    /// Server Cannot write to a dynamic frame (frame used by e.g. conveyor tracking) Command
    /// "WriteFrameData"
    ERR_WRITE_DYNAMIC_FRAME = 35849,
    /// Server Continue not possible in manual operation mode Command "GroupContinue"
    ERR_CONTINUE_NOT_POSSIBLE_BY_MANUAL_MODE = 35856,
    /// Server It is not allowed to reference a frame which already references another frame Command
    /// "WriteFrame"
    ERR_FRAME_REFERENCING_INVALID = 35858,
    /// Server The referenced Frame is invalid, dynamic (frame used by e.g. conveyor tracking) or does
    /// not exist Command "WriteFrame"
    ERR_FRAME_INVALID = 35859,
    /// Server Currently used tool ID differs from the tool ID of the target position Command
    /// "ReturnToPrimary"
    ERR_TOOLID_DIFFERS_TARGET = 35860,
    /// Server Writing a Frame during an active movement is not supported by this RC Command
    /// "WriteFrame"
    ERR_WRITE_FRAME_DURING_MOVE = 35861,
    /// Server Writing a Tool during an active movement is not supported by this RC Command
    /// "WriteToolData"
    ERR_WRITE_TOOL_DURING_MOVE = 35862,
    /// Server Writing a Load during an active movement is not supported by this RC Command
    /// "WriteLoadData"
    ERR_WRITE_LOAD_DURING_MOVE = 35863,
    /// Server ManualStep is not allowed in Automatic External Command "EnableRobot"
    ERR_MANUAL_STEP_NOT_ALLOWED = 35872,
    /// Server ManualStep is only allowed when StepMode is active Command "EnableRobot"
    ERR_MANUAL_STEP_ONLY_IN_STEP_MODE_ALLOWED = 35873,
    /// Server The current ToolData has changed and differs from the one when the primary position was
    /// left. Returning is not possible. Command "ReturnToPrimary"
    ERR_TOOLDATA_DIFFERS = 35874,
    /// Server The current LoadData has changed and differs from the one when the primary position was
    /// left. Returning is not possible. Command "ReturnToPrimary"
    ERR_LOADDATA_DIFFERS = 35875,
    /// Server The current FrameData has changed and differs from the one when the primary position was
    /// left. Returning is not possible. Command "ReturnToPrimary"
    ERR_FRAMEDATA_DIFFERS = 35876,
    /// Server The current reference FrameData has changed and differs from the one when the primary
    /// position was left. Returning is not possible. Command "ReturnToPrimary"
    ERR_REF_FRAMEDATA_CHANGED = 35877,
    /// Server The ToolNo differs from the one in the return position. Returning is not possible.
    /// Command "ReturnToPrimary"
    ERR_TOOLNO_DIFFERS_TARGET = 35878,
    /// Server The FrameNo differs from the one in the return position. Returning is not possible.
    /// Command "ReturnToPrimary"
    ERR_FRAMENO_DIFFERS_TARGET = 35879,
    /// Server Continue is not possible while the Robot is interrupting or stopping. Command
    /// "GroupContinue"
    ERR_CONTINUE_WHILE_STOPPING = 35880,
    /// Server Software limits could not be set because values were specified for non-existing axes
    /// Command "WriteSWLimits"
    ERR_SOFTWARE_LIMITS_FOR_NON_EXISTING_AXIS = 35881,
    /// Server RI state is NOT_SYNCHRONIZED and the respective syncReaction denies continue in this
    /// state Command "GroupContinue"
    ERR_RI_NOT_SYNCHRONIZED_CONTINUE_DENIED = 35888,
    /// Server Enable switch must be active to enable the robot Command "EnableRobot"
    ERR_ENABLE_SWITCH_REQUIRED = 35889,
    /// Server Manual step sent while robot not enabled Command "EnableRobot"
    ERR_MANUAL_STEP_WHILE_DISABLED = 35890,
    /// Server Jog not possible during active movement Command "GroupJog"
    ERR_JOG_NOT_ALLOWED_DURING_MOVE = 35891,
    /// Server Target position was commanded for an external axis which does not exist All move commands
    ERR_TARGET_POS_FOR_NON_EXISTING_AXIS = 35892,
    /// Server Jog of axis is not possible. Axis does not exist Command "GroupJog"
    ERR_JOG_AXIS_NOT_EXIST = 35893,
    /// Server Incremental jog is only possible in one axis of rotation Command "GroupJog"
    ERR_INC_JOG_ONE_AXIS_ONLY = 35894,
    /// Server A program for the supplied JobID does not exist. Commands: "CallSubprogram",
    /// "StopSubprogram"
    ERR_JOBID_NOT_EXIST = 35895,
    /// Server A program including motion commands is only allowed to be executed in a sequence buffer
    /// Command "CallSubprogram"
    ERR_ONLY_ALLOWED_IN_SEQ_BUFFER = 35896,
    /// Server A program with the same number is already running. Multiple instances are not supported
    /// Command "CallSubprogram"
    ERR_JOB_ALREADY_RUNNING = 35897,
    /// Server Changing the JobID in PM 3 during runtime of this CMD is not supported. Command
    /// "CallSubprogram"
    ERR_JOBID_CHANGE_PM3_NOT_ALLOWED = 35906,
    /// Server Continue is not possible while the robot is stopping due to GroupInterrupt, GroupStop,
    /// SetSequence, or GroupJog Command "GroupContinue"
    ERR_CONTINUE_DURING_STOPPING = 35907,
    /// Server GroupJog motion was stopped due to the release of the enable switch. Command "GroupJog"
    ERR_JOG_STOPPED_BY_ENABLE_RELEASED = 35922,
    /// Server Setting the limits is not possible because the current robot position is currently
    /// outside of those limits. Command "WriteSWLimits"
    ERR_SWLIMITS_NOT_ALLOWED_ROBOT_IS_OUTSIDE = 35923,
    /// Server Setting the limits is not possible while a motion is active. Command "WriteSWLimits"
    ERR_SWLIMITS_NOT_ALLOWED_DURING_MOVE = 35924,
    /// Position not reachable.
    ERR_POSITION_NOT_REACHABLE = 35925,
    /// Server Change of operation mode by the PLC not possible. The RC must be in an "External"
    /// operation mode Command "SetOperationMode"
    ERR_OPMODE_CHANGE_NOT_POSSIBLE_BY_PLC = 35926,
    /// Server Auxpoint must not be identical to start or end position of the motion Commands:
    /// "MoveCircularAbsolute", "MoveCircularRelative", "MoveCircularCam"
    ERR_AUXPOINT_IDENTICAL_WITH_OTHER_POS = 35927,
    /// Server Auxpoint invalid Commands: "MoveCircularAbsolute", "MoveCircularRelative",
    /// "MoveCircularCam"
    ERR_AUXPOINT_INVALID = 35928,
    /// Server Supplied positions must not be identical or at a larger distance apart Commands:
    /// "CalculateTool", "CalculateFrame"
    ERR_CALC_NOT_POSSIBLE_BY_POS = 35929,
    /// Server Calculation not possible with the given parameters Commands: "CalculateTool",
    /// "CalculateFrame"
    ERR_CALC_NOT_POSSIBLE_BY_PARA = 35936,
    /// Server Positions must not be on one line Commands: "CalculateTool", "CalculateFrame"
    ERR_CALC_NOT_POSSIBLE_BY_POS_ON_LINE = 35937,
    /// Server No solution found for the given CartesianPosition Command "CalculateInverseKinematic"
    ERR_INV_KINEMATIC_NO_SOLUTION = 35938,
    /// Server Solution is outside of the hardware limits Commands: "CalculateInverseKinematic",
    /// "CalculateForwardKinematic"
    ERR_INV_KINEMATIC_SOLUTION_OUTSIDE_SWLIMITS = 35939,
    /// Server The selected parameter is write protected and can thus not be changed Command
    /// "WriteSystemVariable"
    ERR_PARAM_WRITE_PROTECTED = 35940,
    /// Server Number of received positions exceeds the maximum expected number (index out of range)
    /// Commands: "CalculateTool", "CalculateFrame"
    ERR_POS_INDEX_OUT_OF_RANGE = 35941,
    /// Server Number of received positions does not correspond to the required number for the selected
    /// mode Commands: "CalculateTool", "CalculateFrame"
    ERR_POS_INDEX_MISMATCH = 35942,
    /// The defined MaximumDistance to the given target JointPosition has been exceeded. Move closer to
    /// the target or increase the MaximumDistance.
    ERR_MAXIMUM_DISTANCE_EXCEEDED = 35943,
    /// The given JointPosition does not match the RAs safe referencing position.
    ERR_INVALID_SAFEREFERENCE_POSITION = 35944,
    /// The safety sensor did not trigger
    ERR_SAFETY_SENSOR_NOT_TRIGGERED = 35945,
    /// Restart is only possible if the robot is not moving.
    ERR_RESTART_WHILE_ROBOT_MOVING = 35952,
    /// Simultaneous rotational and translational jog is not supported
    ERR_UNSUPPORTED_COMBINED_JOG = 35953,
    /// GroupReset not possible, as not all messages were transmitted yet
    ERR_GROUPRESET_PENDING_MESSAGES = 35954,
    /// Server Invalid parameter value - AccelerationRate Commands using the parameter
    /// "AccelerationRate"
    ERR_INVALID_PARAM_ACCELERATION_RATE = 36097,
    /// Server Invalid parameter value - BlendingMode Commands using the parameter "BlendingMode"
    ERR_INVALID_PARAM_BLENDING_MODE = 36099,
    /// Server Invalid parameter value - BlendingParameter Commands using the parameter
    /// "BlendingParameter"
    ERR_INVALID_PARAM_BLENDING_PARA = 36100,
    /// Server Invalid parameter value - ConfigMode Elbow Commands using the parameter "ConfigMode"
    ERR_INVALID_PARAM_CONFIGMODE_ELBOW = 36101,
    /// Server Invalid parameter value - DecelerationRate Commands using the parameter
    /// "DecelerationRate"
    ERR_INVALID_PARAM_DECELERATION_RATE = 36102,
    /// Server Invalid parameter value - No value greater than zero Commands: "WriteDefaultDynamics",
    /// "WriteReferenceDynamics"
    ERR_INVALID_PARAM_VALUE_ZERO = 36103,
    /// Server Invalid parameter value - FrameNo Commands using the parameter "FrameNo"
    ERR_INVALID_PARAM_FRAMENO = 36104,
    /// Server Invalid parameter value - IncrementalRotation Command "GroupJog"
    ERR_INVALID_PARAM_INC_ROTATION = 36105,
    /// Server Invalid parameter value - IncrementalTranslation Command "GroupJog"
    ERR_INVALID_PARAM_INC_TRANSLATION = 36112,
    /// Server Invalid parameter value - JerkRate Commands using the parameter "JerkRate"
    ERR_INVALID_PARAM_JERK_RATE = 36113,
    /// Server Invalid parameter value - Control Positive and negative jog direction was active at the
    /// same time Command "GroupJog"
    ERR_INVALID_PARAM_JOG_POS_AND_JOG_NEG = 36114,
    /// Server Invalid parameter value - JointPosition Commands using the parameter "JointPosition"
    ERR_INVALID_PARAM_JOINT_POS = 36115,
    /// Server Invalid parameter value - LifesignTimeout Command "ExchangeConfiguration"
    ERR_INVALID_PARAM_LIFE_SIGN_TIMEOUT = 36116,
    /// Server Invalid parameter value - SoftwareLimits all values must not be zero Command
    /// "WriteRobotSWLimits"
    ERR_INVALID_PARAM_SWLIMITS = 36117,
    /// Server Invalid parameter value - LimitValues Command "WriteRobotSWLimits"
    ERR_INVALID_PARAM_LIMITVALUES = 36118,
    /// Server Invalid parameter value - LoadNo Commands using the parameter "LoadNo"
    ERR_INVALID_PARAM_LOADNO = 36119,
    /// Server Invalid parameter value - LogLevel Command "ExchangeConfiguration"
    ERR_INVALID_PARAM_LOG_LEVEL = 36120,
    /// Server Invalid parameter value - Mode Commands using the parameter "Mode"
    ERR_INVALID_PARAM_MODE = 36129,
    /// Server Invalid parameter value - OriMode Commands using the parameter "OriMode"
    ERR_INVALID_PARAM_ORI_MODE = 36130,
    /// Server Invalid parameter value - Override Commands using the parameter "Override"
    ERR_INVALID_PARAM_OVERRIDE = 36131,
    /// Server Invalid parameter value - Position Commands using the parameter "Position"
    ERR_INVALID_PARAM_POSITION = 36132,
    /// Server Invalid parameter value - ReferenceDynamics all values less than zero Command
    /// "WriteReferenceDynamics"
    ERR_INVALID_PARAM_REF_DYNAMICS_LESS_THAN_ZERO = 36133,
    /// Server Invalid parameter value - Acceleration Commands using the parameter "Acceleration"
    ERR_INVALID_PARAM_ACCELERATION = 36134,
    /// Server Invalid parameter value - Deceleration Commands using the parameter "Deceleration"
    ERR_INVALID_PARAM_DECELERATION = 36135,
    /// Server Invalid parameter value - Jerk Commands using the parameter "Jerk"
    ERR_INVALID_PARAM_JERK = 36136,
    /// Server Invalid parameter value - Velocity Commands using the parameter "Velocity"
    ERR_INVALID_PARAM_VELOCITY = 36137,
    /// Server Invalid parameter value - ReturnMode Command "ReturnToPrimary"
    ERR_INVALID_PARAM_RETURN_MODE = 36144,
    /// Server Invalid parameter value - TargetSequence Command "SetSequence"
    ERR_INVALID_PARAM_TARGET_SEQUENCE = 36145,
    /// Server Invalid parameter value - OperationMode Command "SetOperationMode"
    ERR_INVALID_PARAM_OPERATION_MODE = 36146,
    /// Server Invalid parameter value - SyncReaction Command "LRob_ExchangeConfiguration"
    ERR_INVALID_PARAM_SYNC_REACTION = 36147,
    /// Server Invalid parameter value - Time Commands using the parameter "Time"
    ERR_INVALID_PARAM_TIME = 36148,
    /// Server Invalid parameter value - ToolNo Commands using the parameter "ToolNo"
    ERR_INVALID_PARAM_TOOLNO = 36149,
    /// Server Invalid parameter value - TrajectoryMode Command "ReturnToPrimary"
    ERR_INVALID_PARAM_TRAJECTORY_MODE = 36150,
    /// Server Invalid parameter value - TurnMode Commands using the parameter "TurnMode"
    ERR_INVALID_PARAM_TURN_MODE = 36151,
    /// Server Invalid parameter value - VelocityRate Commands using the parameter "VelocityRate"
    ERR_INVALID_PARAM_VELOCITY_MODE = 36152,
    /// Server Invalid parameter value - WaitForNrOfCmd Command "LRob_ExchangeConfiguration"
    ERR_INVALID_PARAM_WAIT_FOR_NR_OF_CMD = 36153,
    /// Server Invalid parameter value - ConfigMode Shoulder Commands using the parameter "ConfigMode"
    ERR_INVALID_PARAM_CONFIG_MODE_SHOULDER = 36160,
    /// Server Invalid parameter value - ConfigMode Wrist Commands using the parameter "ConfigMode"
    ERR_INVALID_PARAM_CONFIG_MODE_WRIST = 36161,
    /// Server Invalid parameter value - StepMode Commands using the parameter "StepMode"
    ERR_INVALID_PARAM_STEP_MODE = 36162,
    /// Server The supplied StopMode is not valid. Use 0, 1, or 2 Command "StopSubprogram"
    ERR_STEP_MODE_NOT_VALID = 36163,
    /// Server When StopMode 2: (Stop all subprograms) is selected, the TargetID must be -1. Command
    /// "StopSubprogram"
    ERR_STOP_MODE_2_TARGETID_NEG1 = 36164,
    /// Server When StopMode 0: (Stop via JobID) is selected, the TargetID must NOT be -1. Command
    /// "StopSubprogram"
    ERR_STOP_MODE_0_TARGETID_NOT_NEG1 = 36165,
    /// Server When StopMode 1: (Stop via InstanceID) is selected, the TargetID must NOT be -1. Command
    /// "StopSubprogram"
    ERR_STOP_MODE_1_TARGETID_NOT_NEG1 = 36166,
    /// Server Invalid parameter value - Index out of range All Commands
    ERR_INVALID_PARAM_INDEX_OUT_OF_RANGE = 36167,
    /// Server Invalid parameter value - Same index was used multiple times Commands:
    /// "WriteDigitalOutputs", "WriteIntegers", "WriteReals", "WriteAnalogOutputs", "ReadDigitalInputs",
    /// "ReadDigitalOutputs", "ReadIntegers", "ReadReals"
    ERR_INVALID_PARAM_SAME_INDEX_MULTIPLE_TIMES = 36168,
    /// Server Invalid parameter value - Specified mass greater than the maximum RA payload. Command
    /// "WriteLoad"
    ERR_INVALID_PARAM_MASS_EXCEEDS_PAYLOAD = 36169,
    /// Server Invalid parameter value - At least one index must not be 0 and result in a read/write
    /// operation. Commands: "WriteDigitalOutputs", "WriteIntegers", "WriteReals", "WriteAnalogOutputs",
    /// "ReadDigitalInputs", "ReadDigitalOutputs", "ReadIntegers", "ReadReals"
    ERR_INVALID_PARAM_AT_LEAST_ONE_INDEX_REQUIRED = 36176,
    /// Server Invalid parameter value - MessageLevel must be between 0-28 Command "ReadMessages"
    ERR_INVALID_PARAM_MESSAGE_LEVEL = 36177,
    /// Server Invalid parameter value - CircPlane does not match CircMode Commands:
    /// "MoveCircularAbsolute", "MoveCircularRelative", "MoveCircularCam"
    ERR_INVALID_PARAM_CIRCPLANE_MISMATCH_CIRCMODE = 36193,
    /// Server Invalid parameter value - CircMode outside of the allowed range 0..3 Commands:
    /// "MoveCircularAbsolute", "MoveCircularRelative", "MoveCircularCam"
    ERR_INVALID_PARAM_CIRCMODE_OUT_OF_RANGE = 36194,
    /// Server Invalid parameter value - Tolerance must only be used for CircMode 1 Commands:
    /// "MoveCircularAbsolute", "MoveCircularRelative", "MoveCircularCam"
    ERR_INVALID_PARAM_TOLERANCE_ONLY_CIRCMODE_1 = 36195,
    /// Server Invalid parameter value - Angle must only be used for CircMode 2 Commands:
    /// "MoveCircularAbsolute", "MoveCircularRelative", "MoveCircularCam"
    ERR_INVALID_PARAM_ANGLE_ONLY_CIRCMODE_2 = 36196,
    /// Server Invalid parameter value - PathChoice outside of the allowed range 0..1 Commands
    ERR_INVALID_PARAM_PATH_CHOICE_OUT_OF_RANGE = 36197,
    /// Server Invalid parameter value - Mode outside of the allowed range 0..4 Command "ShiftPosition"
    ERR_INVALID_PARAM_SHIFT_MODE_OUT_OF_RANGE = 36198,
    /// Server Invalid parameter value - RotationAngle only allowed in mode 3 Command "ShiftPosition"
    ERR_INVALID_PARAM_ROTATION_ANGLE_ONLY_MODE_3 = 36199,
    /// Server Invalid parameter value - TransformationParameter_2 value does not match the selected
    /// mode Command "ShiftPosition"
    ERR_INVALID_PARAM_TRANSFORMATION_PARAM_2_INVALID = 36200,
    /// Server Invalid parameter value - ToolNo outside of the allowed range 0..254 or does not exist on
    /// the RC Commands: "CalculateTool", "CalculateFrame"
    ERR_INVALID_PARAM_TOOLNO_OUT_OF_RANGE = 36201,
    /// Server Invalid parameter value - FrameNo outside of the allowed range 0..254 or does not exist
    /// on the RC Command "CalculateCartesianPosition"
    ERR_INVALID_PARAM_FRAMENO_OUT_OF_RANGE = 36208,
    /// Server Invalid parameter value - TargetToolNo outside of the allowed range 0..254 or does not
    /// exist on the RC Command "CalculateCartesianPosition"
    ERR_INVALID_PARAM_TARGET_TOOLNO_OUT_OF_RANGE = 36209,
    /// Server Invalid parameter value - TargetFrameNo outside of the allowed range 0..254 or does not
    /// exist on the RC Command "CalculateCartesianPosition"
    ERR_INVALID_PARAM_TARGET_FRAMENO_OUT_OF_RANGE = 36210,
    /// Server Invalid parameter value - ToolNo outside of the allowed range 0..254 or does not exist on
    /// the RC Command "CalculateCartesianPosition"
    ERR_INVALID_PARAM_ERR_TOOLNO_INVALID = 36211,
    /// Server Invalid parameter value - ParameterID does not exist on the RC Commands:
    /// "ReadSystemVariable", "WriteSystemVariable"
    ERR_INVALID_PARAM_PARAMETER_ID_INVALID = 36212,
    /// Server Invalid parameter value - SubParameterID does not exist on the RC for the supplied
    /// ParameterID Commands: "ReadSystemVariable", "WriteSystemVariable"
    ERR_INVALID_PARAM_SUB_PARAMETER_ID_INVALID = 36213,
    /// Server Invalid parameter value - SubParameterID must be 0 for a parameter without subparameters
    /// Commands: "ReadSystemVariable", "WriteSystemVariable"
    ERR_INVALID_PARAM_SUB_PARAMETER_MUST_BE_ZERO = 36214,
    /// Server Invalid parameter value - SubParameterID must not be 0 for a parameter with subparameters
    /// Commands: "ReadSystemVariable", "WriteSystemVariable"
    ERR_INVALID_PARAM_SUB_PARAMETER_MUST_NOT_BE_ZERO = 36215,
    /// Server Invalid parameter value - DataType outside of the allowed range 1..13 Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_TYPE_OUT_OF_RANGE = 36216,
    /// Server Invalid parameter value - DataType does not match the data type of the parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_TYPE_MISMATCH = 36217,
    /// Server Invalid parameter value - Data_0 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_0_INVALID = 36224,
    /// Server Invalid parameter value - Data_1 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_1_INVALID = 36225,
    /// Server Invalid parameter value - Data_2 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_2_INVALID = 36226,
    /// Server Invalid parameter value - Data_3 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_3_INVALID = 36227,
    /// Server Invalid parameter value - Data_4 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_4_INVALID = 36228,
    /// Server Invalid parameter value - Data_5 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_5_INVALID = 36229,
    /// Server Invalid parameter value - Data_6 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_6_INVALID = 36230,
    /// Server Invalid parameter value - Data_7 contains invalid data for the target parameter Command
    /// "WriteSystemVariable"
    ERR_INVALID_PARAM_DATA_7_INVALID = 36231,
    /// Server Invalid parameter value - ReferenceFrame outside of the allowed range 0..254 or does not
    /// exist on the RC Command "CalculateFrame"
    ERR_INVALID_PARAM_REFERENCE_FRAME_OUT_OF_RANGE = 36232,
    /// Server Optional parameter value not supported - DecelerationRate Commands using the parameter
    /// "DecelerationRate"
    ERR_OPTIONAL_PARAM_DECELERATION_RATE_NOT_SUPPORTED = 36355,
    /// Server Optional parameter value not supported - JerkRate Commands using the parameter "JerkRate"
    ERR_OPTIONAL_PARAM_JERK_RATE_NOT_SUPPORTED = 36356,
    /// Server Optional parameter value not supported - BlendingMode Commands using the parameter
    /// "BlendingMode"
    ERR_OPTIONAL_PARAM_BLENDING_MODE_NOT_SUPPORTED = 36357,
    /// Server Optional parameter value not supported - Time Commands using the parameter "Time"
    ERR_OPTIONAL_PARAM_TIME_NOT_SUPPORTED = 36358,
    /// Server Optional parameter value not supported - Position Commands using the parameter "Position"
    ERR_OPTIONAL_PARAM_POSITION_NOT_SUPPORTED = 36359,
    /// Server Optional parameter value not supported - OriMode Commands using the parameter "OriMode"
    ERR_OPTIONAL_PARAM_ORI_MODE_NOT_SUPPORTED = 36360,
    /// Server Optional parameter value not supported - ConfigMode Commands using the parameter
    /// "ConfigMode"
    ERR_OPTIONAL_PARAM_CONFIG_MODE_NOT_SUPPORTED = 36361,
    /// Server Optional parameter value not supported - TurnMode Commands using the parameter "TurnMode"
    ERR_OPTIONAL_PARAM_TURN_MODE_NOT_SUPPORTED = 36368,
    /// Server Optional parameter value not supported - TrajectoryMode Command "ReturnToPrimary"
    ERR_OPTIONAL_PARAM_TRAJECTORY_MODE_NOT_SUPPORTED = 36369,
    /// Server Optional parameter value not supported - OperationMode Command "SetOperationMode"
    ERR_OPTIONAL_PARAM_OPERATION_MODE_NOT_SUPPORTED = 36370,
    /// Server Optional parameter value not supported - IncrementalRotation Command "GroupJog"
    ERR_OPTIONAL_PARAM_INC_ROTATION_NOT_SUPPORTED = 36371,
    /// Server Optional parameter value not supported - IncrementalTranslation Command "GroupJog"
    ERR_OPTIONAL_PARAM_INC_TRANSLATION_NOT_SUPPORTED = 36372,
    /// Server Optional parameter value not supported - StepMode Exact Stop Command "EnableRobot"
    ERR_OPTIONAL_PARAM_STEP_MODE_EXACT_STOP_NOT_SUPPORTED = 36374,
    /// Server Optional parameter value not supported - StepMode Blending Command "EnableRobot"
    ERR_OPTIONAL_PARAM_STEP_MODE_BLENDING_NOT_SUPPORTED = 36375,
    /// Only identical config modes for shoulder, elbow and wrist are supported.
    ERR_CONFIG_MODES_MUST_BE_IDENTICAL = 36377,
    /// Server Optional parameter value not supported - ModifiedConvention Command "ReadDHParameter"
    ERR_OPTIONAL_PARAM_MODIFIED_CONVENTION_NOT_SUPPORTED = 36384,
    /// Server Optional parameter value not supported - WaitAtBlendingPoint Command "ExchangeConfig"
    ERR_OPTIONAL_PARAM_WAIT_AT_BLENDING_POINT_NOT_SUPPORTED = 36385,
    /// Server Optional parameter not supported - Angle Commands: "MoveCircularAbsolute",
    /// "MoveCircularRelative", "MoveCircularCam"
    ERR_OPTIONAL_PARAM_ANGLE_NOT_SUPPORTED = 36387,
    /// Server Optional parameter not supported - PathChoice Commands: "MoveCircularAbsolute",
    /// "MoveCircularRelative", "MoveCircularCam"
    ERR_OPTIONAL_PARAM_PATH_CHOICE_NOT_SUPPORTED = 36388,
    /// Server Optional parameter not supported - Tolerance Commands: "MoveCircularAbsolute",
    /// "MoveCircularRelative", "MoveCircularCam"
    ERR_OPTIONAL_PARAM_TOLERANCE_NOT_SUPPORTED = 36389,
    /// Server Optional parameter not supported - TransformationParameter_2 Command "ShiftPosition"
    ERR_OPTIONAL_PARAM_TRANSFORMATION_PARAM2_NOT_SUPPORTED = 36390,
    /// Server Optional parameter not supported - RotationAngle Command "ShiftPosition"
    ERR_OPTIONAL_PARAM_ROTATION_ANGLE_NOT_SUPPORTED = 36391,
    /// Server Optional parameter value not supported - Mode Commands: "CalculateTool", "CalculateFrame"
    ERR_OPTIONAL_PARAM_VALUE_NOT_SUPPORTED = 36392,
    /// Server Optional parameter not supported - ExternalTCP Commands: "CalculateTool",
    /// "CalculateFrame"
    ERR_OPTIONAL_PARAM_EXTERNAL_TCP_NOT_SUPPORTED = 36386,
    /// Server Optional parameter not supported - RelativePosition Commands using the parameter
    /// "RelativePosition"
    ERR_OPTIONAL_PARAM_RELATIVE_POS_NOT_SUPPORTED = 36400,
    /// Optional parameter not supported - Maximum Distance
    ERR_OPTIONAL_PARAM_MAXIMUM_DISTANCE_NOT_SUPPORTED = 36401,
    /// Optional parameter value not supported - CircMode
    ERR_OPTIONAL_PARAM_CIRCMODE_VALUE_NOT_SUPPORTED = 36402,
    /// Optional parameter not supported - IX
    ERR_OPTIONAL_PARAM_IX_NOT_SUPPORTED = 36403,
    /// Optional parameter not supported - IY
    ERR_OPTIONAL_PARAM_IY_NOT_SUPPORTED = 36404,
    /// Optional parameter not supported - IZ
    ERR_OPTIONAL_PARAM_IZ_NOT_SUPPORTED = 36405,
    /// Optional parameter not supported - RX
    ERR_OPTIONAL_PARAM_RX_NOT_SUPPORTED = 36406,
    /// Optional parameter not supported - RY
    ERR_OPTIONAL_PARAM_RY_NOT_SUPPORTED = 36407,
    /// Optional parameter not supported - RZ
    ERR_OPTIONAL_PARAM_RZ_NOT_SUPPORTED = 36408,
    /// Optional parameter not supported - IncrementalJog
    ERR_OPTIONAL_PARAM_INCREMENTAL_JOG_NOT_SUPPORTED = 36409,
    /// Server Specified Emitter ID must not be 0 Commands using the parameter "EmitterID"
    ERR_EMITTER_ID_MUST_NOT_BE_ZERO = 36612,
    /// Server Invalid parameter value - Execution mode All Commands
    ERR_INVALID_PARAM_EXECUTION_MODE = 36624,
    /// Server Command not implemented All Commands
    ERR_CMD_NOT_IMPLEMENTED = 36625,
    /// Server Only one instance of this command is allowed Commands: "EnableRobot", "GroupJog",
    /// "ReturnToPrimary", "ExchangeConfig"
    ERR_CMD_ONLY_ONE_INSTANCE_ALLOWED = 36626,
    /// Server Command requires an active interrupt or idle state to be executed Commands: "GroupJog",
    /// "ReturnToPrimary"
    ERR_CMD_REQUIRES_INTERRUPT_OR_IDLE_STATE = 36627,
    /// Server Command cannot be executed during active interrupt Command "ReturnToPrimary"
    ERR_CMD_NOT_ALLOWED_DURING_ACTIVE_INTERRUPT = 36628,
    /// Server Secondary sequence is blocked by command (e.g. GroupJog, ReturnToPrimary). No other
    /// commands may be buffered in secondary sequence All commands processed in secondary sequence
    ERR_SECONDARY_SEQUENCE_BLOCKED_BY_CMD = 36629,
    /// Server The secondary sequence is not active. Commands may only be buffered in this sequence if
    /// it is active Commands using the parameter "SequenceFlag"
    ERR_SECONDARY_SEQUENCE_NOT_ACTIVE = 36630,
    /// Server Secondary sequence is not empty. The command requires the secondary sequence to be empty
    /// Commands: "GroupJog", "ReturnToPrimary"
    ERR_SECONDARY_SEQUENCE_NOT_EMPTY = 36631,
    /// Server Transaction not possible in the state machine All commands
    ERR_TRANSACTION_NOT_POSSIBLE_IN_STATE_MACHINE = 36632,
    /// Server Cannot execute command because current operation mode is local. Commands that are not
    /// available in local modes
    ERR_CMD_NOT_POSSIBLE_BY_OP_MODE_LOCAL = 36633,
    /// Server Command type out of range All commands
    ERR_CMD_TYPE_OUT_OF_RANGE = 36640,
    /// Server Execution of this CMD is not possible while CallSubprogram is in progress in the sequence
    /// Commands: "SetSequence", "GroupJog"
    ERR_CMD_NOT_POSSIBLE_DURING_CALL_SUB_PROGRAM = 36641,
    /// Server Operation not possible. See MessageLog for further information All commands
    ERR_OPERATION_NOT_POSSIBLE_SEE_LOG = 36662,
    /// Server An RC internal error occurred during execution of this command. Check the message log for
    /// additional information All commands
    ERR_INTERNAL_ERROR_DURING_CMD = 36863,
    /// 7.2 Table "B" – RI ErrorIDs RI errors can occur on the PLC as well as on the RC. In the event of
    /// an RI error on the PLC, the corresponding ErrorID is written to the PLC message buffer
    /// independent of the function call "ReadMessages". In the event of an RI error on the RC, the
    /// ErrorID is transmitted via the function block "ReadMessages" and is also stored in PLC message
    /// buffer. In the PLC message buffer, they are dynamically arranged by the client to be displayed
    /// as follows: <Origin> <MessageType> <Description> More information about the general message
    /// handling mechanism can be found in 5.5.11 Diagnostics. The following table gives an overview
    /// over the existing "ErrorIDs" reported via RI errors and the corresponding description.
    /// ------------------------------------------------------ Client ErrorIDs
    /// ------------------------------------------------------ Client Wrong Telegram State (Two
    /// Sequences not in both directions active)
    ERR_WRONG_TELEGRAM_STATE = 32769,
    /// Client Acyclic area client to server too small
    ERR_ACYCLIC_AREA_TO_SMALL_PLC_TO_ROB = 32770,
    /// Client Acyclic area server to client too small
    ERR_ACYCLIC_AREA_TO_SMALL_ROB_TO_PLC = 32771,
    /// Client Lifesign timeout
    ERR_LIFESIGN_TIMEOUT_0x8004 = 32772,
    /// Client Telegram sequence timeout
    ERR_TELEGRAM_SEQ_TIMEOUT_0x8005 = 32773,
    /// Client Assigned AxesGroup not valid
    ERR_AXESGROUP_INVALID = 32775,
    /// Client Assigned periphery not valid
    ERR_PERIPHERY_INVALID = 32776,
    /// Client Invalid state of the robot (more than 1 CMD active)
    ERR_INVALID_ROBOT_STATE = 32777,
    /// Client Telegram Number changed after initialization. Reinitialize by disabling and enabling the
    /// RobotTask.
    ERR_TELEGRAM_NUMBER_CHANGED_AFTER_INIT = 32787,
    /// Client Telegram control does not match the telegram state
    ERR_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE_0x80A1 = 32929,
    /// Client Initialization lost for unknown reason. See message log after reinitializing
    ERR_INIT_LOST_UNKNOWN_0x80A2 = 32930,
    /// Client Telegram length does not match the length provided in the communication interface, or the
    /// communication interface is too small.
    ERR_TELEGRAM_LENGTH_MISMATCH_0x80A3 = 32931,
    /// Client Incompatible major SRCI version
    ERR_SRCI_MAJOR_VERSION_INCOMPATIBLE_0x80A4 = 32932,
    /// Client Lifesign timeout
    ERR_LIFESIGN_TIMEOUT_0x80A5 = 32933,
    /// Client The selected optional cyclic data does not fit in the given telegram size
    ERR_CYCLIC_DATA_TOO_LARGE_0x80A6 = 32934,
    /// Client The robot interface was reset after being initialized
    ERR_INTERFACE_WAS_RESET_AFTER_INIT_0x80A7 = 32935,
    /// Client Telegram sequence timeout
    ERR_TELEGRAM_SEQ_TIMEOUT_0x80A8 = 32936,
    /// Client The telegram number changed after initialization
    ERR_TELEGRAM_NO_CHANGED_AFTER_INIT_0x80A9 = 32937,
    /// Client Error: Invalid AxesGroupID
    ERR_AXESGROUP_ID_INVALID_0x80AA = 32938,
    /// Client Telegram number is invalid. E.g. TwoSequences is only activated in one direction
    ERR_TELEGRAM_NUMBER_INVALID_0x80AB = 32939,
    /// Client Telegram Number is not supported
    ERR_TELEGRAM_NUMBER_NOT_SUPPORTED_0x80AC = 32940,
    /// Server The ACR is full. RA is disabled
    ERR_ACR_REGISER_IS_FULL = 35329,
    /// Server The execution of a mandatory command has been stopped. Exchange config must run for the
    /// system to run
    ERR_MANDATORY_CMD_STOPPED = 35330,
    /// Server Inconsistent data received. Make sure the complete telegram data is sent to RC in one
    /// frame.
    ERR_INCONSISTENT_DATA_RECEIVED = 35331,
    /// Client Connection to the communication partner was lost
    ERR_CONNECTION_LOST = 35501,
    /// Client Fatal Error occurred. Reinitialization of Robot_Task is required
    ERR_FATAL_ERROR_REINIT_REQUIRED = 36865,
    /// ------------------------------------------------------ SERVER ErrorIDs
    /// ------------------------------------------------------ Server Internal error
    ERR_INTERNAL_ERROR = 39425,
    /// Server Internal error in deserialize
    ERR_DESERIALIZE_ERROR = 39426,
    /// Server CMD ID out of range 1.ACR_Length
    ERR_CMD_ID_OUT_OF_RANGE = 39427,
    /// Server Invalid fragment length
    ERR_FRAGMENT_LENGTH_INVALID = 39428,
    /// Server Command priority or type changed during runtime
    ERR_CMD_PRIORITY_CHANGED = 39429,
    /// Server Tried to reset a non-empty ACR entry
    ERR_TRIED_TO_RESET_NONEMPTY_ACR_REGISTER = 39430,
    /// Server Error: Invalid Sequence payload length (e.g., sequence payload length is specified 999
    /// even if telegram length is only 100.)
    ERR_SEQUENCE_PAYLOAD_INVALID_LENGTH = 39431,
    /// Server Invalid ActionByte
    ERR_ACTION_BYTE_INVALID = 39432,
    /// Server Invalid Command payload length
    ERR_CMD_PAYLOAD_LENGTH_INVALID = 39433,
    /// Server Error: Invalid Command payload pointer (e.g., Out of bounds)
    ERR_CMD_PAYLOAD_POINTER_INVALID = 39440,
    /// Server Illegal Execution Mode change
    ERR_EXEC_MODE_CHANGE_ILLEGAL = 39444,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_EMITTERID_EQUALS_LISTENERID = 36178,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_EMITTERID_INCOMPATIBLE_ACTION = 36179,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_TRIGGER_MODE_UNKNOWN = 36180,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_BIT_INDEX_OUT_OF_RANGE = 36181,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_LISTENERID_INCOMPATIBLE_TRIGGER = 36182,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_TRIGGER_PARAMETER_OUT_OF_RANGE = 36183,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_TRIGGER_START_BEHIND_END = 36184,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_TRIGGER_ERROR_MODE_UNKNOWN = 36185,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_REACTION_MODE_UNKNOWN = 36192,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_LOAD_IX_OUT_OF_RANGE = 36233,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_LOAD_IY_OUT_OF_RANGE = 36240,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_LOAD_IZ_OUT_OF_RANGE = 36241,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_LOAD_RX_OUT_OF_RANGE = 36242,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_LOAD_RY_OUT_OF_RANGE = 36243,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_LOAD_RZ_OUT_OF_RANGE = 36244,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_SERVER_LOG_ID_UNKNOWN = 36245,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_SERVER_LOG_START_LINE_UNKNOWN = 36246,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_SERVER_LOG_CONTEXT_FILTER_UNKNOWN = 36247,
    /// table 7-1 (missing in the library)
    ERR_INVALID_PARAM_CIRCMODE_UNKNOWN = 36248,
};

/// RobotLibraryInfoIdEnum
enum class RobotLibraryInfoIdEnum : WORD {
    NO_INFO = 0,
    /// /7.5 Table "E" – Command InfoIDs If an info event related to the execution of a function block
    /// occurs, the function block returns an InfoID to specify the event. The info events are stored in
    /// the PLC message buffer and are displayed on the function block outputs. In the PLC message
    /// buffer, they are dynamically arranged by the client to be displayed as follows: <Origin>
    /// <MessageType> <Command name> <Description> More information about the general message handling
    /// mechanism can be found in 5.5.11 Diagnostics. The following table gives an overview over the
    /// existing InfoIDs reported by commands and the corresponding description. Server Collision
    /// detected Motion commands
    INFO_COLLISION_DETECTED = 27649,
    /// Server Error occurred during motion. Check the message buffer for more information Motion
    /// commands
    INFO_MOTION_ERROR = 27650,
    /// Server Target position not reachable Motion commands
    INFO_TARGET_POS_UNREACHABLE = 27651,
    /// Server Software limits reached Motion commands
    INFO_SW_LIMITS_REACHED = 27652,
    /// Server Abortion of this command was requested by a GroupStop All sequence related commands
    INFO_ABORT_BY_GROUP_STOP = 27653,
    /// Server Abortion of this command was requested by another motion command All sequence related
    /// commands
    INFO_ABORT_BY_MOTION_CMD = 27654,
    /// Server Reading the currently used software limits. Updated software limits are active after
    /// restart. Command "ReadRobotSWLimits"
    INFO_READ_SW_LIMITS = 27655,
    /// Server No SubProgram was stopped because none was active Command "StopSubprogram"
    INFO_NO_ACTIVE_SUBPROGRAM = 27657,
    /// Server A program for the supplied JobID is not running or does not exist. Command
    /// "StopSubprogram"
    INFO_JOBID_NOT_RUNNING = 27665,
    /// Server A program for the supplied InstanceID is not running or does not exist. Command
    /// "StopSubprogram"
    INFO_INSTANCEID_NOT_RUNNING = 27666,
    /// Server The robot is waiting at the blending zone. Motion commands
    INFO_WAITING_AT_BLEND_ZONE = 27667,
    /// Server Jog motion was interrupted by GroupStop Command "GroupJog"
    INFO_JOG_INTERRUPTED_BY_GROUP_STOP = 27668,
    /// Server Jog motion was interrupted by RA sequence state INTERRUPTED Command "GroupJog"
    INFO_JOG_INTERRUPTED_BY_RA_STATE = 27669,
    /// Server Manual start is ignored when the sequence is empty Command "EnableRobot"
    INFO_MANUAL_START_IGNORED_DURING_EMPTY_SEQ = 27673,
    /// Server Invalid parameter value - A value was given for index 0. Index 0 is not writeable. Remove
    /// the value or change the index. Commands: "WriteIntegers", "WriteReals", "WriteAnalogOutputs",
    /// "ReadDigitalInputs", "ReadDigitalOutputs", "ReadIntegers", "ReadReals"
    INFO_PARAM_INDEX_ZERO_NOT_WRITEABLE = 27985,
    /// Server Invalid parameter value OutputBitmask - No bitmask was given for a non zero index. Set
    /// the index to zero, or set a valid bitmask. Command "WriteDigitalOutputs"
    INFO_PARAM_OUTPUT_BITMASK_INVALID_FOR_NON_ZERO_INDEX = 27986,
    /// Server Invalid parameter value OutputBitmask - A bitmask was given for a zero index. Set the
    /// bitmask to zero, or set a non zero index. Command "WriteDigitalOutputs"
    INFO_PARAM_OUTPUT_BITMASK_INVALID_FOR_ZERO_INDEX = 27987,
    /// Server Command interrupted due to RA sequence state INTERRUPTED All sequence related commands
    INFO_CMD_INTERRUPTED_BY_RA_STATE = 28417,
    /// Server Command interrupted due to RA power state NOT_ENABLED All sequence related commands
    INFO_CMD_INTERRUPTED_BY_RA_NOT_ENABLED = 28418,
    /// Server Command interrupted due to RA sequence state INTERRUPTED while single step mode is active
    /// All sequence related commands
    INFO_CMD_INTERRUPTED_BY_RA_SEQ_STATE_DURING_STEP_MODE = 28419,
    /// Server Internal code used to reset warnings All commands
    INFO_RESET_WARNINGS_BY_INTERNAL_CODE = 255,
    /// 7.6 Table "F" – RI InfoIDs RI info events can occur on the PLC as well as on the RC. In the
    /// event of an RI info on the PLC, the corresponding InfoID is written to the PLC message buffer
    /// independent of the function call "ReadMessages". In the event of an RI info on the RC, the
    /// InfoID is transmitted via the function block "ReadMessages" and is also stored in PLC message
    /// buffer. In the PLC message buffer, they are dynamically arranged by the client to be displayed
    /// as follows: <Origin> <MessageType> <Description> More information about the general message
    /// handling mechanism can be found in 5.5.11 Diagnostics. The following table gives an overview
    /// over the existing InfoIDs reported via RI info events and the corresponding description. Client
    /// Lifesign smaller than lower limit. It has been increased to 10ms.
    INFO_LIFESIGN_TIMEOUT_TO_SMALL_AND_SET_TO_10MS = 24577,
    /// Client ReceiveExtendedCartesianPosition cannot be used without ReceiveCartesianPos. RecCarPos is
    /// automatically activated.
    INFO_RECV_EXT_CART_POS_NOT_USABLE_WITH_RECV_CART_POS = 24578,
    /// Client ReceiveExtendedJointPosition cannot be used without ReceiveJointPosition. RecJointPos is
    /// automatically activated.
    INFO_RECV_EXT_JOINT_POS_NOT_USABLE_WITH_RECV_JOINT_POS = 24579,
    /// Client Synchronization of tool data is disabled, and the data is different on the RC. Tool =
    /// "NUMBER" (Please Enter a valid SyncMode)
    INFO_SYNC_TOOL_DATA_DISABLED = 24596,
    /// Client Change the Syncmode to Negative only works on Startup with PLC (TOOL)
    INFO_CHANGE_TOOL_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED = 24597,
    /// Client Synchronization of frame data is disabled, and the data is different on the RC. Frame =
    /// "NUMBER" (Please Enter a valid SyncMode)
    INFO_SYNC_FRAME_DATA_DISABLED = 24608,
    /// Client Change the Syncmode to Negative only works on Startup with PLC (FRAME)
    INFO_CHANGE_FRAME_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED = 24609,
    /// Client Synchronization of load data is disabled, and the data is different on the RC. Load =
    /// "NUMBER" (Please Enter a valid SyncMode)
    INFO_SYNC_LOAD_DATA_DISABLED = 24614,
    /// Client Change the Syncmode to Negative only works on Startup with PLC (LOAD)
    INFO_CHANGE_LOAD_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED = 24615,
    /// Client Synchronization of work area data is disabled, and the data is different on the RC.
    /// WorkArea = "NUMBER" (Please Enter a valid SyncMode)
    INFO_SYNC_WORK_AREA_DISABLED = 24626,
    /// Client Change the Syncmode to Negative only works on Startup with PLC (WORKAREA)
    INFO_CHANGE_WORK_AREA_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED = 24627,
    /// Client Synchronization of Software Limits data is disabled, and the data is different on the RC.
    INFO_SYNC_SWLIMIT_DISABLED = 24630,
    /// Client Change the Syncmode to Negative only works on Startup with PLC (SW LIMITS)
    INFO_CHANGE_SWLIMITS_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED = 24631,
    /// Client Synchronization of default dynamics data is disabled, and the data is different on the
    /// RC.
    INFO_SYNC_DEFAULT_DYNAMICS_DISABLED = 24640,
    /// Client Change the Syncmode to Negative only works on Startup with PLC (DEFAULT DYNAMICS)
    INFO_CHANGE_DEFAULT_DYNAMICS_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED = 24641,
    /// Client Synchronization of reference dynamics data is disabled, and the data is different on the
    /// RC.
    INFO_SYNC_REFERENCE_DYNAMICS_DISABLED = 24644,
    /// Client Change the Syncmode to Negative only works on Startup with PLC (REFERENCE DYNAMICS)
    INFO_CHANGE_REFERENCE_DYNAMICS_SYNC_MODE_TO_NEGATIVE_ONLY_AT_PLC_START_ALLOWED = 24645,
    /// Continuous updating of parameters relevant to the execution context (e.g. ProcessingMode,
    /// SequenceFlag) is not possible
    INFO_CONTINUOUS_UPDATE_NOT_POSSIBLE = 26192,
    /// ommand is bound to instance on RC while executed in continuous processing mode. Reexecution is
    /// not possible before deactivating
    INFO_CMD_BOUND_TO_INSTANCE_CONTINUOUS_MODE = 26193,
    /// Command is bound to instance on RC while executed in trigger-based processing mode. Reexecution
    /// is not possible before deactivating
    INFO_CMD_BOUND_TO_INSTANCE_TRIGGER_MODE = 26194,
    /// Server RA disabled due to operation mode change
    INFO_RA_DISABLED_BY_OPMODE_CHANGE = 27137,
    /// Server Operation mode changed
    INFO_OPERATION_MODE_CHANGED = 27138,
    /// Server The server state has been reset on client request. Client restart may be a cause.
    INFO_SERVER_STATE_RESET_BY_CLIENT_REQUEST = 27139,
    /// Server The actual override has been decreased to not exceed a movement's monitoring velocity.
    INFO_OVERRIDE_DECREASED_TO_PREVENT_EXEEDING_MONITORING_VELOCITY = 27143,
    /// Server Excessive logging may degrade system performance.
    INFO_EXCESSIVE_LOGGING = 27155,
    /// Server The first motion is executed with reduced velocity.
    INFO_FIRST_MOTION_REDUCED_VELOCITY = 27656,
    /// Server An RC internal error occurred during execution of this command. Check the message log for
    /// additional information
    INFO_INTERNAL_ERROR_DURING_CMD = 36863,
    /// table 7-4
    INFO_SERVER_LOG_OLDEST_OVERWRITTEN = 27760,
    /// table 7-4
    INFO_TRIGGER_PARAMETERS_NOT_USED = 27988,
};

/// RobotLibraryWarningIdEnum
enum class RobotLibraryWarningIdEnum : WORD {
    NO_WARNING = 0,
    /// 7.3 Table "C" – Command WarningIDs If a warning related to the execution of a function block
    /// occurs, the function block returns a WarningID to specify the warning. The warnings are stored
    /// in the PLC message buffer and are displayed on the function block outputs. In the PLC message
    /// buffer, they are dynamically arranged by the client to be displayed as follows: <Origin>
    /// <MessageType> <Command name> <Description> More information about the general message handling
    /// mechanism can be found in 5.5.11 Diagnostics. The following table gives an overview over the
    /// existing WarningIDs reported by commands and the corresponding description. Client HighPriority
    /// Input is ignored when a sequential ProcessingMode is selected Commands: "WriteDigitalOutputs",
    /// "WriteIntegers", "WriteReals", "WriteAnalogOutputs"
    WARN_HIGHPRIORITY_IGNORED_SEQ_MODE = 29441,
    /// Client Optional Cyclic data was disabled by the user but is still enabled until reinitialization
    /// of RobotTask Command: "ReadActualPositionCyclic"
    WARN_CYCLIC_DATA_DISABLED_STILL_ACTIVE = 29443,
    /// Client Number of free entries in the ACR is running out All commands
    WARN_ACR_FREE_ENTRIES_LOW = 30213,
    /// Change of parameters relevant to the execution context (e.g. ProcessingMode, SequenceFlag) is
    /// not possible. Deactivate first.
    WARN_PARAM_CHANGE_NOT_POSSIBLE_DEACTIVATE_FIRST_CTX = 30214,
    /// Change of parameters is not possible. Deactivate first
    WARN_PARAM_CHANGE_NOT_POSSIBLE_DEACTIVATE_FIRST = 30215,
    /// Server The Frame is currently used in the sequence Command: "WriteFrameData"
    WARN_FRAME_USED_IN_SEQUENCE = 31747,
    /// Server The Tool is currently used in the sequence Command: "WriteToolData"
    WARN_TOOL_USED_IN_SEQUENCE = 31748,
    /// Server The Load is currently used in the sequence Command: "WriteLoadData"
    WARN_LOAD_USED_IN_SEQUENCE = 31750,
    /// HoldToRun not possible. One motion command must be in the sequence when HoldToRun is activated
    WARN_HOLD_TO_RUN_REQUIRES_MOTION_IN_SEQUENCE = 31752,
    /// Trigger event was emitted but no associated Action exists for specified EmitterID
    WARN_TRIGGER_EVENT_WITHOUT_ASSOCIATED_ACTION = 31762,
    /// Trigger Mode 2 (Distance in mm) is not possible for all move commands (e.g. MoveAxes)
    WARN_TRIGGER_MODE2_NOT_SUPPORTED_FOR_ALL_MOVES = 31763,
    /// Server The monitoring does not apply to motion CMDs which are already buffered. Command:
    /// "SetTriggerMotion"
    WARN_MONITORING_DOES_NOT_APPLY_TO_BUFFERED_CMDS = 31764,
    /// Motion velocity is reduced as Safe Referencing is required.
    WARN_SAFE_REFERENCING_VELOCITY_REDUCED = 31765,
    /// Additional steps are required to complete the SafeReferencing. Check the MessageLog for further
    /// information.
    WARN_SAFE_REFERENCING_ADDITIONAL_STEPS_REQUIRED = 31766,
    /// 7.4 Table "D" – RI WarningIDs RI warnings can occur on the PLC as well as on the RC. In the
    /// event of an RI warning on the PLC, the corresponding WarningID is written to the PLC message
    /// buffer independent of the function call "ReadMessages". In the event of an RI warning on the RC,
    /// the WarningID is transmitted via the function block "ReadMessages" and is also stored in PLC
    /// message buffer. In the PLC message buffer, they are dynamically arranged by the client to be
    /// displayed as follows: <Origin> <MessageType> <Description> More information about the general
    /// message handling mechanism can be found in 5.5.11 Diagnostics. The following table gives an
    /// overview over the existing WarningIDs reported via RI warnings and the corresponding
    /// description. Client Acyclic range client to server very small
    WARN_ACYCLIC_RANGE_PLC_TO_ROB_VERY_SMALL = 28673,
    /// Client Acyclic range server to client very small
    WARN_ACYCLIC_RANGE_ROB_TO_PLC_VERY_SMALL = 28674,
    /// Client Telegram number was changed during operation
    WARN_TELEGRAM_NO_CHANGED_DURING_OPERATION = 28675,
    /// Client Save Tool locally failed. Index not available in user data.
    WARN_SAVE_TOOL_FAILED = 28677,
    /// Client Save Frame locally failed. Index not available in user data.
    WARN_SAVE_FRAME_FAILED = 28678,
    /// Client Save Load locally failed. Index not available in user data.
    WARN_SAVE_LOAD_FAILED = 28679,
    /// Client Save WorkArea locally failed. Index not available in user data.
    WARN_SAVE_WORKAREA_FAILED = 28680,
    /// Client Array of tool data supplied to RobotTask does not start at 0.
    WARN_TOOL_DATA_ARRAY_NOT_START_AT_ZERO = 28681,
    /// Client Array of tool data supplied to RobotTask must be longer than the number of tools on the
    /// RC.
    WARN_TOOL_DATA_ARRAY_TOO_SHORT = 28688,
    /// Client Tool data sync mode is invalid.
    WARN_TOOL_DATA_SYNC_MODE_INVALID = 28689,
    /// Client Error Sync with Tool "NUMBER" (Please Enter a valid SyncMode)
    WARN_TOOL_NUMBER_SYNC_ERROR = 28690,
    /// Client Error Sync Data changed in both Sides with Tool "NUMBER" (Please Enter a valid SyncMode)
    WARN_TOOL_SYNC_BOTH_SIDES_CHANGED = 28691,
    /// Client Array of frame data supplied to RobotTask does not start at 0.
    WARN_FRAME_DATA_ARRAY_NOT_START_AT_ZERO = 28693,
    /// Client Array of frame data supplied to RobotTask must be longer than the number of frames on the
    /// RC.
    WARN_FRAME_DATA_ARRAY_TOO_SHORT = 28694,
    /// Client Frame data sync mode is invalid.
    WARN_FRAME_DATA_SYNC_MODE_INVALID = 28695,
    /// Client Error Sync with Frame "NUMBER" (Please Enter a valid SyncMode)
    WARN_FRAME_NUMBER_SYNC_ERROR = 28696,
    /// Client Error Sync Data changed in both Sides with Frame "NUMBER" (Please Enter a valid SyncMode)
    WARN_FRAME_SYNC_BOTH_SIDES_CHANGED = 28697,
    /// Client Array of load data supplied to RobotTask does not start at 0.
    WARN_LOAD_DATA_ARRAY_NOT_START_AT_ZERO = 28705,
    /// Client Array of load data supplied to RobotTask must be longer than the number of tools on the
    /// RC.
    WARN_LOAD_DATA_ARRAY_TOO_SHORT = 28706,
    /// Client Load data sync mode is invalid.
    WARN_LOAD_DATA_SYNC_MODE_INVALID = 28707,
    /// Client Error Sync with Load "NUMBER" (Please Enter a valid SyncMode)
    WARN_LOAD_NUMBER_SYNC_ERROR = 28708,
    /// Client Error Sync Data changed in both Sides with Load "NUMBER" (Please Enter a valid SyncMode)
    WARN_LOAD_SYNC_BOTH_SIDES_CHANGED = 28709,
    /// Client Array of workarea data supplied to RobotTask does not start at 0.
    WARN_WORK_AREA_ARRAY_NOT_START_AT_ZERO = 28711,
    /// Client Array of workarea data supplied to RobotTask must be longer than the number of tools on
    /// the RC.
    WARN_WORK_AREA_ARRAY_TOO_SHORT = 28712,
    /// Client Workarea data sync mode is invalid.
    WARN_WORK_AREA_SYNC_MODE_INVALID = 28713,
    /// Client Error Sync with WorkArea "NUMBER" (Please Enter a valid SyncMode)
    WARN_WORK_AREA_NUMBER_SYNC_ERROR = 28720,
    /// Client Error Sync Data changed in both Sides with WorkArea "NUMBER" (Please Enter a valid
    /// SyncMode)
    WARN_WORK_AREA_SYNC_BOTH_SIDES_CHANGED = 28721,
    /// Client Software limits data sync mode is invalid.
    WARN_SW_LIMITS_SYNC_MODE_INVALID = 28723,
    /// Client Error Sync with Software Limits (Please Enter a valid SyncMode)
    WARN_SW_LIMITS_SYNC_ERROR = 28724,
    /// Client Error Sync Data changed in both Sides with Software Limits (Please Enter a valid
    /// SyncMode)
    WARN_SW_LIMITS_SYNC_BOTH_SIDES_CHANGED = 28725,
    /// Client Default dynamics data sync mode is invalid.
    WARN_DEFAULT_DYNAMICS_SYNC_MODE_INVALID = 28727,
    /// Client Error Sync with Default Dynamics (Please Enter a valid SyncMode)
    WARN_DEFAULT_DYNAMICS_SYNC_ERROR = 28728,
    /// Client Error Sync Data changed in both Sides with Default Dynamics (Please Enter a valid
    /// SyncMode)
    WARN_DEFAULT_DYNAMICS_SYNC_BOTH_SIDES_CHANGED = 28729,
    /// Client Reference dynamics data sync mode is invalid.
    WARN_REFERENCE_DYNAMICS_SYNC_MODE_INVALID = 28737,
    /// Client Error Sync with Reference Dynamics (Please Enter a valid SyncMode)
    WARN_REFERENCE_DYNAMICS_SYNC_ERROR = 28738,
    /// Client Error Sync Data changed in both Sides with Reference Dynamics (Please Enter a valid
    /// SyncMode)
    WARN_REFERENCE_DYNAMICS_SYNC_BOTH_SIDES_CHANGED = 28739,
    /// Client Synchronization of tool is not possible due to error in the read or write tool cmd. See
    /// dedicated message log entry for more information.
    WARN_TOOL_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD = 28740,
    /// Client Synchronization of frame is not possible due to error in the read or write frame cmd. See
    /// dedicated message log entry for more information.
    WARN_FRAME_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD = 28741,
    /// Client Synchronization of load is not possible due to error in the read or write load cmd. See
    /// dedicated message log entry for more information.
    WARN_LOAD_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD = 28742,
    /// Client Synchronization of swLimits is not possible due to error in the read or write swLimits
    /// cmd. See dedicated message log entry for more information.
    WARN_SW_LIMITS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD = 28743,
    /// Client Synchronization of referenceDynamics is not possible due to error in the read or write
    /// referenceDynamics cmd. See dedicated message log entry for more information.
    WARN_REFERENCE_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD = 28744,
    /// Client Synchronization of defaultDynamics is not possible due to error in the read or write
    /// defaultDynamics cmd. See dedicated message log entry for more information.
    WARN_DEFAULT_DYNAMICS_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD = 28745,
    /// Client Using the legacy SRCI version encoding. It will not be compatible with the newest RC
    /// interpreter versions.
    WARN_LEGACY_SRCI_ENCODING = 28752,
    /// Invalid state of the robot (more than 1 CMD active)
    WARN_INVALID_ROBOT_STATE_MULTIPLE_CMDS_ACTIVE = 28753,
    /// Client Synchronization of workarea is not possible due to error in the read or write load cmd.
    /// See dedicated message log entry for more information.
    WARN_WORK_AREA_SYNC_FAILED_BY_ERROR_OF_READ_OR_WRITE_CMD = 28754,
    /// Server The ACR is almost full. Filling it completely disables the robot. Make sure to limit the
    /// number of commands in the system.
    WARN_ACR_ALMOST_FULL = 31233,
};

/// SequenceFlag
enum class SequenceFlag : USINT {
    /// • Refers to ProcessingModes 2 to 5 and 9 (2 = Parallel, 3 = Continuous, 4 = not available, 5 =
    /// Trigger Multiple, 9 = Deactivate ) • Command is not handled by any sequence • For more
    /// information on ProcessingModes refer to chapter 5.6.4.5
    NO_SEQUENCE = 0,
    /// • Command will be handled by primary sequence
    PRIMARY_SEQUENCE = 1,
    /// • Command will be handled by secondary sequence
    SECONDARY_SEQUENCE = 2,
};

/// MessageLevel
enum class MessageLevel : USINT {
    /// Debugging messages, Informative messages, Warning messages, Error messages, Fatal error messages
    DEBUG = 4,
    /// Informative messages, Warning messages, Error messages, Fatal error messages
    INFO = 5,
    /// Warning messages, Error messages, Fatal error messages
    WARNING = 20,
    /// Error messages, Fatal error messages
    ERROR = 28,
};

/// PriorityLevel
enum class PriorityLevel : BYTE {
    /// priority level is very high
    VERY_HIGH = 1,
    /// priority level is high
    HIGH = 2,
    /// priority level is normal
    NORMAL = 3,
    /// priority level is low
    LOW = 4,
};

/// AxisUnit
enum class AxisUnit : USINT {
    /// Axis unit is in degree [°]
    DEG = 0,
    /// Axis unit is in milli meter [mm]
    MM = 1,
};

/// CircPlane
enum class CircPlane : SINT {
    /// x-z-plane
    XZ_PLANE = 0,
    /// y-z-plane
    YZ_PLANE = 1,
    /// x-y-plane
    XY_PLANE = 2,
};

/// ComDirection
enum class ComDirection : INT {
    /// communication direction PLC to Robot
    PLC_TO_ROB = 0,
    /// communication direction Robot to PLC
    ROB_TO_PLC = 1,
};

/// ControlHalfByte
enum class ControlHalfByte : BYTE {
    /// Default value, no control active
    NONE = 0,
    /// Initialization is requested by the client
    INITIALIZE = 1,
    /// Resume of operation is requested by the client
    RESUME = 2,
    /// Resetting of the RC is requested by the client. The RC must stop the motion, and clear all
    /// state.
    RESET = 3,
    /// Acknowledgement of a telegram state error
    ACK_ERROR = 4,
    /// Signaling that a client error occurred. The Server must respond by setting its RI state to
    /// NOT_INITIALIZED
    CLIENT_ERROR = 5,
};

/// ErrorReaction
enum class ErrorReaction : USINT {
    /// Abort and move Abort active move command and delete commands buffered in sequence Move robot by
    /// specified ErrorVector
    ABORT_AND_MOVE = 0,
    /// 1: Abort Abort active move command and delete commands buffered in sequence No additional
    /// movements
    ABORT = 1,
    /// 2: No reaction Error event is ignored by active move command
    NO_REACTION = 2,
};

/// LoadMeasurementSteps
enum class LoadMeasurementSteps : USINT {
    /// • 0: Reset (default) Delete all positions saved on the RC
    RESET = 0,
    /// • 1: First position Save the first position for the load estimation with the required data
    FIRST_POSITION = 1,
    /// • 2: Second position Save the second position for the load estimation with the required data
    SECOND_POSITION = 2,
    /// • 3: Third position Save the third position for the load estimation with the required data
    THIRD_POSITION = 3,
    /// • 4: Fourth position Save the fourth position for the load estimation with the required data
    FOURTH_POSITION = 4,
    /// • 99: Load calculation Start the load calculation with the data saved in the four positions
    LOAD_CALCULATION = 99,
};

/// PathChoice
enum class PathChoice : BYTE {
    /// Clockwise movement of the circular path
    CLOCKWISE = 0,
    /// Counterclockwise movement of the circular path
    COUNTERCLOCKWISE = 1,
};

/// ReferenceElement
enum class ReferenceElement : USINT {
    /// 0 (default): Not used
    NOT_USED = 0,
    /// 1: X-Axis
    X_AXIS = 1,
    /// 2: Y-Axis
    Y_AXIS = 2,
    /// 3: Z-Axis
    Z_AXIS = 3,
    /// 4: XY-Plane
    XY_PLANE = 4,
    /// 5: XZ-Plane
    XZ_PLANE = 5,
    /// 6: YZ-Plane
    YZ_PLANE = 6,
};

/// Severity
enum class Severity : SINT {
    /// No events will be logged
    DEACTIVATE = 0,
    /// Debug message • No user action required
    DEBUG = 4,
    /// Informative message • No user action required
    INFO = 5,
    /// Warning message • User action will be required at some point
    WARNING = 20,
    /// Error message • User action required immediately
    ERROR = 28,
    /// Fatal error message • User action required immediately • Reinitialization OF RI required
    FATAL_ERROR = 29,
};

/// SyncDirection
enum class SyncDirection : INT {
    /// No synchronization will be executed
    NO_SYNC = 0,
    /// Server data will be overwritten immediately by client data
    PLC_TO_ROB = 1,
    /// Client data will be overwritten immediately by server data
    ROB_TO_PLC = 2,
    /// Server or client data will be overwritten immediately by changed data
    AUTOMATIC = 3,
};

/// SyncReaction
enum class SyncReaction : USINT {
    /// • System behavior unaffected
    NO_REACTION = 0,
    /// • No automatic disable • Reaction will only apply when RA is disabled • RA can only be enabled
    /// if client and server are synchronized
    NO_AUTOMATIC_DISABLE = 1,
    /// • No automatic disable • RA can only be enabled if client and server are synchronized • RA
    /// sequence state will change to interrupted when no command is buffered in the active sequence •
    /// Continuation is only possible if client and server are synchronized
    INTERRUPT_WHEN_SEQUENCE_IS_EMPTY = 2,
    /// • No automatic disable • RA can only be enabled if client and server are synchronized • RA
    /// sequence state will change to interrupted • Continuation is only possible if client and server
    /// are synchronized
    IMMEDIATE_INTERRUPT = 3,
};

/// SyncTime
enum class SyncTime : DINT {
    /// Synchronization during startup
    DURING_START_UP = 0,
    /// Synchronization after startup
    AFTER_START_UP = 1,
};

/// TriggerCondition
enum class TriggerCondition : SINT {
    /// 5: Time in ms - point reference is target position
    TARGET_POSITION_TIME_MS = -5,
    /// 4: TCP velocity in mm/s - point reference is target position
    TARGET_POSITION_TCP_VELOCITY_ABSOLUTE = -4,
    /// 3: TCP velocity in % of reference velocity - point reference is target position
    TARGET_POSITION_TCP_VELOCITY_PERCENT = -3,
    /// 2: Distance in mm of trajectory - point reference is target position
    TARGET_POSITION_DISTANCE_ABSOLUTE = -2,
    /// 1: Distance in % of trajectory - point reference is target position
    TARGET_POSITION_DISTANCE_PERCENT = -1,
    /// 0: Undfined
    UNDEFINED = 0,
    /// 1: Distance in % of trajectory - point reference is start position
    START_POSITION_DISTANCE_PERCENT = 1,
    /// 2: Distance in mm of trajectory - point reference is start position
    START_POSITION_DISTANCE_ABSOLUTE = 2,
    /// 3: TCP velocity in % of reference velocity - point reference is start position
    START_POSITION_TCP_VELOCITY_PERCENT = 3,
    /// 4: TCP velocity in mm/s - point reference is start position
    START_POSITION_TCP_VELOCITY_ABSOLUTE = 4,
    /// 5: Time in ms - point reference is start position
    START_POSITION_TIME_MS = 5,
};

/// UnitLimitAxis
enum class UnitLimitAxis : USINT {
    /// Percentage (%) (default)
    PERCENTAGE = 0,
    /// Newton meter (Nm)
    NEWTONMETER = 1,
    /// Milliampere (mA)
    MILLIAMPERE = 2,
};

/// AbortingMode
enum class AbortingMode : SINT {
    /// The current movement command as well as all stored movements are executed as programmed. The new
    /// motion command is queued in the motion buffer.
    BUFFER = 0,
    /// The current movement command is aborted. All buffered motion movements are discarded. The new
    /// target position is approached, depending on the motion command.
    ABORT = 1,
};

/// BlendingMode
enum class BlendingMode : USINT {
    /// Appended, buffered, no blending
    EXACT_STOP = 0,
    /// Start blending when the defined velocity is reached
    DEFINED_VELOCITY = 2,
    /// Define blending sphere with radius
    CORNER_DISTANCE = 3,
    /// Define blending with deviation
    MAX_CORNER_DEVIATION = 4,
    /// Define blending sphere with 2 radiuses
    CORNER_DISTANCE_2R = 10,
    /// Define blending with percentage of overlapping of deceleration and acceleration ramp
    RAMP_OVERLAP = 11,
    /// Define blending sphere with starting radius
    CORNER_DISTANCE_1R = 12,
};

/// CircMode
enum class CircMode : SINT {
    /// "AuxPoint" defines a point on the circle crossed on the path from the starting to the end point.
    BORDER = 0,
    /// "AuxPoint" defines the center point of the circle.
    CENTER = 1,
    /// "AuxPoint" defines the center point of the circle, "Angle" defines the end position of the
    /// circular motion, and "CircPlane" defines the circle’s plane.
    CENTER_WITH_ANGLE = 2,
    /// "AuxPoint" defines a vector which length is the radius of the circle. The plane of the circle is
    /// defined by the rule of right thumb while the "AuxPoint" defines the spearhead point of the
    /// perpendicular.
    RADIUS = 3,
};

/// CollisionReactionMode
enum class CollisionReactionMode : USINT {
    /// Standing still
    STANDING_STILL = 0,
    /// Reversed movement
    REVERSED_MOVEMENT = 1,
};

/// ConnectionMode
enum class ConnectionMode : SINT {
    /// Encoder is connected to RC
    RC_CONNECTED = 0,
    /// Encoder is connected to PLC
    PLC_CONNECTED = 1,
};

/// DefinitionMode
enum class DefinitionMode : USINT {
    /// ZeroPoint describes center point of body
    Center = 1,
    /// ZeroPoint describes point on face of body. Parameter values for X2, Y2, Z2 will be ignored
    Face = 2,
};

/// DetectionMode
enum class DetectionMode : USINT {
    /// Torque (default)
    TORQUE = 0,
    /// Force
    FORCE = 1,
    /// Electrical current
    ELECTRICAL_CURRENT = 2,
    /// Following Error
    FOLLOWING_ERROR = 3,
};

/// ErrorTriggerMode
enum class ErrorTriggerMode : SINT {
    /// Any command (default)
    ANY_COMMAND = 0,
    /// General commands
    GENERAL_COMMANDS = 1,
    /// Administrative commands
    ADMINISTRATIVE_COMMANDS = 2,
    /// Move commands
    MOVE_COMMANDS = 3,
    /// Periphery commands
    PERIPHERY_COMMANDS = 4,
    /// Extended commands
    EXTENDED_COMMANDS = 5,
    /// Specific command or RI message
    SPECIFIC_COMMAND_OR_RI_MESSAGE = 6,
    /// Specific RC or RA message code
    SPECIFIC_RC_OR_RA_MESSAGE_CODE = 7,
    /// Any RI message code
    ANY_RI_MESSAGE_CODE = 8,
    /// Any RC or RA message code
    ANY_RC_OR_RA_MESSAGE_CODE = 9,
};

/// ExecutionMode
enum class ExecutionMode : USINT {
    /// Command is buffered in sequence buffer and executed once
    SEQUENCE_PRIMARY = 0,
    /// Command is buffered in sequence buffer, aborts and empties previous commands in sequence buffer,
    /// and is executed once
    SEQUENCE_ABORT_OTHERS_PRIMARY = 1,
    /// Command is buffered in parallel buffer and executed once. The execution may also be Trigger
    /// based.
    PARALLEL = 2,
    /// Command is buffered in parallel buffer and executed repeatedly until deliberate deactivation by
    /// user. The de- and activation may also be Trigger based.
    CONTINUOUS = 3,
    /// Command is buffered and executed once when triggered. The CMD remains in the buffer until
    /// removed by the user.
    TRIGGER_MULTIPLE = 5,
    /// Command is buffered in sequence buffer and executed once (Secondary)
    SEQUENCE_SECONDARY = 7,
    /// Command is buffered in sequence buffer, aborts and empties previous commands in sequence buffer
    /// and is executed once (Secondary)
    SEQUENCE_ABORT_OTHERS_SECONDARY = 8,
    /// CMD execution is stopped and/or CMD is removed from the buffer.
    STOP_PARALLEL_CONTINUOUS_TRIGGER = 9,
};

/// FrameCalculationMode
enum class FrameCalculationMode : SINT {
    /// 0: Three-Point-method (default)
    THREE_POINT_METHOD = 0,
    /// 1: Four-Point-method
    FOUR_POINT_METHOD = 1,
    /// 2: One-Point-method
    ONE_POINT_METHOD = 2,
};

/// FunctionMode
enum class FunctionMode : INT {
    enum_member = 0,
};

/// InterpolationMode
enum class InterpolationMode : USINT {
    /// Linear interpolation
    Linear_interpolation = 0,
    /// Direct interpolation (PTP)
    Direct_interpolation = 1,
};

/// JogMode
enum class JogMode : USINT {
    /// • Jog TCP manually in the given frame (WCS/UCS) • Movement on several coordinate axes
    /// simultaneously possible
    JOG_FRAME = 0,
    /// • Jog TCP manually in the given tool coordinate system • Movement on several coordinate axes
    /// simultaneously possible
    JOG_TOOL = 1,
    /// • Jog joints manually without referring to a given frame or tool • Movement of several axes
    /// simultaneously possible.
    JOG_AXES = 2,
};

/// LimitMode
enum class LimitMode : USINT {
    /// 0: No limit defined (default) The robot can be moved in the direction set with the input
    /// parameter "CompliantAxes" in a compliant manner by applying an external force on it. By reaching
    /// the mechanical or software limits, the robot stops.
    NO_LIMIT_DEFINED = 0,
    /// 1: Limit defined The robot can be moved along the defined vector in a compliant manner by
    /// applying an external force on it. By reaching the vector limit defined by the input parameter
    /// "VectorData", the robot stops.
    LIMIT_DEFINED = 1,
};

/// LoadMeasurementMode
enum class LoadMeasurementMode : USINT {
    /// 0: One Position (default) Use one defined position and optional axes ranges
    ONE_POSITION = 0,
    /// 1: Configuration Angle Use one defined position and optional axes ranges
    CONFIGURATION_ANGLE = 1,
    /// 2: Area Use a defined area for the measurement
    AREA = 2,
    /// 3: Two Positions Use defined positions for the measurement
    TWO_POSITIONS = 3,
};

/// LogonMode
enum class LogonMode : SINT {
    /// Password only (default)
    PASSWORD_ONLY = 0,
    /// Username and Password
    USERNAME_AND_PASSWORD = 1,
    /// Level ID and Password
    LEVEL_ID_AND_PASSWORD = 2,
};

/// MeasuringIoMode
enum class MeasuringIoMode : USINT {
    /// Measurement at next rising edge • Output "MeasuredPosition_1" used
    MEASUREMENT_AT_NEXT_RISING_EDGE = 0,
    /// Measurement at next falling edge • Output "MeasuredPosition_1" used
    MEASUREMENT_AT_NEXT_FALLING_EDGE = 1,
    /// Measurement at next edges, regardless of rising or falling edges. • First position stored in
    /// output "MeasuredPosition_1" • Second position stored in output "MeasuredPosition_2"
    MEASUREMENT_AT_NEXT_EDGE = 2,
    /// Measurement at two edges, beginning with the rising edge: • Rising edge = "MeasuredPosition_1 "
    /// • Falling edge = "MeasuredPosition_2 "
    MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_RISING = 3,
    /// Measurement at two edges, beginning with the falling edge: • Falling edge = " MeasuredPosition_1
    /// " • Rising edge = "MeasuredPosition_2 "
    MEASUREMENT_AT_TWO_EDGES_BEGIN_WITH_FALLING = 4,
};

/// MeasuringUnitMode
enum class MeasuringUnitMode : USINT {
    /// 0: VectorLength (default) Defines the distance in millimeter between two points in cartesian
    /// space.
    VECTOR_LENGTH = 0,
    /// 1: SegmentLength Defines the distance in mm covered between the two points in cartesian space
    SEGMENT_LENGTH = 1,
    /// 2: Time Defines the duration in milliseconds between the start and end point.
    TIME_DURATION = 2,
};

/// OperationMode
enum class OperationMode : USINT {
    /// Test mode 1: • Maximum velocity of TCP is restricted to <250 mm/s • Robot can only be moved
    /// while enable switch is active • Designed for jogging, teaching program, verification • Safety
    /// door can be opened
    T1_LOCAL = 1,
    /// Test mode 2: • Maximum velocity of TCP not restricted (100%) • Robot can only be moved while
    /// enable switch is active • Designed for program verification (step mode) • Safety door can be
    /// opened
    T2_LOCAL = 2,
    /// Automatic mode: • Maximum velocity of TCP not restricted (100%) • Robot is executing user
    /// program automatically • Robot will stop if safety devices report error (e.g. safety door must be
    /// closed)
    AUTO = 3,
    /// External Automatic mode (PLC mode) • Robot is operated remotely only • Maximum velocity of TCP
    /// not restricted (100%) • Robot is executing user program automatically • Jogging possible • Robot
    /// will stop if safety devices report error (e.g. safety door must be closed)
    AUTO_EXT = 4,
    /// External Test mode 1 (PLC mode with T1 functionality) • Robot is operated remotely only •
    /// Maximum velocity of TCP is restricted to <250 mm/s • Robot can only be moved while enable switch
    /// is active • Designed for jogging, teaching, program verification • Safety door can be opened
    T1_EXT = 5,
    /// External Test mode 2: • Robot is operated remotely only • Maximum velocity of TCP not restricted
    /// (100%) • Robot can only be moved while enable switch is active • Designed for jogging, program
    /// verification (step mode) • Safety door can be opened
    T2_EXT = 6,
};

/// OrientationMode
enum class OrientationMode : SINT {
    /// Change orientation continuously in a linear way
    LINEAR_INTERPOLATED = 1,
    /// Change orientation continuously in a joint interpolated way of wrist joints
    JOINT_INTERPOLATED = 2,
    /// No change of orientation during movement
    FIX = 3,
    /// No change of orientation in relation to trajectory
    PATH = 4,
};

/// OriMode
enum class OriMode : USINT {
    /// Change orientation continuously in a linear way
    LINEAR_INTERPOLATED = 1,
    /// Change orientation continuously in a joint interpolated way.
    JOINT_INTERPOLATED = 2,
    /// No change of orientation during movement
    FIX = 3,
    /// No change of orientation in relation to trajectory
    PATH = 4,
};

/// ProcessingMode
enum class ProcessingMode : USINT {
    /// Command is buffered in sequence buffer and executed once
    BUFFERED = 0,
    /// Command is buffered in sequence buffer, aborts and empties previous commands in sequence buffer,
    /// and is executed once
    ABORTING = 1,
    /// Command is buffered in parallel buffer and executed once
    PARALLEL = 2,
    /// Command is buffered in parallel buffer and executed repeatedly until deliberate deactivation by
    /// user
    CONTINUOUS = 3,
    /// CMD execution is stopped and/or CMD is removed from the buffer
    DEACTIVATE = 9,
    /// Command is buffered in sequence buffer and executed once (Trigger based)
    TRIGGER_BUFFERED = 10,
    /// Command is buffered in sequence buffer, aborts and empties previous commands in sequence buffer,
    /// and is executed once (Trigger based)
    TRIGGER_ABORTING = 11,
    /// Command is buffered in parallel buffer and executed once (Trigger based)
    TRIGGER_ONCE = 12,
    /// Command is buffered in parallel buffer and executed repeatedly until deliberate deactivation by
    /// user (Trigger based)
    TRIGGER_CONTINUOUS = 13,
    /// Command is buffered and executed multiple times when triggered. The CMD remains in the buffer
    /// until removed by the user.
    TRIGGER_MULTIPLE = 14,
};

/// ResistanceForceMode
enum class ResistanceForceMode : USINT {
    /// 0 (default): ResistanceForceTCP. Set "0" to set the resistance of the RA against the external
    /// force at the TCP.
    RESISTANCE_FORCE_TCP = 0,
    /// 1: ResistanceForceAxis. Set "1" to set the resistance of the RA against the external force for
    /// each axis independently.
    RESISTANCE_FORCE_AXIS = 1,
};

/// ReturnMode
enum class ReturnMode : BYTE {
    /// Interrupt position
    INTERRUPT_POSITION = 0,
    /// End position
    END_POSITION = 1,
};

/// SensorConnectionMode
enum class SensorConnectionMode : USINT {
    /// RC sensor and algorithm Force-Torque-Sensor connected to RC Control algorithm in RC
    RC_SENSOR_ALGORITHM = 0,
    /// PLC sensor and RC algorithm Force-Torque-Sensor connected to PLC Control algorithm in RC
    PLC_SENSOR_RC_ALGORITHM = 1,
    /// PLC sensor and algorithm Force-Torque-Sensor connected to PLC Control algorithm in PLC
    PLC_SENSOR_ALGORITHM = 2,
};

/// SingularityAvoidanceMode
enum class SingularityAvoidanceMode : USINT {
    /// 0: NoChange (default) Allow movement of one or more joints to avoid singularities without a
    /// change of the orientation
    NO_CHANGE = 0,
    /// 1: Lock J4 Lock the 4th joint to avoid singularities
    LOCK_J4 = 1,
    /// 2: ToolOrientation Allow a small movement of the tool orientation to avoid singularities
    TOOL_ORIENTATION = 2,
};

/// SplineMode
enum class SplineMode : UINT {
    /// 0: Discrete Points
    DISCRETE_POINTS = 0,
    /// 1: Bézier Spline
    BEZIER_SPLINE = 1,
    /// 2: B-Splines
    B_SPLINES = 2,
    /// 3: Cubic Hermite Spline
    CUBIC_HERMITE_SPLINE = 3,
    /// 4: C-Splines
    C_SPLINES = 4,
};

/// StepMode
enum class StepMode : USINT {
    /// StepMode is deactivated
    DEACTIVATE = 0,
    /// Blending • The robot moves on the blended trajectory • The movement is interrupted when the
    /// active segment changes
    BLENDING = 1,
    /// Exact stop • The robot moves to the defined target positions without blending • The movement is
    /// interrupted when the defined target position is reached
    EXACT_STOP = 2,
};

/// StopMode
enum class StopMode : USINT {
    /// 0: Stop via JobID (default) TargetID is interpreted as JobID All instances of the defined JobID
    /// are stopped
    STOP_JOB_ID = 0,
    /// 1: Stop via InstanceID TargetID is interpreted as InstanceID The instance of the defined
    /// InstanceID is stopped
    STOP_INSTANCE_ID = 1,
    /// 2: Stop all subprograms All subprograms independent of the input parameter value of TargetID are
    /// stopped
    STOP_ALL_SUBPROGRAMS = 2,
};

/// SyncInMode
enum class SyncInMode : USINT {
    /// • When work piece enters "SyncInZone" • Start synchronization as soon as possible within defined
    /// acceleration and velocity limits
    IN_SYNC_IN_ZONE = 0,
    /// • Start synchronization after specific distance after execution • "SynInZone" ignored
    AFTER_DISTANCE = 1,
    /// • Start synchronization after specific time after execution • "SynInZone" ignored
    AFTER_TIME = 2,
    /// • As soon as possible within defined acceleration and velocity limits • "SynInZone" ignored
    IMMEDIATELY = 3,
};

/// SyncMode
enum class SyncMode : USINT {
    /// No synchronization will be executed
    NO_SYNCHRONIZATION = 0,
    /// Server data will be overwritten immediately by client data
    CLIENT_TO_SERVER = 1,
    /// Client data will be overwritten immediately by server data
    SERVER_TO_CLIENT = 2,
    /// Server or client data will be overwritten immediately by changed data
    AUTOMATIC = 3,
};

/// ThresholdMode
enum class ThresholdMode : USINT {
    /// Automatic.
    AUTOMATIC = 0,
    /// Manual (according to LimitAxis)
    MANUAL = 1,
};

/// ToolCalculationMode
enum class ToolCalculationMode : SINT {
    /// 0: Two Point + Z-Method (default)
    TWO_POINT_Z_METHOD = 0,
    /// 1: Three-Point-Method
    THREE_POINT_METHOD = 1,
    /// 2: Four-Point-Method
    FOUR_POINT_METHOD = 2,
    /// 3: Five-Point-Method
    FIVE_POINT_METHOD = 3,
    /// 4: Six-Point-Method
    SIX_POINT_METHOD = 4,
    /// 5: ABC-World-Method
    ABC_WORLD_METHOD = 5,
    /// 6: ABC-Two-Point-Method
    ABC_TWO_POINT_METHOD = 6,
};

/// TrajectoryMode
enum class TrajectoryMode : USINT {
    /// Invalid (default)
    INVALID = 0,
    /// Linear movement
    LINEAR_MOVEMENT = 1,
    /// PTP movement
    PTP_MOVEMENT = 2,
};

/// TransformMode
enum class TransformMode : SINT {
    /// 0 (default): Mirror at Point with mirroring of the target position’s orientation Requires for
    /// the mirror Point the "TransformationParameter_1" and the "TransformationParameter_2" set to "Not
    /// used"
    MIRROR_AT_POINT = 0,
    /// 1: Mirror at Straight Line with mirroring of the target position’s orientation Requires for the
    /// Straight Line the "TransformationParameter_1" and the "TransformationParameter_2" set to
    /// "X-Axis", "Y-Axis" or "Z-Axis"
    MIRROR_AT_STRAIGHT_LINE = 1,
    /// 2: Mirror at Plane with mirroring of the target position’s orientation Requires for the Plane
    /// the "TransformationParameter_1" and the "TransformationParameter_2" set to "XY-Axis", "XZ-Axis"
    /// or "YZ-Axis"
    MIRROR_AT_PLANE = 2,
    /// 3: Rotate around Straight Line with rotation of the target position’s orientation Requires for
    /// the Straight Line the "TransformationParameter_1" and the "TransformationParameter_2" set to
    /// "X-Axis", "Y-Axis" or "Z-Axis" Requires for the parameter "RotationAngle"
    ROTATE_AROUND_STRAIGHT_LINE = 3,
    /// 4: Shift by Vector Requires for the shifting Vector defined by the Point the
    /// "TransformationParameter_1" and the "TransformationParameter_2" set to "Not used" Requires for
    /// the shifting shortest Vector to the Straight Line the "TransformationParameter_1" and the
    /// "TransformationParameter_2" set to "X-Axis", "Y-Axis" or "Z-Axis" Requires for the shifting
    /// shortest Vector to the Plane the "TransformationParameter_1" and the "TransformationParameter_2"
    /// set to "XY-Axis", "XZ-Axis" or "YZ-Axis"
    SHIFT_BY_VECTOR = 4,
};

/// TriggerModeIo
enum class TriggerModeIo : SINT {
    /// Invalid (default)
    INVALID = 0,
    /// Digital Input Rising Edge
    DIGITAL_INPUT_RISING_EDGE = 10,
    /// Digital Input Falling Edge
    DIGITAL_INPUT_FALLING_EDGE = 11,
    /// Digital Input Rising or Falling Edge
    DIGITAL_INPUT_RISING_OR_FALLING_EDGE = 12,
    /// Digital Input Rising or Falling Edge (Inverted)
    DIGITAL_INPUT_RISING_OR_FALLING_EDGE_INVERTED = 13,
    /// Digital Output Rising Edge
    DIGITAL_OUTPUT_RISING_EDGE = 20,
    /// Digital Output Falling Edge
    DIGITAL_OUTPUT_FALLING_EDGE = 21,
    /// Digital Output Rising or Falling Edge
    DIGITAL_OUTPUT_RISING_OR_FALLING_EDGE = 22,
    /// Digital Output Rising or Falling Edge (Inverted)
    DIGITAL_OUTPUT_RISING_OR_FALLING_EDGE_INVERTED = 23,
    /// Analog Input Exceeding Defined Threshold
    ANALOG_INPUT_EXCEEDING_DEFINED_THRESHOLD = 30,
    /// Analog Input Falling Below Defined Threshold
    ANALOG_INPUT_FALLING_BELOW_DEFINED_THRESHOLD = 31,
    /// Analog Input Exceeding or Falling Below Defined Threshold
    ANALOG_INPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD = 32,
    /// Analog Input Exceeding or Falling Below Defined Threshold (Inverted)
    ANALOG_INPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED = 33,
    /// Analog Input Entering Defined Range
    ANALOG_INPUT_ENTERING_DEFINED_RANGE = 34,
    /// Analog Input Leaving Defined Range
    ANALOG_INPUT_LEAVING_DEFINED_RANGE = 35,
    /// Analog Input Entering or Leaving Defined Range
    ANALOG_INPUT_ENTERING_OR_LEAVING_DEFINED_RANGE = 36,
    /// Analog Input Entering or Leaving Defined Range (Inverted)
    ANALOG_INPUT_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED = 37,
    /// Analog Output Exceeding Defined Threshold
    ANALOG_OUTPUT_EXCEEDING_DEFINED_THRESHOLD = 40,
    /// Analog Output Falling Below Defined Threshold
    ANALOG_OUTPUT_FALLING_BELOW_DEFINED_THRESHOLD = 41,
    /// Analog Output Exceeding or Falling Below Defined Threshold
    ANALOG_OUTPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD = 42,
    /// Analog Output Exceeding or Falling Below Defined Threshold (Inverted)
    ANALOG_OUTPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED = 43,
    /// Analog Output Entering Defined Range
    ANALOG_OUTPUT_ENTERING_DEFINED_RANGE = 44,
    /// Analog Output Leaving Defined Range
    ANALOG_OUTPUT_LEAVING_DEFINED_RANGE = 45,
    /// Analog Output Entering or Leaving Defined Range
    ANALOG_OUTPUT_ENTERING_OR_LEAVING_DEFINED_RANGE = 46,
    /// Analog Output Entering or Leaving Defined Range (Inverted)
    ANALOG_OUTPUT_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED = 47,
    /// Integer Register Exceeding Defined Threshold
    INTEGER_REGISTER_EXCEEDING_DEFINED_THRESHOLD = 50,
    /// Integer Register Falling Below Defined Threshold
    INTEGER_REGISTER_FALLING_BELOW_DEFINED_THRESHOLD = 51,
    /// Integer Register Exceeding or Falling Below Defined Threshold
    INTEGER_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD = 52,
    /// Integer Register Exceeding or Falling Below Defined Value (Inverted)
    INTEGER_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_VALUE_INVERTED = 53,
    /// Integer Register Entering Defined Range
    INTEGER_REGISTER_ENTERING_DEFINED_RANGE = 54,
    /// Integer Register Leaving Defined Range
    INTEGER_REGISTER_LEAVING_DEFINED_RANGE = 55,
    /// Integer Register Entering or Leaving Defined Range
    INTEGER_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE = 56,
    /// Integer Register Entering or Leaving Defined Range (Inverted)
    INTEGER_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED = 57,
    /// Real Register Exceeding Defined Threshold
    REAL_REGISTER_EXCEEDING_DEFINED_THRESHOLD = 60,
    /// Real Register Falling Below Defined Threshold
    REAL_REGISTER_FALLING_BELOW_DEFINED_THRESHOLD = 61,
    /// Real Register Exceeding or Falling Below Defined Threshold
    REAL_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD = 62,
    /// Real Register Exceeding or Falling Below Defined Threshold (Inverted)
    REAL_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED = 63,
    /// Real Register Entering Defined Range
    REAL_REGISTER_ENTERING_DEFINED_RANGE = 64,
    /// Real Register Leaving Defined Range
    REAL_REGISTER_LEAVING_DEFINED_RANGE = 65,
    /// Real Register Entering or Leaving Defined Range
    REAL_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE = 66,
    /// Real Register Entering or Leaving Defined Range (Inverted)
    REAL_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED = 67,
};

/// TriggerModeLimit
enum class TriggerModeLimit : SINT {
    /// 0: Invalid (default)
    INVALID = 0,
    /// 1: Joint current in mA
    JOINT_CURRENT = 1,
    /// 2: Force in Nm
    FORCE = 2,
    /// 3: Following error. The distance of the robot position from the path that was calculated
    FOLLOWING_ERROR = 3,
    /// Temperature in °C
    TEMPERATURE = 4,
};

/// TriggerModeMeasurement
enum class TriggerModeMeasurement : USINT {
    /// (default) No trigger related behavior
    NO_TRIGGER = 0,
    /// 1: Starts the measurement with the positive trigger event and stops it with the negative trigger
    /// event when the trigger function with the identical EmitterID is activated.
    POSITIVE_START_NEGATIVE_STOP = 1,
    /// 2: Starts and stops the measurement with the positive trigger event when the trigger function
    /// with the identical EmitterID is activated.
    POSITIVE_START_STOP = 2,
};

/// TriggerReactionMode
enum class TriggerReactionMode : SINT {
    /// No reaction (default).
    NO_REACTION = 0,
    /// Interrupt: Robot movement is paused. Movement can be continued by function GroupContinue.
    INTERRUPT = 1,
    /// GroupStop: Robot stops the movement and brings all axes to a halt. Movements aborted by this
    /// command cannot be continued.
    GROUP_STOP = 2,
    /// Disable robot: The robot’s drives are disabled. This leads to the robot state "Not enabled" (see
    /// chapter 5.5.3).
    DISABLE_ROBOT = 3,
    /// Stop actual motion command: Robot movement is paused. Movement can be continued by the next
    /// motion command.
    STOP_ACTUAL_MOTION_COMMAND = 4,
};

/// TurnMode
enum class TurnMode : USINT {
    /// Use TurnNumber in position
    USE_TURN_NUMBER = 0,
    /// Do not change TurnNumber with this movement
    SAME = 1,
    /// TurnNumber in position is not used but the Robot is free to change TurnNumber
    FREE = 2,
};

/// WorkAreaReactionMode
enum class WorkAreaReactionMode : USINT {
    /// 0: No reaction (default) • RC reports violation • Robot is not stopped
    NO_REACTION = 0,
    /// 1: Abort • RC reports violation • RC returns error • Robot is stopped • Sequence buffer emptied
    ABORT = 1,
    /// 2: Interrupt • RC reports violation • Robot movement is paused • Movement can be continued by
    /// function GroupContinue
    INTERRUPT = 2,
};

/// ActiveCommandRegisterState
enum class ActiveCommandRegisterState : INT {
    /// IS_FREE denotes not used but available resources (empty slots in the ACR).
    IS_FREE = 0,
    /// IS_PROCESSING CMDs are actively being processed by client or server. In terms of CMD category,
    /// IS_PROCESSING also describes commands whose tasks are not currently being executed (not ACTIVE),
    /// but e.g. a CMD waiting in the Sequence buffer.
    IS_PROCESSING = 1,
    /// IS_FINAL states are reached on CMD termination. Execution of this Task has been finished and its
    /// results can be examined.
    IS_FINAL = 2,
};

/// BufferStateCmd
enum class BufferStateCmd : INT {
    /// PDF Page 353
    EMPTY = 0,
    CREATED = 1,
    UPDATE_AVAILABLE = 2,
    SENDING = 3,
    PROCESSED = 4,
};

/// BufferStateRsp
enum class BufferStateRsp : INT {
    /// PDF Seite 353
    EMPTY = 0,
    RECEIVING = 1,
    RECEIVED = 2,
    PROCESSED = 3,
};

/// CmdMessageState
enum class CmdMessageState : USINT {
    /// No operation or process is active
    EMPTY = 0,
    /// Created but not yet started
    CREATED = 1,
    /// Buffered and awaiting execution
    BUFFERED = 2,
    /// Buffered in planner for future execution
    BUFFERED_IN_PLANNER = 3,
    /// Currently active and in progress
    ACTIVE = 4,
    /// Interrupted and awaiting continuation
    INTERRUPTED = 5,
    /// Requested for abort
    ABORT_REQUEST = 6,
    /// Successfully completed
    DONE = 10,
    /// Aborted before completion
    ABORTED = 14,
    /// Encountered an error during execution
    ERROR = 15,
};

/// InitializationState
enum class InitializationState : INT {
    /// Default
    DEFAULT = 0,
    /// Error: Telegram control does not match the telegram state
    ERROR_TELEGRAM_CONTROL = 161,
    /// Error: Initialization lost for unknown reason. See message log after reinitializing
    ERROR_INIT_LOST = 162,
    /// Error: Telegram length does not match the length provided in the communication interface.
    ERROR_TELEGRAM_LENGTH = 163,
    /// Error: Incompatible major SRCI version
    ERROR_INCOMPATIBLE_SRCI = 164,
    /// Error: Lifesign timeout
    ERROR_LIFESIGN_TIMEOUT = 165,
    /// Error: The selected optional cyclic data does not fit in the given telegram size
    ERROR_CYCLIC_DATA_MISMATCH = 166,
    /// Error: The robot interface was reset after being initialized
    ERROR_INTERFACE_RESET = 167,
    /// Error: Telegram sequence timeout
    ERROR_SEQUENCE_TIMEOUT = 168,
    /// Error: The telegram number changed after initialization
    ERROR_TELEGRAM_NUMBER_CHANGED = 169,
    /// Error: Invalid AxesGroupID
    ERROR_INVALID_AXES_GROUP = 170,
    /// Error: Telegram number is invalid. E.g. TwoSequences is only activated in one direction
    ERROR_INVALID_TELEGRAM_NUMBER = 171,
    /// Error: Telegram Number is not supported
    ERROR_TELEGRAM_NUMBER_NOT_SUPPORTED = 172,
    /// Ready to resume: The RC is currently not initialized but has state in the ACR
    READY_TO_RESUME = 253,
    /// Ready for initialization: The RC is currently not initialized and has no state in the ACR
    READY_FOR_INITIALIZATION = 254,
    /// Initialized: The RC state is Initialized
    INITIALIZED = 255,
};

/// RaPowerState
enum class RaPowerState : USINT {
    /// Robot drives disabled. Robot cannot be moved
    NOT_ENABLED = 0,
    /// Robot drives powered on. Robot can be moved according to sequence state
    ENABLED = 1,
};

/// RaSequenceState
enum class RaSequenceState : USINT {
    /// Robot can be moved by incoming command
    IDLE = 0,
    /// RC is processing command in active sequence
    EXECUTING = 1,
    /// Interrupt is active. Robot is waiting for Continue
    INTERRUPTED = 2,
};

/// RiState
enum class RiState : USINT {
    /// RI is not initialized
    NOT_INITIALIZED = 0,
    /// Initialization finished successfully
    INITIALIZED = 1,
    /// Data between RC and PLC has been synchronized
    SYNCHRONIZED = 2,
};

/// TelegramState
enum class TelegramState : USINT {
    /// Default
    UNDEFINED = 0,
    /// Telegram control does not match the telegram state
    ERROR_161_TELEGRAM_CONTROL_MISMATCH_TELEGRAM_STATE = 161,
    /// Initialization lost for unknown reason. See message log after reinitializing
    ERROR_162_INIT_LOST_UNKNOWN = 162,
    /// Telegram length does not match the length provided in the communication interface.
    ERROR_163_TELEGRAM_LENGTH_MISMATCH = 163,
    /// Incompatible major SRCI version
    ERROR_164_SRCI_MAJOR_VERSION_INCOMPATIBLE = 164,
    /// Lifesign timeout
    ERROR_165_LIFESIGN_TIMEOUT = 165,
    /// The selected optional cyclic data does not fit in the given telegram size
    ERROR_166_CYCLIC_DATA_TOO_LARGE = 166,
    /// The robot interface was reset after being initialized
    ERROR_167_INTERFACE_WAS_RESET_AFTER_INIT = 167,
    /// Telegram sequence timeout
    ERROR_168_TELEGRAM_SEQ_TIMEOUT = 168,
    /// The telegram number changed after initialization
    ERROR_169_TELEGRAM_NO_CHANGED_AFTER_INIT = 169,
    /// Invalid AxesGroupID
    ERROR_170_AXESGROUP_ID_INVALID = 170,
    /// Telegram number is invalid. E.g. TwoSequences is only activated in one direction
    ERROR_171_TELEGRAM_NUMBER_INVALID = 171,
    /// Telegram Number is not supported
    ERROR_172_TELEGRAM_NUMBER_NOT_SUPPORTED = 172,
    /// Server connection lost
    ERROR_173_SERVER_CONNECTION_LOST = 173,
    /// The RC is currently not initialized but has state in the ACR
    READY_TO_RESUME = 253,
    /// The RC is currently not initialized and has no state in the ACR
    READY_FOR_INITIALIZATION = 254,
    /// The RC state is Initialized
    INITIALIZED = 255,
};

/// AreaType
enum class AreaType : USINT {
    /// 0: Axes
    AXES = 0,
    /// 1: Box (default)
    BOX = 1,
    /// 2: Cylinder
    CYLINDER = 2,
    /// 3: Sphere (only DefinitionMode 1)
    SPHERE = 3,
};

/// AxesGroupParameterCmdEntries
enum class AxesGroupParameterCmdEntries : UINT {
    /// Handles multiple mechanisms required for operation of the interface
    RobotTask = 0,
    /// Read robot-specific data from the RC
    ReadRobotData = 9002,
    /// Enable/Disable robot into RA power state "Enabled"
    EnableRobot = 1,
    /// Acknowledgement all pending errors
    GroupReset = 2,
    /// Read the actual position – TCP: X…RZ + config/Turn, Joint: (J1…E6)
    ReadActualPosition = 3,
    /// Read the actual position cyclically
    ReadActualPositionCyclic = 4,
    /// Read D-H-parameters of robot
    ReadDHParameter = 5,
    /// Restart/reboot of the RC
    RestartController = 6,
    /// Read actual TCP velocity
    ReadActualTCPVelocity = 7,
    /// Login on RC from PLC
    UserLogin = 8,
    /// Switch language of robot teach pendant from PLC
    SwitchLanguage = 9,
    /// Reads and writes specific configuration parameters on RC that are required for the RI to work
    ExchangeConfiguration = 10,
    /// Set active sequence
    SetSequence = 11,
    /// Change actual speed override
    ChangeSpeedOverride = 12,
    /// Read error codes of pending errors and move them into user data block "RobotData"
    ReadMessages = 13,
    /// Read reference values of robot dynamics for path movement
    ReadRobotReferenceDynamics = 14,
    /// Change configuration of selected user frame number
    WriteFrameData = 15,
    /// Change configuration of selected tool number
    WriteToolData = 16,
    /// Change configuration of selected payload number
    WriteLoadData = 17,
    /// Write reference values of robot dynamics for path movement
    WriteRobotReferenceDynamics = 18,
    /// Write default values of dynamic parameters used by move commands
    WriteRobotDefaultDynamics = 19,
    /// Read default values of dynamic parameters used by move commands
    ReadRobotDefaultDynamics = 20,
    /// Read content of selected user frame number
    ReadFrameData = 21,
    /// Read content of selected tool number
    ReadToolData = 22,
    /// Read content of selected payload number
    ReadLoadData = 23,
    /// Read actual software limits of the axes Positive and negative Limit of Joint J1…J6, E1…E6
    ReadRobotSWLimits = 24,
    /// Change robot limits of robot axes (degree)
    WriteRobotSWLimits = 25,
    /// Switch operation mode of RC (Automatic External, T1 External, T2 External)
    SetOperationMode = 26,
    /// Read configuration of defined work areas
    ReadWorkArea = 27,
    /// Define work area
    WriteWorkArea = 28,
    /// Enable/Disable work areas of RC and check if TCP is inside/outside of active work area
    ActivateWorkArea = 29,
    /// Monitor enabled work areas
    MonitorWorkArea = 30,
    /// Jog robot manually
    GroupJog = 31,
    /// Move the TCP to an absolute cartesian position (linear interpolation)
    MoveLinearAbsolute = 32,
    /// Move Joints to an absolute cartesian position (Absolute cartesian PTP) (Joint interpolated
    /// movement)
    MoveDirectAbsolute = 33,
    /// Move all joints to an absolute joint position (Absolute Joint PTP)
    MoveAxesAbsolute = 34,
    /// Abort actual movement and delete buffer
    GroupStop = 35,
    /// Interrupt active movement, possible to continue movement
    GroupInterrupt = 36,
    /// Continue interrupted path
    GroupContinue = 37,
    /// Move the TCP relative to the actual cartesian position (linear interpolation)
    MoveLinearRelative = 38,
    /// Move Joints relative to relative cartesian position (Relative cartesian PTP) (Joint interpolated
    /// movement)
    MoveDirectRelative = 39,
    /// Move all joints relative to actual joint position (Relative Joint PTP)
    MoveAxesRelative = 40,
    /// Return to path left during active interrupt
    ReturnToPrimary = 41,
    /// Move the TCP to an absolute joint position (linear interpolation)
    MoveCircularAbsolute = 42,
    /// Move the TCP relative to the actual cartesian position (circular interpolation)
    MoveCircularRelative = 43,
    /// Move the TCP relative to a reference cartesian position (linear interpolation)
    MoveLinearOffset = 44,
    /// Move the TCP relative to a reference cartesian position (PTPT interpolation)
    MoveDirectOffset = 45,
    /// Set wait command between motion commands
    WaitTime = 46,
    /// Linear Move to target position through auxiliary position defined by offset in all dimensions
    /// (movement to target position linear)
    MoveApproachLinear = 47,
    /// Linear Move from actual position to destination through auxiliary position defined by offset in
    /// all dimensions (movement to target position linear)
    MoveDepartLinear = 48,
    /// Direct Move to target position through auxiliary position defined by offset in all dimensions
    /// (movement to target posi tion PTP)
    MoveApproachDirect = 49,
    /// Direct Move from actual position to destination through auxiliary position defined by offset in
    /// all dimensions (movement to the target position PTP)
    MoveDepartDirect = 50,
    /// Move robot into contact with obstruction (mechanical Limit) and hold it in this position
    SearchHardstop = 51,
    /// Move robot into contact with obstruction (mechanical Limit) and hold it in this position
    SearchHardstopJ = 52,
    /// Command several interpolated movement of robot arm on linear paths from actual position
    MovePickPlaceLinear = 53,
    /// Commands interpolated movement of robot arm on a partly undefined path from actual position
    MovePickPlaceDirect = 54,
    /// Activate conveyor tracking mode
    ActivateConveyorTracking = 55,
    /// Redefine tracking position for conveyor tracking
    RedefineTrackingPos = 56,
    /// Synchronize robot with conveyor
    SyncToConveyor = 57,
    /// Configure conveyor parameters
    ConfigureConveyor = 58,
    /// Activate superimposed motion of TCP to defined motion
    MoveSuperImposed = 59,
    /// Activate superimposed motion of TCP to defined motion
    MoveSuperImposedDynamic = 60,
    /// Read digital input and output group of RC
    ReadDigitalInputs = 61,
    /// Read digital output group of RC
    ReadDigitalOutputs = 62,
    /// Write digital output group of RC
    WriteDigitalOutputs = 63,
    /// Read integer values on RC
    ReadIntegers = 64,
    /// Read real values on RC
    ReadReals = 65,
    /// Write integer values on RC
    WriteIntegers = 66,
    /// Write real values on RC
    WriteReals = 67,
    /// Set trigger in defined position of path (L = Linear Path) (cartesian) switch periphery.
    MoveLinearCam = 68,
    /// Set a trigger in a defined position of a path. (PTP)
    MoveDirectCam = 69,
    /// Set a trigger in a defined position of a circular path
    MoveCircularCam = 70,
    /// Read analog input of RC
    ReadAnalogInput = 71,
    /// Read analog output of RC
    ReadAnalogOutput = 72,
    /// Write analog output of RC
    WriteAnalogOutput = 73,
    /// Capture trigger Position, measuring input
    MeasuringInput = 74,
    /// Abort triggering of Position, measuring input
    AbortMeasuringInput = 75,
    /// Trigger "Actions" based on I/O related events (e.g. change of DI’s state)
    SetTriggerRegister = 76,
    /// Trigger "Actions" based on physical events (e.g. force limit reached)
    SetTriggerLimit = 77,
    /// Trigger "Actions" based on physical events (e.g. force limit reached)
    SetTriggerUser = 78,
    /// Trigger "Actions" based on incoming error event
    SetTriggerError = 79,
    /// "Action" that initiates specified events when triggered
    ReactAtTrigger = 80,
    /// Wait to process next command in sequence until trigger signal is received
    WaitForTrigger = 81,
    /// Read specific parameter of the robot
    ReadSystemVariable = 82,
    /// Change value of specific vendor parameter
    WriteSystemVariable = 83,
    /// Calculate Forward Kinematic
    CalculateForwardKinematic = 84,
    /// Calculate Inverse Kinematic
    CalculateInverseKinematic = 85,
    /// Calculate cartesian position from existing cartesian position
    CalculateCartesianPosition = 86,
    /// Calculate tool (TCP) with four-point method
    CalculateTool = 87,
    /// Calculate frame with three-point method
    CalculateFrame = 88,
    /// Cancel currently active move command and continue with the next buffered command
    ActivateNextCommand = 89,
    /// Transform a defined position in space
    ShiftPosition = 90,
    /// Trigger an action based on a motion-related parameter (e.g. progress of trajectory)
    SetTriggerMotion = 91,
    /// Release robot arm’s brakes
    OpenBrake = 92,
    /// Call subprogram stored in RC from PLC
    CallSubprogram = 93,
    /// Writes cyclic data of called subprogram
    WriteCallSubprogramCyclic = 94,
    /// Reads cyclic data of called subprogram
    ReadCallSubprogramCyclic = 95,
    /// Stops an active subprogram
    StopSubprogram = 96,
    /// Switch path mode between high and low accuracy
    PathAccuracyMode = 97,
    /// Activate/Deactivate functionality to avoid singularities
    AvoidSingularity = 98,
    /// Enables the RC to apply user-defined force/torque through RA’s TCP movement
    ForceControl = 99,
    /// Commands specified reaction from RA when defined force/torque detected
    ForceLimit = 100,
    /// Read actual force/torque at TCP
    ReadActualForce = 101,
    /// Activate robot cycle brake test and give feedback to PLC
    BrakeTest = 102,
    /// Push robot: Robot calculates opposite vector and moves slowly in that direction
    SoftSwitchTCP = 103,
    /// Create spline on RC from positions stored in PLC
    CreateSpline = 104,
    /// Delete spline previously created on RC
    DeleteSpline = 105,
    /// Move spline previously created on RC
    MoveSpline = 106,
    /// Create and move spline on RC simultaneously
    DynamicSpline = 107,
    /// Automatic detection of load data
    LoadMeasurementAutomatic = 108,
    /// Sequential detection of load data
    LoadMeasurementSequential = 109,
    /// Turn on/off the collision detection
    CollisionDetection = 110,
    /// Move the robot axes by hand
    FreeDrive = 111,
    /// Measure the length of objects in the cartesian space, execution time for specified section of a
    /// job or signal output time of a specified signal
    UnitMeasurement = 112,
    /// Maximum entry
    MAX_ENTRY = 113,
};

/// CmdType
enum class CmdType : UINT {
    /// Handles multiple mechanisms required for operation of the interface
    RobotTask = 0,
    /// Read robot-specific data from the RC
    ReadRobotData = 9002,
    /// Enable/Disable robot into RA power state "Enabled"
    EnableRobot = 1000,
    /// Acknowledgement all pending errors
    GroupReset = 1001,
    /// Read the actual position – TCP: X…RZ + config/Turn, Joint: (J1…E6)
    ReadActualPosition = 5100,
    /// Read the actual position cyclically
    ReadActualPositionCyclic = 1,
    /// Read D-H-parameters of robot
    ReadDHParameter = 5101,
    /// Restart/reboot of the RC
    RestartController = 1101,
    /// Read actual TCP velocity
    ReadActualTCPVelocity = 5111,
    /// Login on RC from PLC
    UserLogin = 1006,
    /// Switch language of robot teach pendant from PLC
    SwitchLanguage = 1005,
    /// Reads and writes specific configuration parameters on RC that are required for the RI to work
    ExchangeConfiguration = 9000,
    /// Set active sequence
    SetSequence = 1004,
    /// Change actual speed override
    ChangeSpeedOverride = 2000,
    /// Read error codes of pending errors and move them into user data block "RobotData"
    ReadMessages = 9001,
    /// Read reference values of robot dynamics for path movement
    ReadRobotReferenceDynamics = 5105,
    /// Change configuration of selected user frame number
    WriteFrameData = 5200,
    /// Change configuration of selected tool number
    WriteToolData = 5205,
    /// Change configuration of selected payload number
    WriteLoadData = 5201,
    /// Write reference values of robot dynamics for path movement
    WriteRobotReferenceDynamics = 5203,
    /// Write default values of dynamic parameters used by move commands
    WriteRobotDefaultDynamics = 5202,
    /// Read default values of dynamic parameters used by move commands
    ReadRobotDefaultDynamics = 5104,
    /// Read content of selected user frame number
    ReadFrameData = 5102,
    /// Read content of selected tool number
    ReadToolData = 5107,
    /// Read content of selected payload number
    ReadLoadData = 5103,
    /// Read actual software limits of the axes Positive and negative Limit of Joint J1…J6, E1…E6
    ReadRobotSWLimits = 5106,
    /// Change robot limits of robot axes (degree)
    WriteRobotSWLimits = 5204,
    /// Switch operation mode of RC (Automatic External, T1 External, T2 External)
    SetOperationMode = 1003,
    /// Read configuration of defined work areas
    ReadWorkArea = 7502,
    /// Define work area
    WriteWorkArea = 7503,
    /// Enable/Disable work areas of RC and check if TCP is inside/outside of active work area
    ActivateWorkArea = 7500,
    /// Monitor enabled work areas
    MonitorWorkArea = 7501,
    /// Jog robot manually
    GroupJog = 2100,
    /// Move the TCP to an absolute cartesian position (linear interpolation)
    MoveLinearAbsolute = 2103,
    /// Move Joints to an absolute cartesian position (Absolute cartesian PTP) (Joint interpolated
    /// movement)
    MoveDirectAbsolute = 2102,
    /// Move all joints to an absolute joint position (Absolute Joint PTP)
    MoveAxesAbsolute = 2101,
    /// Abort actual movement and delete buffer
    GroupStop = 2003,
    /// Interrupt active movement, possible to continue movement
    GroupInterrupt = 2002,
    /// Continue interrupted path
    GroupContinue = 2001,
    /// Move the TCP relative to the actual cartesian position (linear interpolation)
    MoveLinearRelative = 2110,
    /// Move Joints relative to relative cartesian position (Relative cartesian PTP) (Joint interpolated
    /// movement)
    MoveDirectRelative = 2108,
    /// Move all joints relative to actual joint position (Relative Joint PTP)
    MoveAxesRelative = 2105,
    /// Return to path left during active interrupt
    ReturnToPrimary = 2104,
    /// Move the TCP to an absolute joint position (linear interpolation)
    MoveCircularAbsolute = 2106,
    /// Move the TCP relative to the actual cartesian position (circular interpolation)
    MoveCircularRelative = 2107,
    /// Move the TCP relative to a reference cartesian position (linear interpolation)
    MoveLinearOffset = 2112,
    /// Move the TCP relative to a reference cartesian position (PTPT interpolation)
    MoveDirectOffset = 2111,
    /// Set wait command between motion commands
    WaitTime = 7005,
    /// Linear Move to target position through auxiliary position defined by offset in all dimensions
    /// (movement to target position linear)
    MoveApproachLinear = 2201,
    /// Linear Move from actual position to destination through auxiliary position defined by offset in
    /// all dimensions (movement to target position linear)
    MoveDepartLinear = 2203,
    /// Direct Move to target position through auxiliary position defined by offset in all dimensions
    /// (movement to target posi tion PTP)
    MoveApproachDirect = 2200,
    /// Direct Move from actual position to destination through auxiliary position defined by offset in
    /// all dimensions (movement to the target position PTP)
    MoveDepartDirect = 2202,
    /// Move robot into contact with obstruction (mechanical Limit) and hold it in this position
    SearchHardstop = 2500,
    /// Move robot into contact with obstruction (mechanical Limit) and hold it in this position
    SearchHardstopJ = 2501,
    /// Command several interpolated movement of robot arm on linear paths from actual position
    MovePickPlaceLinear = 2205,
    /// Commands interpolated movement of robot arm on a partly undefined path from actual position
    MovePickPlaceDirect = 2204,
    /// Activate conveyor tracking mode
    ActivateConveyorTracking = 2300,
    /// Redefine tracking position for conveyor tracking
    RedefineTrackingPos = 2302,
    /// Synchronize robot with conveyor
    SyncToConveyor = 2303,
    /// Configure conveyor parameters
    ConfigureConveyor = 2301,
    /// Activate superimposed motion of TCP to defined motion
    MoveSuperImposed = 2502,
    /// Activate superimposed motion of TCP to defined motion
    MoveSuperImposedDynamic = 2503,
    /// Read digital input and output group of RC
    ReadDigitalInputs = 6100,
    /// Read digital output group of RC
    ReadDigitalOutputs = 6101,
    /// Write digital output group of RC
    WriteDigitalOutputs = 6104,
    /// Read integer values on RC
    ReadIntegers = 6102,
    /// Read real values on RC
    ReadReals = 6103,
    /// Write integer values on RC
    WriteIntegers = 6105,
    /// Write real values on RC
    WriteReals = 6106,
    /// Set trigger in defined position of path (L = Linear Path) (cartesian) switch periphery.
    MoveLinearCam = 2402,
    /// Set a trigger in a defined position of a path. (PTP)
    MoveDirectCam = 2401,
    /// Set a trigger in a defined position of a circular path
    MoveCircularCam = 2400,
    /// Read analog input of RC
    ReadAnalogInput = 6107,
    /// Read analog output of RC
    ReadAnalogOutput = 6108,
    /// Write analog output of RC
    WriteAnalogOutput = 6109,
    /// Capture trigger Position, measuring input
    MeasuringInput = 6001,
    /// Abort triggering of Position, measuring input
    AbortMeasuringInput = 6000,
    /// Trigger "Actions" based on I/O related events (e.g. change of DI’s state)
    SetTriggerRegister = 3004,
    /// Trigger "Actions" based on physical events (e.g. force limit reached)
    SetTriggerLimit = 3002,
    /// Trigger "Actions" based on physical events (e.g. force limit reached)
    SetTriggerUser = 3005,
    /// Trigger "Actions" based on incoming error event
    SetTriggerError = 3001,
    /// "Action" that initiates specified events when triggered
    ReactAtTrigger = 3000,
    /// Wait to process next command in sequence until trigger signal is received
    WaitForTrigger = 3006,
    /// Read specific parameter of the robot
    ReadSystemVariable = 5109,
    /// Change value of specific vendor parameter
    WriteSystemVariable = 5206,
    /// Calculate Forward Kinematic
    CalculateForwardKinematic = 7203,
    /// Calculate Inverse Kinematic
    CalculateInverseKinematic = 7204,
    /// Calculate cartesian position from existing cartesian position
    CalculateCartesianPosition = 7200,
    /// Calculate tool (TCP) with four-point method
    CalculateTool = 7202,
    /// Calculate frame with three-point method
    CalculateFrame = 7201,
    /// Cancel currently active move command and continue with the next buffered command
    ActivateNextCommand = 7000,
    /// Transform a defined position in space
    ShiftPosition = 7205,
    /// Trigger an action based on a motion-related parameter (e.g. progress of trajectory)
    SetTriggerMotion = 3003,
    /// Release robot arm’s brakes
    OpenBrake = 7100,
    /// Call subprogram stored in RC from PLC
    CallSubprogram = 7001,
    /// Writes cyclic data of called subprogram
    WriteCallSubprogramCyclic = 2,
    /// Reads cyclic data of called subprogram
    ReadCallSubprogramCyclic = 3,
    /// Stops an active subprogram
    StopSubprogram = 7008,
    /// Switch path mode between high and low accuracy
    PathAccuracyMode = 7401,
    /// Activate/Deactivate functionality to avoid singularities
    AvoidSingularity = 7400,
    /// Enables the RC to apply user-defined force/torque through RA’s TCP movement
    ForceControl = 7301,
    /// Commands specified reaction from RA when defined force/torque detected
    ForceLimit = 7302,
    /// Read actual force/torque at TCP
    ReadActualForce = 5110,
    /// Activate robot cycle brake test and give feedback to PLC
    BrakeTest = 7101,
    /// Push robot: Robot calculates opposite vector and moves slowly in that direction
    SoftSwitchTCP = 7300,
    /// Create spline on RC from positions stored in PLC
    CreateSpline = 2600,
    /// Delete spline previously created on RC
    DeleteSpline = 2601,
    /// Move spline previously created on RC
    MoveSpline = 2603,
    /// Create and move spline on RC simultaneously
    DynamicSpline = 2602,
    /// Automatic detection of load data
    LoadMeasurementAutomatic = 7006,
    /// Sequential detection of load data
    LoadMeasurementSequential = 7007,
    /// Turn on/off the collision detection
    CollisionDetection = 7003,
    /// Move the robot axes by hand
    FreeDrive = 7002,
    /// Measure the length of objects in the cartesian space, execution time for specified section of a
    /// job or signal output time of a specified signal
    UnitMeasurement = 7004,
    /// spec 6.3.12 Type 2109 (missing in the library)
    MoveLinearAbsoluteJ = 2109,
    /// create a server log on the RC (spec 6.2.5)
    CreateServerLog = 9003,
    /// read a server log from the RC (spec 6.2.6)
    ReadServerLog = 9004,
    /// read the safe reference position of the RC (spec 6.5.38)
    ReadSafeReferencePosition = 7009,
    /// execute the safe referencing process on the RC (spec 6.5.39)
    SafeReferencing = 7010,
};

/// ConveyorType
enum class ConveyorType : USINT {
    /// Linear Conveyor Tracking (default)
    LINEAR_CONVEYOR_TRACKING = 0,
    /// Circular Conveyor Tracking
    CIRCULAR_CONVEYOR_TRACKING = 1,
};

/// DataType
enum class DataType : USINT {
    /// BOOL
    TYPE_BOOL = 1,
    /// BYTE
    TYPE_BYTE = 2,
    /// WORD
    TYPE_WORD = 3,
    /// DWORD
    TYPE_DWORD = 4,
    /// SINT
    TYPE_SINT = 5,
    /// USINT
    TYPE_USINT = 6,
    /// INT
    TYPE_INT = 7,
    /// UINT
    TYPE_UINT = 8,
    /// DINT
    TYPE_DINT = 9,
    /// UDINT
    TYPE_UDINT = 10,
    /// REAL
    TYPE_REAL = 11,
    /// CHAR
    TYPE_CHAR = 12,
    /// CHAR_ARRAY
    TYPE_CHAR_ARRAY = 13,
};

/// MessageType
enum class MessageType : USINT {
    /// RI related messages
    RI = 1,
    /// RC related messages
    RC = 2,
    /// RA related messages
    RA = 3,
    /// Command related messages
    CMD = 4,
};

/// ReferenceType
enum class ReferenceType : USINT {
    /// Distance is applied in the Tool coordinate system. The setting of the parameter FrameNo will be
    /// ignored.
    TOOL = 0,
    /// Distance is applied in the Frame coordinate system. The settings of the ToolNo are also
    /// effective and must be considered.
    FRAME = 1,
};

/// UnitType
enum class UnitType : USINT {
    /// Volt
    VOLT = 0,
    /// Ampere
    AMPERE = 1,
};

using SequenceFlagEnum = ::srci::SequenceFlag;
using LogLevel = ::srci::Severity;
using LogLevelEnum = ::srci::Severity;
using MessageLevelEnum = ::srci::MessageLevel;
using AbortingModeEnum = ::srci::AbortingMode;
using ProcessingModeEnum = ::srci::ProcessingMode;
using TurnModeEnum = ::srci::TurnMode;
using AreaTypeEnum = ::srci::AreaType;
using IEC_DATE = ::srci::UINT;
using IEC_TIME = ::srci::TOD;

}  // namespace srci
