// SRCI Robot Library - C++ client: VersionToByte (ST source: Functions/Convert/Misc/VersionToByte.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/VersionToByte.hpp"

namespace srci {

BYTE VersionToByte(const VersionStruct& Value) {
    BYTE VersionToByte = 0;
    BYTE _tmpByte = 0;
    // Minor version  • Features
    // • 0..31 minor versions
    VersionToByte = set_bit(VersionToByte, 0, bit(Value.MinorVersion, 0));
    VersionToByte = set_bit(VersionToByte, 1, bit(Value.MinorVersion, 1));
    VersionToByte = set_bit(VersionToByte, 2, bit(Value.MinorVersion, 2));
    VersionToByte = set_bit(VersionToByte, 3, bit(Value.MinorVersion, 3));
    VersionToByte = set_bit(VersionToByte, 4, bit(Value.MinorVersion, 4));

    // Major version  • Breaking change
    // • 0..7 major versions
    VersionToByte = set_bit(VersionToByte, 5, bit(Value.MajorVersion, 0));
    VersionToByte = set_bit(VersionToByte, 6, bit(Value.MajorVersion, 1));
    VersionToByte = set_bit(VersionToByte, 7, bit(Value.MajorVersion, 2));
    return VersionToByte;
}

}  // namespace srci
