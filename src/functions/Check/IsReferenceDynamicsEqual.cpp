// SRCI Robot Library - C++ client: IsReferenceDynamicsEqual (ST source: Functions/Check/IsReferenceDynamicsEqual.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Check/IsReferenceDynamicsEqual.hpp"

namespace srci {

BOOL IsReferenceDynamicsEqual(const ReferenceDynamics& Data1, const ReferenceDynamics& Data2, BOOL IgnoreTimestamp) {
    BOOL IsReferenceDynamicsEqual = false;
    ReferenceDynamics Data1_copy = Data1;
    ReferenceDynamics Data2_copy = Data2;
    if (IgnoreTimestamp) {
        Data1_copy.Timestamp = Data2_copy.Timestamp;
    }

    IsReferenceDynamicsEqual = SysDepMemCmp(adr(&Data1_copy), adr(&Data2_copy), UDINT(sizeof(ReferenceDynamics))) == RobotLibraryConstants::OK;
    return IsReferenceDynamicsEqual;
}

}  // namespace srci
