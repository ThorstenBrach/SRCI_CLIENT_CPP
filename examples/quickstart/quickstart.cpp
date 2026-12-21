// SRCI quickstart: connect, switch on the robot, move, switch off - one program, top to bottom.
//
//     quickstart [--host 192.168.2.10] [--port 5000] [--yes]      robot behind the PLC gateway (THE ROBOT MOVES)
//
// The poses are made for a JAKA MiniCobo (zero position = arm straight up, reach 580 mm). For another
// robot change READY_POSE and RECTANGLE. Try new poses with a low OVERRIDE first.
//
// SPDX-License-Identifier: MIT
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "srci/api.hpp"
#include "srci/fb.hpp"

using namespace srci;

// ============================================================================= settings

const char* const HOST = "192.168.2.10";  // PLC bridge (SRCI_SERVER_BRIDGE_TCP_IP, FB_SrciTcpIpBridge)
constexpr int PORT = 5000;
constexpr int TELEGRAM_LENGTH = 256;  // bytes per direction, as configured in the PLC / robot
constexpr UINT OVERRIDE = 100;        // speed override [%] for all moves (first run on a new robot: 30)
constexpr REAL VELOCITY = 50.0F;      // velocity of each move [% of the reference velocity]

// elbow-bent pose [deg]: shoulder (J2) and elbow (J3) bent - away from the stretched arm;
// J5 = 90 keeps the wrist away from its singularity (J5 = 0)
constexpr REAL READY_POSE[6] = {0.0F, 30.0F, 60.0F, 0.0F, 90.0F, 0.0F};
constexpr REAL RECTANGLE[2] = {150.0F, 150.0F};  // size in X and Y [mm], horizontal, starting at the TCP of READY_POSE
// blending at the corners of the rectangle (spec table 6-9); not every RC supports every mode -
// an unsupported mode is rejected with 16#8E05 (JAKA MiniCobo, firmware 1.7.1: only
// MAX_CORNER_DEVIATION - probe it with examples/jaka_minicobo: minicobo blending):
//   MAX_CORNER_DEVIATION  parameter = max. deviation from the corner [mm]
//   CORNER_DISTANCE       parameter = radius [mm]
//   RAMP_OVERLAP          parameter = overlap of the ramps [%] 0..100
//   EXACT_STOP            no blending (the robot stops at every corner)
constexpr BlendingMode BLENDING_MODE = BlendingMode::MAX_CORNER_DEVIATION;
constexpr REAL BLENDING_PARAMETER = 50.0F;  // well visible; at most about half of the shorter side
// TurnMode and ConfigMode (shoulder, elbow, wrist) of the linear moves - optional parameters, not every RC
// supports every value (16#8E10 TurnMode, 16#8E09 ConfigMode not supported). The start values are TurnMode
// FREE and ConfigMode SAME; the JAKA rejects TurnMode USE_TURN_NUMBER and SAME.
constexpr TurnMode TURN_MODE = TurnMode::FREE;
constexpr double REACH[2] = {150.0, 520.0};  // distance of the corners from the base axis [mm] (MiniCobo: 580)

namespace {

void print_joints(const char* text, const RobotJointPosition& p) {
    std::printf("%-19s J1..J6 = %.1f %.1f %.1f %.1f %.1f %.1f\n", text, p.J1, p.J2, p.J3, p.J4, p.J5, p.J6);
}

/// The moves; the robot is switched on.
void moves(SrciClient& client) {
    // start position (joints and TCP)
    MC_ReadActualPositionFB read;
    client.execute(read);
    const RobotJointPosition start = read.OutCmd.ActualJointPosition;
    print_joints("start:", start);

    // 1. joint move (PTP) into the elbow-bent pose
    MC_MoveAxesAbsoluteFB move_axes;
    auto& joints = move_axes.ParCmd.JointPosition;
    joints = start;  // keeps the external axes
    joints.J1 = READY_POSE[0];
    joints.J2 = READY_POSE[1];
    joints.J3 = READY_POSE[2];
    joints.J4 = READY_POSE[3];
    joints.J5 = READY_POSE[4];
    joints.J6 = READY_POSE[5];
    move_axes.ParCmd.VelocityRate = VELOCITY;
    client.execute(move_axes, 60.0);
    std::printf("1. elbow-bent pose\n");

    // 2..5. rectangle with linear moves in the horizontal plane, orientation unchanged, blended corners
    client.execute(read);
    const RobotCartesianPosition corner = read.OutCmd.ActualCartesianPosition;  // TCP in the elbow-bent pose
    std::printf("   TCP:             X=%.1f Y=%.1f Z=%.1f mm\n", corner.X, corner.Y, corner.Z);
    const REAL offsets[4][2] = {{RECTANGLE[0], 0.0F}, {RECTANGLE[0], RECTANGLE[1]}, {0.0F, RECTANGLE[1]}, {0.0F, 0.0F}};
    bool reachable = true;
    for (const auto& o : offsets) {
        const double r = std::hypot(corner.X + o[0], corner.Y + o[1]);
        reachable = reachable && r >= REACH[0] && r <= REACH[1];
    }
    if (!reachable) {
        std::printf("rectangle skipped: a corner is outside %.0f..%.0f mm from the base axis - change READY_POSE or RECTANGLE\n",
                    REACH[0], REACH[1]);
    } else {
        // execute() waits until a move is DONE -> the robot stops at every corner. For blending, all moves
        // are sent in advance: one function block instance per move, start() only gives the rising edge on
        // Execute, the RC buffers the moves (AbortingMode BUFFER, the default) and blends into the next one.
        // create(): the blocks belong to the client, so they still exist if an error ends this function.
        std::vector<MC_MoveLinearAbsoluteFB*> rectangle;
        for (const auto& o : offsets) {
            auto& move = client.create<MC_MoveLinearAbsoluteFB>();
            move.ParCmd.Position = corner;
            move.ParCmd.Position.X += o[0];
            move.ParCmd.Position.Y += o[1];
            move.ParCmd.VelocityRate = VELOCITY;
            move.ParCmd.TurnMode = TURN_MODE;
            move.ParCmd.BlendingMode = BLENDING_MODE;  // blend into the next move
            move.ParCmd.BlendingParameter[0] = BLENDING_PARAMETER;
            rectangle.push_back(&move);
        }
        rectangle.back()->ParCmd.BlendingMode = BlendingMode::EXACT_STOP;  // the last move stops exactly
        const auto started = std::chrono::steady_clock::now();
        for (auto* move : rectangle) client.start(*move);  // send all moves, do not wait
        int n = 2;
        for (auto* move : rectangle) {
            client.wait_done(*move, 60.0);  // Done in this order; resets Execute
            std::printf("%d. linear to X=%.1f Y=%.1f\n", n++, move->ParCmd.Position.X, move->ParCmd.Position.Y);
        }
        // compare with BLENDING_MODE = EXACT_STOP: blended corners must be clearly faster
        const std::chrono::duration<double> time = std::chrono::steady_clock::now() - started;
        std::printf("   rectangle in %.1f s\n", time.count());
    }

    // 6. your moves here - e.g. 50 mm up in a straight line:
    //     MC_MoveLinearAbsoluteFB up;
    //     up.ParCmd.Position = corner;
    //     up.ParCmd.Position.Z += 50.0F;
    //     up.ParCmd.TurnMode = TURN_MODE;
    //     up.ParCmd.VelocityRate = VELOCITY;
    //     client.execute(up, 60.0);

    // 7. joint move back to the start position
    joints = start;
    client.execute(move_axes, 60.0);
    client.execute(read);
    print_joints("7. back at start:", read.OutCmd.ActualJointPosition);
}

void configure(RobotTaskParCfg& cfg) {
    // Parameters of the RobotTask (input ParCfg), used for the initialization. The lines commented out
    // show the default value.

    // --- communication (the telegram lengths are set by the client)
    cfg.Com.LifeSignTimeOut = 500;  // [ms] connection lost if the LifeSign stops (default 50; JAKA: >= 300)
    // cfg.Com.TwoSequences = false;                       // 2nd sequence in the telegram

    // --- client: synchronization of the user data with the RC: [0] at the start, [1] while running
    // SyncMode: NO_SYNCHRONIZATION, CLIENT_TO_SERVER, SERVER_TO_CLIENT, AUTOMATIC
    auto& sync = cfg.Plc.Parameter.SynchronizationModes;
    sync.Tool[0] = sync.Tool[1] = SyncMode::NO_SYNCHRONIZATION;
    // also sync.Frame, .Load, .WorkAreas (needs ReadWorkArea, not Core), .SWLimits, .DefaultDynamics,
    // .ReferenceDynamics

    // --- robot controller
    cfg.Rob.Parameter.MessageLevel = MessageLevel::WARNING;  // messages of the RC from: DEBUG, INFO, WARNING, ERROR
    // cfg.Rob.Parameter.WaitAtBlendingZone = false;       // false: blending zone may be left without the next command
    // cfg.Rob.Parameter.DelayTime = 0;                    // [ms] wait before the 1st move of an empty queue
    // cfg.Rob.Parameter.WaitForNrOfCmd = 0;               // moves needed before the RC starts (blending)

    // optional cyclic data RC -> PLC (in every telegram, e.g. for MC_ReadActualPositionCyclicFB)
    // cfg.Rob.OptionalCyclic.UseCartesianPosition = false;
    // cfg.Rob.OptionalCyclic.UseJointPosition = false;
}

}  // namespace

int main(int argc, char** argv) {
    std::string host = HOST;
    int port = PORT;
    bool confirmed = false;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--yes") {
            confirmed = true;
        } else if (arg == "--host" && i + 1 < argc) {
            host = argv[++i];
        } else if (arg == "--port" && i + 1 < argc) {
            port = std::atoi(argv[++i]);
        } else {
            std::printf("usage: quickstart [--host %s] [--port %d] [--yes]\n", HOST, PORT);
            return 2;
        }
    }
    if (!confirmed) {
        std::printf("THE ROBOT WILL MOVE. Is the working area clear? [y/n] ");
        std::string answer;
        std::getline(std::cin, answer);
        if (answer != "y" && answer != "yes") {
            std::printf("cancelled\n");
            return 0;
        }
    }

    try {
        // the client runs the RobotTask cyclically in the background (like a PLC task)
        TcpTransport transport(host, port, TELEGRAM_LENGTH, TELEGRAM_LENGTH);
        SrciClient client(transport);
        configure(client.program().ParCfg);

        // RobotTask: initializes the interface, reads robot data and configuration
        client.wait_initialized(15.0);
        const auto& robot = client.program().axes_group.State.RobotData;
        std::printf("connected: %s %s, firmware %s\n", robot.RCManufacturer.c_str(), robot.RCOrderID.c_str(),
                    robot.RCFirmwareVersion.c_str());

        // reset pending errors
        client.execute<MC_GroupResetFB>();

        // switch on the robot (power, brakes released) - Enable stays TRUE until client.disable(enable)
        auto& enable = client.create<MC_EnableRobotFB>();
        client.enable(enable);
        std::printf("robot enabled\n");

        try {
            // speed override for all following moves
            MC_ChangeSpeedOverrideFB override_;
            override_.ParCmd.Override = OVERRIDE;
            client.execute(override_);
            moves(client);
        } catch (const std::exception& e) {  // stop the robot, then switch it off
            std::printf("\nstopping the robot: %s\n", e.what());
            client.execute<MC_GroupStopFB>(5.0, false);
            client.disable(enable);
            return 1;
        }
        client.disable(enable);
        std::printf("robot disabled\ndone\n");
        return 0;
    } catch (const std::exception& e) {
        std::printf("ERROR: %s\n", e.what());
        return 1;
    }
}
