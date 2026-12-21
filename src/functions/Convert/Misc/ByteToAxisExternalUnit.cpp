// SRCI Robot Library - C++ client: ByteToAxisExternalUnit (ST source: Functions/Convert/Misc/ByteToAxisExternalUnit.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisExternalUnit.hpp"

namespace srci {

AxisExternalUnit ByteToAxisExternalUnit(BYTE AxisExternalUnit) {
    ::srci::AxisExternalUnit ByteToAxisExternalUnit = ::srci::AxisExternalUnit();
    ByteToAxisExternalUnit.E1 = set_bit(ByteToAxisExternalUnit.E1, 0, bit(AxisExternalUnit, 1));
    ByteToAxisExternalUnit.E2 = set_bit(ByteToAxisExternalUnit.E2, 0, bit(AxisExternalUnit, 2));
    ByteToAxisExternalUnit.E3 = set_bit(ByteToAxisExternalUnit.E3, 0, bit(AxisExternalUnit, 3));
    ByteToAxisExternalUnit.E4 = set_bit(ByteToAxisExternalUnit.E4, 0, bit(AxisExternalUnit, 4));
    ByteToAxisExternalUnit.E5 = set_bit(ByteToAxisExternalUnit.E5, 0, bit(AxisExternalUnit, 5));
    ByteToAxisExternalUnit.E6 = set_bit(ByteToAxisExternalUnit.E6, 0, bit(AxisExternalUnit, 6));
    return ByteToAxisExternalUnit;
}

}  // namespace srci
