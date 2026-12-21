// SRCI Robot Library - C++ client: PlcOptionalCyclicToUint (ST source: Functions/Convert/Misc/PlcOptionalCyclicToUint.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/PlcOptionalCyclicToUint.hpp"

namespace srci {

UINT PlcOptionalCyclicToUint(const AxesGroupParameterPlcOptionalCyclic& OptionalCyclic) {
    UINT PlcOptionalCyclicToUint = 0;
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 0, OptionalCyclic.UseCallSubprogram);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 1, OptionalCyclic.UseCartesianPosition);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 2, OptionalCyclic.UseJointPosition);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 3, OptionalCyclic.UseForce);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 4, OptionalCyclic.Bit04);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 5, OptionalCyclic.Bit05);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 6, OptionalCyclic.Bit06);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 7, OptionalCyclic.Bit07);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 8, OptionalCyclic.UseTwoSequences);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 9, OptionalCyclic.UseCartesianPositionExt);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 10, OptionalCyclic.UseJointPositionExt);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 11, OptionalCyclic.Bit11);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 12, OptionalCyclic.Bit12);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 13, OptionalCyclic.Bit13);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 14, OptionalCyclic.Bit14);
    PlcOptionalCyclicToUint = set_bit(PlcOptionalCyclicToUint, 15, OptionalCyclic.Bit15);
    return PlcOptionalCyclicToUint;
}

}  // namespace srci
