// SRCI Robot Library - C++ client: RobOptionalCyclicToUint (ST source: Functions/Convert/Misc/RobOptionalCyclicToUint.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/RobOptionalCyclicToUint.hpp"

namespace srci {

UINT RobOptionalCyclicToUint(const AxesGroupParameterRobOptionalCyclic& OptionalCyclic) {
    UINT RobOptionalCyclicToUint = 0;
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 0, OptionalCyclic.UseCallSubprogram);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 1, OptionalCyclic.UseCartesianPosition);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 2, OptionalCyclic.UseJointPosition);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 3, OptionalCyclic.UseForce);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 4, OptionalCyclic.UseCurrent);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 5, OptionalCyclic.Bit05);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 6, OptionalCyclic.Bit06);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 7, OptionalCyclic.Bit07);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 8, OptionalCyclic.UseTwoSequences);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 9, OptionalCyclic.UseCartesianPositionExt);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 10, OptionalCyclic.UseJointPositionExt);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 11, OptionalCyclic.UseForceExt);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 12, OptionalCyclic.UseCurrentExt);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 13, OptionalCyclic.Bit13);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 14, OptionalCyclic.Bit14);
    RobOptionalCyclicToUint = set_bit(RobOptionalCyclicToUint, 15, OptionalCyclic.Bit15);
    return RobOptionalCyclicToUint;
}

}  // namespace srci
