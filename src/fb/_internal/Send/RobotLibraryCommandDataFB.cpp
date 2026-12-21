// SRCI Robot Library - C++ client: RobotLibraryCommandDataFB (ST source: POUs/_internal/Send/RobotLibraryCommandDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataBaseFB.hpp"

namespace srci {

void RobotLibraryCommandDataFB::operator()() {
}

void RobotLibraryCommandDataFB::Reset() {
    RobotLibrarySendDataBaseFB::Reset();

    // Reset payload buffer
    SysDepMemSet(adr(&Payload), 0, UDINT(sizeof(ARRAY<0, RobotLibraryParameter::PARAMETER_PAYLOAD_MAX, BYTE>)));
}

void RobotLibraryCommandDataFB::UpdatePointer() {
    pPayload = adr(&Payload);
}

}  // namespace srci
