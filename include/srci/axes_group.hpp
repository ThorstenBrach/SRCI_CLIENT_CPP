// SRCI Robot Library - C++ client: AxesGroup and the structures with function blocks
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/structs.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/LogFBs/AxesGroupMessageLogFB.hpp"
#include "srci/fb/_internal/SystemData/AxesGroupSystemDataFB.hpp"

namespace srci {

/// AxesGroupAcyclic
struct AxesGroupAcyclic {
    /// Active command register
    ::srci::ActiveCommandRegisterFB ActiveCommandRegister;
};

/// AxesGroup
struct AxesGroup {
    /// Parameter
    ::srci::AxesGroupParameter Parameter;
    /// RI state information (see chapter 5.5.3)
    ::srci::AxesGroupState State;
    /// RC, RA, RI, and CMD warnings and errors (see chapter 5.5.11)
    ::srci::AxesGroupMessageLogFB MessageLog;
    /// Cyclic data exchanged between server and client (see chapter 5.6.6.5)
    ::srci::AxesGroupCyclic Cyclic;
    /// Optional cyclic data exchanged between server and client (see chapter 5.6.6.2)
    ::srci::AxesGroupCyclicOptionalData CyclicOptional;
    /// Execution order list and ACR entries (see chapter 5.6.4.2)
    ::srci::AxesGroupAcyclic Acyclic;
    /// System data like ToolData, FrameData, LoadData etc.
    ::srci::AxesGroupSystemDataFB SystemData;
};

}  // namespace srci
