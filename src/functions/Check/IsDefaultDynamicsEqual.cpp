// SRCI Robot Library - C++ client: IsDefaultDynamicsEqual (ST source: Functions/Check/IsDefaultDynamicsEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Check/IsDefaultDynamicsEqual.hpp"

namespace srci {

BOOL IsDefaultDynamicsEqual(const DefaultDynamics& Data1, const DefaultDynamics& Data2, BOOL IgnoreTimestamp) {
    BOOL IsDefaultDynamicsEqual = false;
    DefaultDynamics Data1_copy = Data1;
    DefaultDynamics Data2_copy = Data2;
    if (IgnoreTimestamp) {
        Data1_copy.Timestamp = Data2_copy.Timestamp;
    }

    IsDefaultDynamicsEqual = SysDepMemCmp(adr(&Data1_copy), adr(&Data2_copy), UDINT(sizeof(DefaultDynamics))) == RobotLibraryConstants::OK;
    return IsDefaultDynamicsEqual;
}

}  // namespace srci
