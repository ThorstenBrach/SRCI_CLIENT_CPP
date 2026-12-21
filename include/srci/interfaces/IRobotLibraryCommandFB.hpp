// SRCI Robot Library - C++ client: IRobotLibraryCommandFB (ST source: Interfaces/IRobotLibraryCommandFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

class IRobotLibraryCommandFB {
public:
    virtual ~IRobotLibraryCommandFB() = default;
    virtual DINT CallBack(const AxesGroupAcyclicAcrEntryRspBuffer& RspData) = 0;
    virtual RobotLibrarySendDataFB CommandData() = 0;
};

}  // namespace srci
