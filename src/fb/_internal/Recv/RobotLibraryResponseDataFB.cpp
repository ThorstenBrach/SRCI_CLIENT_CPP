// SRCI Robot Library - C++ client: RobotLibraryResponseDataFB (ST source: POUs/_internal/Recv/RobotLibraryResponseDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryRecvDataBaseFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryResponseDataFB.hpp"

namespace srci {

void RobotLibraryResponseDataFB::operator()() {
}

void RobotLibraryResponseDataFB::Reset() {
    RobotLibraryRecvDataBaseFB::Reset();

    // Reset payload buffer
    SysDepMemSet(adr(&Payload), 0, UDINT(sizeof(ARRAY<0, RobotLibraryParameter::RESPONSE_PAYLOAD_MAX, BYTE>)));
}

void RobotLibraryResponseDataFB::UpdatePointer() {
    pPayload = adr(&Payload);
    _payloadSize = UDINT(sizeof(ARRAY<0, RobotLibraryParameter::RESPONSE_PAYLOAD_MAX, BYTE>));
}

BOOL RobotLibraryResponseDataFB::IsPayloadRemaining() {
    BOOL IsPayloadRemaining = false;
    IsPayloadRemaining = PayloadPtr < convert<DINT>(PayloadLen);
    return IsPayloadRemaining;
}

}  // namespace srci
