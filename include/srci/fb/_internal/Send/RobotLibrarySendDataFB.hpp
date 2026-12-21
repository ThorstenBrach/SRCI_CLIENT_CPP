// SRCI Robot Library - C++ client: RobotLibrarySendDataFB (ST source: POUs/_internal/Send/RobotLibrarySendDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataBaseFB.hpp"

namespace srci {

class RobotLibrarySendDataFB : public RobotLibrarySendDataBaseFB {
public:
    RobotLibrarySendDataFB() {}
    RobotLibrarySendDataFB(const RobotLibrarySendDataFB&) = delete;
    RobotLibrarySendDataFB& operator=(const RobotLibrarySendDataFB&) = delete;

    // VAR_INPUT
    // Payload
    BYTE* Payload = nullptr;
    // Size of the Payload array
    UDINT PayLoadSize = 0;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    // Resets the payload buffer, the payload pointer and the payload length
    void Reset() override;
    virtual void SetLifeSignFooter(BYTE LifeSign);
    void UpdatePointer() override;
};

}  // namespace srci
