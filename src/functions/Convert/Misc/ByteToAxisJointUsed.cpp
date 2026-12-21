// SRCI Robot Library - C++ client: ByteToAxisJointUsed (ST source: Functions/Convert/Misc/ByteToAxisJointUsed.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisJointUsed.hpp"

namespace srci {

AxisJointUsed ByteToAxisJointUsed(BYTE AxisJointUsed) {
    ::srci::AxisJointUsed ByteToAxisJointUsed = ::srci::AxisJointUsed();
    ByteToAxisJointUsed.J1 = bit(AxisJointUsed, 1);
    ByteToAxisJointUsed.J2 = bit(AxisJointUsed, 2);
    ByteToAxisJointUsed.J3 = bit(AxisJointUsed, 3);
    ByteToAxisJointUsed.J4 = bit(AxisJointUsed, 4);
    ByteToAxisJointUsed.J5 = bit(AxisJointUsed, 5);
    ByteToAxisJointUsed.J6 = bit(AxisJointUsed, 6);
    return ByteToAxisJointUsed;
}

}  // namespace srci
