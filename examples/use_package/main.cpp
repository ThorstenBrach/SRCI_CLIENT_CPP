// SRCI example: your own program with the ready-made package (DLL / .so) of a release.
//
//     my_robot_program [HOST] [PORT] [LENGTH]      default 127.0.0.1 5000 256
//
// Connects to the robot controller (PLC gateway) and reads robot data and position. The robot does not move.
//
// SPDX-License-Identifier: MIT
#include <cstdio>
#include <cstdlib>

#include "srci/api.hpp"
#include "srci/fb.hpp"

using namespace srci;

int main(int argc, char** argv) {
    const char* host = argc > 1 ? argv[1] : "127.0.0.1";
    const int port = argc > 2 ? std::atoi(argv[2]) : 5000;
    const int length = argc > 3 ? std::atoi(argv[3]) : 256;  // telegram length per direction [byte]
    std::printf("srci_client %s, %s:%d, %d byte\n", CLIENT_VERSION, host, port, length);
    try {
        TcpTransport transport(host, port, static_cast<std::size_t>(length), static_cast<std::size_t>(length));
        SrciClient client(transport);
        client.program().ParCfg.Com.LifeSignTimeOut = 500;  // [ms] a PC is no real-time system
        client.wait_initialized();
        client.call([&] {
            const auto& robot = client.program().axes_group.State.RobotData;
            std::printf("robot:  %s, firmware %s\n", robot.RCManufacturer.c_str(), robot.RCFirmwareVersion.c_str());
        });

        MC_ReadActualPositionFB position;
        client.execute(position);
        const auto& j = position.OutCmd.ActualJointPosition;
        std::printf("joints: %.2f %.2f %.2f %.2f %.2f %.2f\n", j.J1, j.J2, j.J3, j.J4, j.J5, j.J6);
    } catch (const std::exception& e) {
        std::printf("ERROR: %s\n", e.what());
        return 1;
    }
    std::printf("done\n");
    return 0;
}
