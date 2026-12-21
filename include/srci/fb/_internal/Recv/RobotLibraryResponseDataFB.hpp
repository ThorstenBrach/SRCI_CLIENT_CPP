// SRCI Robot Library - C++ client: RobotLibraryResponseDataFB (ST source: POUs/_internal/Recv/RobotLibraryResponseDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryRecvDataBaseFB.hpp"

namespace srci {

class RobotLibraryResponseDataFB : public RobotLibraryRecvDataBaseFB {
public:
    RobotLibraryResponseDataFB() {}

    // VAR_INPUT
    // Payload
    ARRAY<0, RobotLibraryParameter::RESPONSE_PAYLOAD_MAX, BYTE> Payload;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    // Resets the payload buffer, the payload pointer and the payload length
    void Reset() override;
    void UpdatePointer() override;
    virtual BOOL IsPayloadRemaining();
};

}  // namespace srci
