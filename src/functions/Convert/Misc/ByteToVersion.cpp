// SRCI Robot Library - C++ client: ByteToVersion (ST source: Functions/Convert/Misc/ByteToVersion.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/ByteToVersion.hpp"

namespace srci {

VersionStruct ByteToVersion(BYTE Value) {
    VersionStruct ByteToVersion = VersionStruct();
    BYTE _tmpByte = 0;
    // Minor version  • Features
    // • 0..31 minor versions
    ByteToVersion.MinorVersion = set_bit(ByteToVersion.MinorVersion, 0, bit(Value, 0));
    ByteToVersion.MinorVersion = set_bit(ByteToVersion.MinorVersion, 1, bit(Value, 1));
    ByteToVersion.MinorVersion = set_bit(ByteToVersion.MinorVersion, 2, bit(Value, 2));
    ByteToVersion.MinorVersion = set_bit(ByteToVersion.MinorVersion, 3, bit(Value, 3));
    ByteToVersion.MinorVersion = set_bit(ByteToVersion.MinorVersion, 4, bit(Value, 4));

    // Major version  • Breaking change
    // • 0..7 major versions
    ByteToVersion.MajorVersion = set_bit(ByteToVersion.MajorVersion, 0, bit(Value, 5));
    ByteToVersion.MajorVersion = set_bit(ByteToVersion.MajorVersion, 1, bit(Value, 6));
    ByteToVersion.MajorVersion = set_bit(ByteToVersion.MajorVersion, 2, bit(Value, 7));
    return ByteToVersion;
}

}  // namespace srci
