// SRCI Robot Library - C++ client: IsLoadDataEqual (ST source: Functions/Check/IsLoadDataEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Check/IsLoadDataEqual.hpp"

namespace srci {

BOOL IsLoadDataEqual(const LoadData& Data1, const LoadData& Data2, BOOL IgnoreTimestamp) {
    BOOL IsLoadDataEqual = false;
    LoadData Data1_copy = Data1;
    LoadData Data2_copy = Data2;
    if (IgnoreTimestamp) {
        Data1_copy.Timestamp = Data2_copy.Timestamp;
    }

    IsLoadDataEqual = SysDepMemCmp(adr(&Data1_copy), adr(&Data2_copy), UDINT(sizeof(LoadData))) == RobotLibraryConstants::OK;
    return IsLoadDataEqual;
}

}  // namespace srci
