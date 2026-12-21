// SRCI Robot Library - C++ client: StrReplace (ST source: Functions/String/StrReplace.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

// Returns a given string where a given substing is replaced by another substring
STRING<255> StrReplace(const STRING<255>& Str, const STRING<255>& SubStr1, const STRING<255>& SubStr2);

}  // namespace srci
