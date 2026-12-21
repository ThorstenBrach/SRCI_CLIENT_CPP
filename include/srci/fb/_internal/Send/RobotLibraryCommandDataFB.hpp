// SRCI Robot Library - C++ client: RobotLibraryCommandDataFB (ST source: POUs/_internal/Send/RobotLibraryCommandDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataBaseFB.hpp"

namespace srci {

class RobotLibraryCommandDataFB : public RobotLibrarySendDataBaseFB {
public:
    RobotLibraryCommandDataFB() {}

    // VAR_INPUT
    // Payload
    ARRAY<0, RobotLibraryParameter::PARAMETER_PAYLOAD_MAX, BYTE> Payload;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    // Resets the payload buffer, the payload pointer and the payload length
    void Reset() override;
    void UpdatePointer() override;
};

}  // namespace srci
