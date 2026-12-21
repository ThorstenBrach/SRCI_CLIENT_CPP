// SRCI Robot Library - C++ client: ByteToAxisJointUnit (ST source: Functions/Convert/Misc/ByteToAxisJointUnit.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisJointUnit.hpp"

namespace srci {

AxisJointUnit ByteToAxisJointUnit(BYTE AxisJointUnit) {
    ::srci::AxisJointUnit ByteToAxisJointUnit = ::srci::AxisJointUnit();
    ByteToAxisJointUnit.J1 = set_bit(ByteToAxisJointUnit.J1, 0, bit(AxisJointUnit, 1));  // bit 1 is J1
    ByteToAxisJointUnit.J2 = set_bit(ByteToAxisJointUnit.J2, 0, bit(AxisJointUnit, 2));
    ByteToAxisJointUnit.J3 = set_bit(ByteToAxisJointUnit.J3, 0, bit(AxisJointUnit, 3));
    ByteToAxisJointUnit.J4 = set_bit(ByteToAxisJointUnit.J4, 0, bit(AxisJointUnit, 4));
    ByteToAxisJointUnit.J5 = set_bit(ByteToAxisJointUnit.J5, 0, bit(AxisJointUnit, 5));
    ByteToAxisJointUnit.J6 = set_bit(ByteToAxisJointUnit.J6, 0, bit(AxisJointUnit, 6));
    return ByteToAxisJointUnit;
}

}  // namespace srci
