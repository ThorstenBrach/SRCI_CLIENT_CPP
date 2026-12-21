// SRCI Robot Library - C++ client: RobotLibrarySendDataFB (ST source: POUs/_internal/Send/RobotLibrarySendDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataBaseFB.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataFB.hpp"

namespace srci {

void RobotLibrarySendDataFB::operator()() {
}

void RobotLibrarySendDataFB::Reset() {
    RobotLibrarySendDataBaseFB::Reset();

    // Reset payload buffer
    SysDepMemSet(Payload, 0, PayLoadSize);
}

void RobotLibrarySendDataFB::SetLifeSignFooter(BYTE LifeSign) {
    // temporary
    BYTE* pLifeSign = nullptr;
    pLifeSign = (Payload + PayLoadSize) - 1;

    (*pLifeSign) = LifeSign;
}

void RobotLibrarySendDataFB::UpdatePointer() {
    pPayload = Payload;
}

}  // namespace srci
