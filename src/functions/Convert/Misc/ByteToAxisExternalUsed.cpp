// SRCI Robot Library - C++ client: ByteToAxisExternalUsed (ST source: Functions/Convert/Misc/ByteToAxisExternalUsed.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/ByteToAxisExternalUsed.hpp"

namespace srci {

AxisExternalUsed ByteToAxisExternalUsed(BYTE AxisExternalUsed) {
    ::srci::AxisExternalUsed ByteToAxisExternalUsed = ::srci::AxisExternalUsed();
    ByteToAxisExternalUsed.E1 = bit(AxisExternalUsed, 1);
    ByteToAxisExternalUsed.E2 = bit(AxisExternalUsed, 2);
    ByteToAxisExternalUsed.E3 = bit(AxisExternalUsed, 3);
    ByteToAxisExternalUsed.E4 = bit(AxisExternalUsed, 4);
    ByteToAxisExternalUsed.E5 = bit(AxisExternalUsed, 5);
    ByteToAxisExternalUsed.E6 = bit(AxisExternalUsed, 6);
    return ByteToAxisExternalUsed;
}

}  // namespace srci
