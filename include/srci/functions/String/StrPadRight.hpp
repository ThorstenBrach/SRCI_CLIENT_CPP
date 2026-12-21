// SRCI Robot Library - C++ client: StrPadRight (ST source: Functions/String/StrPadRight.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

// Returns the given string, filled up on the right side to the given total length with the given substring
STRING<255> StrPadRight(const STRING<255>& Str, const STRING<255>& SubStr, INT Length);

}  // namespace srci
