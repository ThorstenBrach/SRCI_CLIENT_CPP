// SRCI Robot Library - C++ client: IsReferenceDynamicsEqual (ST source: Functions/Check/IsReferenceDynamicsEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

BOOL IsReferenceDynamicsEqual(const ReferenceDynamics& Data1, const ReferenceDynamics& Data2, BOOL IgnoreTimestamp);

}  // namespace srci
