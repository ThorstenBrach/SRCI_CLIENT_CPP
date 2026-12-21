// SRCI Robot Library - C++ client: IsWorkAreaEqual (ST source: Functions/Check/IsWorkAreaEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Check/IsWorkAreaEqual.hpp"

namespace srci {

BOOL IsWorkAreaEqual(const RobotWorkAreaData& Data1, const RobotWorkAreaData& Data2, BOOL IgnoreTimestamp) {
    BOOL IsWorkAreaEqual = false;
    RobotWorkAreaData Data1_copy = Data1;
    RobotWorkAreaData Data2_copy = Data2;
    if (IgnoreTimestamp) {
        Data1_copy.Timestamp = Data2_copy.Timestamp;
    }

    IsWorkAreaEqual = SysDepMemCmp(adr(&Data1_copy), adr(&Data2_copy), UDINT(sizeof(RobotWorkAreaData))) == RobotLibraryConstants::OK;
    return IsWorkAreaEqual;
}

}  // namespace srci
