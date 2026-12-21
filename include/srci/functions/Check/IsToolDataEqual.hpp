// SRCI Robot Library - C++ client: IsToolDataEqual (ST source: Functions/Check/IsToolDataEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

BOOL IsToolDataEqual(const ToolData& Data1, const ToolData& Data2, BOOL IgnoreTimestamp);

}  // namespace srci
