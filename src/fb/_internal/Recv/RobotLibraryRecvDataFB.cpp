// SRCI Robot Library - C++ client: RobotLibraryRecvDataFB (ST source: POUs/_internal/Recv/RobotLibraryRecvDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryRecvDataFB.hpp"
#include "srci/functions/Swap/GetHalfeByteHi.hpp"

namespace srci {

void RobotLibraryRecvDataFB::operator()() {
}

BYTE RobotLibraryRecvDataFB::GetLifeSignFooter() {
    BYTE GetLifeSignFooter = 0;
    // temporary
    BYTE* pLifeSign = nullptr;
    pLifeSign = (Payload + PayLoadSize) - 1;

    GetLifeSignFooter = GetHalfeByteHi((*pLifeSign));
    return GetLifeSignFooter;
}

void RobotLibraryRecvDataFB::UpdatePointer() {
    pPayload = Payload;
    _payloadSize = PayLoadSize;
}

}  // namespace srci
