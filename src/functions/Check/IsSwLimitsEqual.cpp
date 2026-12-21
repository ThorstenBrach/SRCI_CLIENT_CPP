// SRCI Robot Library - C++ client: IsSwLimitsEqual (ST source: Functions/Check/IsSwLimitsEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Check/IsSwLimitsEqual.hpp"

namespace srci {

BOOL IsSwLimitsEqual(const SWLimits& Data1, const SWLimits& Data2, BOOL IgnoreTimestamp) {
    BOOL IsSwLimitsEqual = false;
    SWLimits Data1_copy = Data1;
    SWLimits Data2_copy = Data2;
    if (IgnoreTimestamp) {
        Data1_copy.Timestamp = Data2_copy.Timestamp;
    }

    IsSwLimitsEqual = SysDepMemCmp(adr(&Data1_copy), adr(&Data2_copy), UDINT(sizeof(SWLimits))) == RobotLibraryConstants::OK;
    return IsSwLimitsEqual;
}

}  // namespace srci
