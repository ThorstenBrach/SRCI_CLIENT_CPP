// SRCI Robot Library - C++ client: IsFrameDataEqual (ST source: Functions/Check/IsFrameDataEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Check/IsFrameDataEqual.hpp"

namespace srci {

BOOL IsFrameDataEqual(const FrameData& Data1, const FrameData& Data2, BOOL IgnoreTimestamp) {
    BOOL IsFrameDataEqual = false;
    FrameData Data1_copy = Data1;
    FrameData Data2_copy = Data2;
    if (IgnoreTimestamp) {
        Data1_copy.Timestamp = Data2_copy.Timestamp;
    }

    IsFrameDataEqual = SysDepMemCmp(adr(&Data1_copy), adr(&Data2_copy), UDINT(sizeof(FrameData))) == RobotLibraryConstants::OK;
    return IsFrameDataEqual;
}

}  // namespace srci
