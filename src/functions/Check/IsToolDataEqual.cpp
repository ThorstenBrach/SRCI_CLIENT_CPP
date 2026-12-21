// SRCI Robot Library - C++ client: IsToolDataEqual (ST source: Functions/Check/IsToolDataEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Check/IsToolDataEqual.hpp"

namespace srci {

BOOL IsToolDataEqual(const ToolData& Data1, const ToolData& Data2, BOOL IgnoreTimestamp) {
    BOOL IsToolDataEqual = false;
    ToolData Data1_copy = Data1;
    ToolData Data2_copy = Data2;
    if (IgnoreTimestamp) {
        Data1_copy.Timestamp = Data2_copy.Timestamp;
    }

    IsToolDataEqual = SysDepMemCmp(adr(&Data1_copy), adr(&Data2_copy), UDINT(sizeof(ToolData))) == RobotLibraryConstants::OK;
    return IsToolDataEqual;
}

}  // namespace srci
