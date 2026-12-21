// SRCI Robot Library - C++ client: RobotLibraryRecvDataFB (ST source: POUs/_internal/Recv/RobotLibraryRecvDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryRecvDataBaseFB.hpp"

namespace srci {

class RobotLibraryRecvDataFB : public RobotLibraryRecvDataBaseFB {
public:
    RobotLibraryRecvDataFB() {}
    RobotLibraryRecvDataFB(const RobotLibraryRecvDataFB&) = delete;
    RobotLibraryRecvDataFB& operator=(const RobotLibraryRecvDataFB&) = delete;

    // VAR_INPUT
    // Payload
    BYTE* Payload = nullptr;
    // Size of the Payload array
    UDINT PayLoadSize = 0;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BYTE GetLifeSignFooter();
    void UpdatePointer() override;
};

}  // namespace srci
