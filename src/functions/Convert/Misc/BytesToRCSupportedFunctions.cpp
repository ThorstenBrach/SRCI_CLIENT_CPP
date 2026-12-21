// SRCI Robot Library - C++ client: BytesToRCSupportedFunctions (ST source: Functions/Convert/Misc/BytesToRCSupportedFunctions.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/BytesToRCSupportedFunctions.hpp"

namespace srci {

RCSupportedFunctions BytesToRCSupportedFunctions(const ARRAY<0, 18, BYTE>& Bytes) {
    RCSupportedFunctions BytesToRCSupportedFunctions = RCSupportedFunctions();
    // Byte 00 - Bit 0
    BytesToRCSupportedFunctions.Reserved = bit(Bytes[0], 0);
    // Byte 00 - Bit 1
    BytesToRCSupportedFunctions.ReadRobotData = bit(Bytes[0], 1);
    // Byte 00 - Bit 2
    BytesToRCSupportedFunctions.EnableRobot = bit(Bytes[0], 2);
    // Byte 00 - Bit 3
    BytesToRCSupportedFunctions.GroupReset = bit(Bytes[0], 3);
    // Byte 00 - Bit 4
    BytesToRCSupportedFunctions.ReadActualPosition = bit(Bytes[0], 4);
    // Byte 00 - Bit 5
    BytesToRCSupportedFunctions.ReadActualPositionCyclic = bit(Bytes[0], 5);
    // Byte 00 - Bit 6
    BytesToRCSupportedFunctions.ExchangeConfiguration = bit(Bytes[0], 6);
    // Byte 00 - Bit 7
    BytesToRCSupportedFunctions.SetSequence = bit(Bytes[0], 7);

    // Byte 01 - Bit 0
    BytesToRCSupportedFunctions.ChangeSpeedOverride = bit(Bytes[1], 0);
    // Byte 01 - Bit 1
    BytesToRCSupportedFunctions.ReadMessages = bit(Bytes[1], 1);
    // Byte 01 - Bit 2
    BytesToRCSupportedFunctions.ReadRobotReferenceDynamics = bit(Bytes[1], 2);
    // Byte 01 - Bit 3
    BytesToRCSupportedFunctions.WriteFrameData = bit(Bytes[1], 3);
    // Byte 01 - Bit 4
    BytesToRCSupportedFunctions.WriteToolData = bit(Bytes[1], 4);
    // Byte 01 - Bit 5
    BytesToRCSupportedFunctions.WriteLoadData = bit(Bytes[1], 5);
    // Byte 01 - Bit 6
    BytesToRCSupportedFunctions.WriteRobotReferenceDynamics = bit(Bytes[1], 6);
    // Byte 01 - Bit 7
    BytesToRCSupportedFunctions.WriteRobotDefaultDynamics = bit(Bytes[1], 7);

    // Byte 02 - Bit 0
    BytesToRCSupportedFunctions.ReadRobotDefaultDynamics = bit(Bytes[2], 0);
    // Byte 02 - Bit 1
    BytesToRCSupportedFunctions.ReadFrameData = bit(Bytes[2], 1);
    // Byte 02 - Bit 2
    BytesToRCSupportedFunctions.ReadToolData = bit(Bytes[2], 2);
    // Byte 02 - Bit 3
    BytesToRCSupportedFunctions.ReadLoadData = bit(Bytes[2], 3);
    // Byte 02 - Bit 4
    BytesToRCSupportedFunctions.ReadRobotSWLimits = bit(Bytes[2], 4);
    // Byte 02 - Bit 5
    BytesToRCSupportedFunctions.GroupJog = bit(Bytes[2], 5);
    // Byte 02 - Bit 6
    BytesToRCSupportedFunctions.MoveLinearAbsolute = bit(Bytes[2], 6);
    // Byte 02 - Bit 7
    BytesToRCSupportedFunctions.MoveDirectAbsolute = bit(Bytes[2], 7);

    // Byte 03 - Bit 0
    BytesToRCSupportedFunctions.MoveAxesAbsolute = bit(Bytes[3], 0);
    // Byte 03 - Bit 1
    BytesToRCSupportedFunctions.GroupStop = bit(Bytes[3], 1);
    // Byte 03 - Bit 2
    BytesToRCSupportedFunctions.GroupContinue = bit(Bytes[3], 2);
    // Byte 03 - Bit 3
    BytesToRCSupportedFunctions.GroupInterrupt = bit(Bytes[3], 3);
    // Byte 03 - Bit 4
    BytesToRCSupportedFunctions.ReturnToPrimary = bit(Bytes[3], 4);
    // Byte 03 - Bit 5
    BytesToRCSupportedFunctions.MoveLinearAbsoluteJ = bit(Bytes[3], 5);
    // Byte 03 - Bit 6
    BytesToRCSupportedFunctions.MoveDirectRelative = bit(Bytes[3], 6);
    // Byte 03 - Bit 7
    BytesToRCSupportedFunctions.MoveAxesRelative = bit(Bytes[3], 7);

    // Byte 04 - Bit 0
    BytesToRCSupportedFunctions.MoveCircularAbsolute = bit(Bytes[4], 0);
    // Byte 04 - Bit 1
    BytesToRCSupportedFunctions.MoveCircularRelative = bit(Bytes[4], 1);
    // Byte 04 - Bit 2
    BytesToRCSupportedFunctions.MoveLinearOffset = bit(Bytes[4], 2);
    // Byte 04 - Bit 3
    BytesToRCSupportedFunctions.MoveDirectOffset = bit(Bytes[4], 3);
    // Byte 04 - Bit 4
    BytesToRCSupportedFunctions.WaitTime = bit(Bytes[4], 4);
    // Byte 04 - Bit 5
    BytesToRCSupportedFunctions.ReadDigitalInputs = bit(Bytes[4], 5);
    // Byte 04 - Bit 6
    BytesToRCSupportedFunctions.ReadDigitalOutputs = bit(Bytes[4], 6);
    // Byte 04 - Bit 7
    BytesToRCSupportedFunctions.WriteDigitalOutputs = bit(Bytes[4], 7);

    // Byte 05 - Bit 0
    BytesToRCSupportedFunctions.ReadIntegers = bit(Bytes[5], 0);
    // Byte 05 - Bit 1
    BytesToRCSupportedFunctions.ReadReals = bit(Bytes[5], 1);
    // Byte 05 - Bit 2
    BytesToRCSupportedFunctions.WriteIntegers = bit(Bytes[5], 2);
    // Byte 05 - Bit 3
    BytesToRCSupportedFunctions.WriteReals = bit(Bytes[5], 3);
    // Byte 05 - Bit 4
    BytesToRCSupportedFunctions.MoveLinearCam = bit(Bytes[5], 4);
    // Byte 05 - Bit 5
    BytesToRCSupportedFunctions.MoveDirectCam = bit(Bytes[5], 5);
    // Byte 05 - Bit 6
    BytesToRCSupportedFunctions.MoveCircularCam = bit(Bytes[5], 6);
    // Byte 05 - Bit 7
    BytesToRCSupportedFunctions.SetTriggerRegister = bit(Bytes[5], 7);

    // Byte 06 - Bit 0
    BytesToRCSupportedFunctions.SetTriggerLimit = bit(Bytes[6], 0);
    // Byte 06 - Bit 1
    BytesToRCSupportedFunctions.SetTriggerUser = bit(Bytes[6], 1);
    // Byte 06 - Bit 2
    BytesToRCSupportedFunctions.SetTriggerError = bit(Bytes[6], 2);
    // Byte 06 - Bit 3
    BytesToRCSupportedFunctions.ReactAtTrigger = bit(Bytes[6], 3);
    // Byte 06 - Bit 4
    BytesToRCSupportedFunctions.WaitForTrigger = bit(Bytes[6], 4);
    // Byte 06 - Bit 5
    BytesToRCSupportedFunctions.ReadSystemVariable = bit(Bytes[6], 5);
    // Byte 06 - Bit 6
    BytesToRCSupportedFunctions.WriteSystemVariable = bit(Bytes[6], 6);
    // Byte 06 - Bit 7
    BytesToRCSupportedFunctions.CalculateForwardKinematic = bit(Bytes[6], 7);

    // Byte 07 - Bit 0
    BytesToRCSupportedFunctions.CalculateInverseKinematic = bit(Bytes[7], 0);
    // Byte 07 - Bit 1
    BytesToRCSupportedFunctions.CalculateCartesianPosition = bit(Bytes[7], 1);
    // Byte 07 - Bit 2
    BytesToRCSupportedFunctions.CalculateTool = bit(Bytes[7], 2);
    // Byte 07 - Bit 3
    BytesToRCSupportedFunctions.CalculateFrame = bit(Bytes[7], 3);
    // Byte 07 - Bit 4
    BytesToRCSupportedFunctions.ActivateNextCommand = bit(Bytes[7], 4);
    // Byte 07 - Bit 5
    BytesToRCSupportedFunctions.ShiftPosition = bit(Bytes[7], 5);
    // Byte 07 - Bit 6
    BytesToRCSupportedFunctions.CallSubprogram = bit(Bytes[7], 6);
    // Byte 07 - Bit 7
    BytesToRCSupportedFunctions.MoveLinearRelative = bit(Bytes[7], 7);

    // Byte 08 - Bit 0
    BytesToRCSupportedFunctions.WriteCallSubprogramCyclic = bit(Bytes[8], 0);
    // Byte 08 - Bit 1
    BytesToRCSupportedFunctions.ReadCallSubprogramCyclic = bit(Bytes[8], 1);
    // Byte 08 - Bit 2
    BytesToRCSupportedFunctions.StopSubprogram = bit(Bytes[8], 2);
    // Byte 08 - Bit 3
    BytesToRCSupportedFunctions.ReadDHParameter = bit(Bytes[8], 3);
    // Byte 08 - Bit 4
    BytesToRCSupportedFunctions.RestartController = bit(Bytes[8], 4);
    // Byte 08 - Bit 5
    BytesToRCSupportedFunctions.ReadActualTCPVelocity = bit(Bytes[8], 5);
    // Byte 08 - Bit 6
    BytesToRCSupportedFunctions.UserLogin = bit(Bytes[8], 6);
    // Byte 08 - Bit 7
    BytesToRCSupportedFunctions.SwitchLanguage = bit(Bytes[8], 7);

    // Byte 09 - Bit 0
    BytesToRCSupportedFunctions.WriteRobotSWLimits = bit(Bytes[9], 0);
    // Byte 09 - Bit 1
    BytesToRCSupportedFunctions.SetOperationMode = bit(Bytes[9], 1);
    // Byte 09 - Bit 2
    BytesToRCSupportedFunctions.ReadWorkArea = bit(Bytes[9], 2);
    // Byte 09 - Bit 3
    BytesToRCSupportedFunctions.WriteWorkArea = bit(Bytes[9], 3);
    // Byte 09 - Bit 4
    BytesToRCSupportedFunctions.ActivateWorkArea = bit(Bytes[9], 4);
    // Byte 09 - Bit 5
    BytesToRCSupportedFunctions.MonitorWorkArea = bit(Bytes[9], 5);
    // Byte 09 - Bit 6
    BytesToRCSupportedFunctions.MoveApproachLinear = bit(Bytes[9], 6);
    // Byte 09 - Bit 7
    BytesToRCSupportedFunctions.MoveDepartLinear = bit(Bytes[9], 7);

    // Byte 10 - Bit 0
    BytesToRCSupportedFunctions.MoveApproachDirect = bit(Bytes[10], 0);
    // Byte 10 - Bit 1
    BytesToRCSupportedFunctions.MoveDepartDirect = bit(Bytes[10], 1);
    // Byte 10 - Bit 2
    BytesToRCSupportedFunctions.SearchHardstop = bit(Bytes[10], 2);
    // Byte 10 - Bit 3
    BytesToRCSupportedFunctions.SearchHardstopJ = bit(Bytes[10], 3);
    // Byte 10 - Bit 4
    BytesToRCSupportedFunctions.MovePickPlaceLinear = bit(Bytes[10], 4);
    // Byte 10 - Bit 5
    BytesToRCSupportedFunctions.MovePickPlaceDirect = bit(Bytes[10], 5);
    // Byte 10 - Bit 6
    BytesToRCSupportedFunctions.ActivateConveyorTracking = bit(Bytes[10], 6);
    // Byte 10 - Bit 7
    BytesToRCSupportedFunctions.RedefineTrackingPosition = bit(Bytes[10], 7);

    // Byte 11 - Bit 0
    BytesToRCSupportedFunctions.SyncToConveyor = bit(Bytes[11], 0);
    // Byte 11 - Bit 1
    BytesToRCSupportedFunctions.ConfigureConveyor = bit(Bytes[11], 1);
    // Byte 11 - Bit 2
    BytesToRCSupportedFunctions.MoveSuperImposed = bit(Bytes[11], 2);
    // Byte 11 - Bit 3
    BytesToRCSupportedFunctions.MoveSuperImposedDynamic = bit(Bytes[11], 3);
    // Byte 11 - Bit 4
    BytesToRCSupportedFunctions.ReadAnalogInput = bit(Bytes[11], 4);
    // Byte 11 - Bit 5
    BytesToRCSupportedFunctions.ReadAnalogOutput = bit(Bytes[11], 5);
    // Byte 11 - Bit 6
    BytesToRCSupportedFunctions.WriteAnalogOutput = bit(Bytes[11], 6);
    // Byte 11 - Bit 7
    BytesToRCSupportedFunctions.MeasuringInput = bit(Bytes[11], 7);

    // Byte 12 - Bit 0
    BytesToRCSupportedFunctions.AbortMeasuringInput = bit(Bytes[12], 0);
    // Byte 12 - Bit 1
    BytesToRCSupportedFunctions.SetTriggerMotion = bit(Bytes[12], 1);
    // Byte 12 - Bit 2
    BytesToRCSupportedFunctions.OpenBrake = bit(Bytes[12], 2);
    // Byte 12 - Bit 3
    BytesToRCSupportedFunctions.PathAccuracyMode = bit(Bytes[12], 3);
    // Byte 12 - Bit 4
    BytesToRCSupportedFunctions.AvoidSingularity = bit(Bytes[12], 4);
    // Byte 12 - Bit 5
    BytesToRCSupportedFunctions.ForceControl = bit(Bytes[12], 5);
    // Byte 12 - Bit 6
    BytesToRCSupportedFunctions.ForceLimit = bit(Bytes[12], 6);
    // Byte 12 - Bit 7
    BytesToRCSupportedFunctions.ReadActualForce = bit(Bytes[12], 7);

    // Byte 13 - Bit 0
    BytesToRCSupportedFunctions.BrakeTest = bit(Bytes[13], 0);
    // Byte 13 - Bit 1
    BytesToRCSupportedFunctions.SoftSwitchTCP = bit(Bytes[13], 1);
    // Byte 13 - Bit 2
    BytesToRCSupportedFunctions.CreateSpline = bit(Bytes[13], 2);
    // Byte 13 - Bit 3
    BytesToRCSupportedFunctions.DeleteSpline = bit(Bytes[13], 3);
    // Byte 13 - Bit 4
    BytesToRCSupportedFunctions.MoveSpline = bit(Bytes[13], 4);
    // Byte 13 - Bit 5
    BytesToRCSupportedFunctions.DynamicSpline = bit(Bytes[13], 5);
    // Byte 13 - Bit 6
    BytesToRCSupportedFunctions.LoadMeasurementAutomatic = bit(Bytes[13], 6);
    // Byte 13 - Bit 7
    BytesToRCSupportedFunctions.LoadMeasurementSequential = bit(Bytes[13], 7);

    // Byte 14 - Bit 0
    BytesToRCSupportedFunctions.CollisionDetection = bit(Bytes[14], 0);
    // Byte 14 - Bit 1
    BytesToRCSupportedFunctions.FreeDrive = bit(Bytes[14], 1);
    // Byte 14 - Bit 2
    BytesToRCSupportedFunctions.UnitMeasurement = bit(Bytes[14], 2);
    // Byte 14 - Bit 3
    BytesToRCSupportedFunctions.Byte14Bit03 = bit(Bytes[14], 3);
    // Byte 14 - Bit 4
    BytesToRCSupportedFunctions.Byte14Bit04 = bit(Bytes[14], 4);
    // Byte 14 - Bit 5
    BytesToRCSupportedFunctions.Byte14Bit05 = bit(Bytes[14], 5);
    // Byte 14 - Bit 6
    BytesToRCSupportedFunctions.Byte14Bit06 = bit(Bytes[14], 6);
    // Byte 14 - Bit 7
    BytesToRCSupportedFunctions.Byte14Bit07 = bit(Bytes[14], 7);

    // Byte 15 - Bit 0
    BytesToRCSupportedFunctions.Byte15Bit00 = bit(Bytes[15], 0);
    // Byte 15 - Bit 1
    BytesToRCSupportedFunctions.Byte15Bit01 = bit(Bytes[15], 1);
    // Byte 15 - Bit 2
    BytesToRCSupportedFunctions.Byte15Bit02 = bit(Bytes[15], 2);
    // Byte 15 - Bit 3
    BytesToRCSupportedFunctions.Byte15Bit03 = bit(Bytes[15], 3);
    // Byte 15 - Bit 4
    BytesToRCSupportedFunctions.Byte15Bit04 = bit(Bytes[15], 4);
    // Byte 15 - Bit 5
    BytesToRCSupportedFunctions.Byte15Bit05 = bit(Bytes[15], 5);
    // Byte 15 - Bit 6
    BytesToRCSupportedFunctions.Byte15Bit06 = bit(Bytes[15], 6);
    // Byte 15 - Bit 7
    BytesToRCSupportedFunctions.Byte15Bit07 = bit(Bytes[15], 7);

    // Byte 16 - Bit 0
    BytesToRCSupportedFunctions.Byte16Bit00 = bit(Bytes[16], 0);
    // Byte 15 - Bit 1
    BytesToRCSupportedFunctions.Byte16Bit01 = bit(Bytes[16], 1);
    // Byte 15 - Bit 2
    BytesToRCSupportedFunctions.Byte16Bit02 = bit(Bytes[16], 2);
    // Byte 15 - Bit 3
    BytesToRCSupportedFunctions.Byte16Bit03 = bit(Bytes[16], 3);
    // Byte 15 - Bit 4
    BytesToRCSupportedFunctions.Byte16Bit04 = bit(Bytes[16], 4);
    // Byte 15 - Bit 5
    BytesToRCSupportedFunctions.Byte16Bit05 = bit(Bytes[16], 5);
    // Byte 15 - Bit 6
    BytesToRCSupportedFunctions.Byte16Bit06 = bit(Bytes[16], 6);
    // Byte 15 - Bit 7
    BytesToRCSupportedFunctions.Byte16Bit07 = bit(Bytes[16], 7);

    // Byte 17 - Bit 0
    BytesToRCSupportedFunctions.Byte17Bit00 = bit(Bytes[17], 0);
    // Byte 17 - Bit 1
    BytesToRCSupportedFunctions.Byte17Bit01 = bit(Bytes[17], 1);
    // Byte 17 - Bit 2
    BytesToRCSupportedFunctions.Byte17Bit02 = bit(Bytes[17], 2);
    // Byte 17 - Bit 3
    BytesToRCSupportedFunctions.Byte17Bit03 = bit(Bytes[17], 3);
    // Byte 17 - Bit 4
    BytesToRCSupportedFunctions.Byte17Bit04 = bit(Bytes[17], 4);
    // Byte 17 - Bit 5
    BytesToRCSupportedFunctions.Byte17Bit05 = bit(Bytes[17], 5);
    // Byte 17 - Bit 6
    BytesToRCSupportedFunctions.Byte17Bit06 = bit(Bytes[17], 6);
    // Byte 17 - Bit 7
    BytesToRCSupportedFunctions.Byte17Bit07 = bit(Bytes[17], 7);

    // Byte 18 - Bit 0
    BytesToRCSupportedFunctions.Byte18Bit00 = bit(Bytes[18], 0);
    // Byte 18 - Bit 1
    BytesToRCSupportedFunctions.Byte18Bit01 = bit(Bytes[18], 1);
    // Byte 18 - Bit 2
    BytesToRCSupportedFunctions.Byte18Bit02 = bit(Bytes[18], 2);
    // Byte 18 - Bit 3
    BytesToRCSupportedFunctions.Byte18Bit03 = bit(Bytes[18], 3);
    // Byte 18 - Bit 4
    BytesToRCSupportedFunctions.Byte18Bit04 = bit(Bytes[18], 4);
    // Byte 18 - Bit 5
    BytesToRCSupportedFunctions.Byte18Bit05 = bit(Bytes[18], 5);
    // Byte 18 - Bit 6
    BytesToRCSupportedFunctions.Byte18Bit06 = bit(Bytes[18], 6);
    // Byte 18 - Bit 7
    BytesToRCSupportedFunctions.Byte18Bit07 = bit(Bytes[18], 7);
    return BytesToRCSupportedFunctions;
}

}  // namespace srci
