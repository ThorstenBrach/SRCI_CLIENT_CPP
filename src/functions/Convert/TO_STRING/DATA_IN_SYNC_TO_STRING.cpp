// SRCI Robot Library - C++ client: DATA_IN_SYNC_TO_STRING (ST source: Functions/Convert/TO_STRING/DATA_IN_SYNC_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/DATA_IN_SYNC_TO_STRING.hpp"

namespace srci {

STRING<80> DATA_IN_SYNC_TO_STRING(const DataInSync& Value) {
    STRING<80> DATA_IN_SYNC_TO_STRING = STRING<80>();
    // temporary byte
    BYTE _tmpByte = 0;
    _tmpByte = set_bit(_tmpByte, 0, Value.ToolsInSync);
    _tmpByte = set_bit(_tmpByte, 1, Value.FramesInSync);
    _tmpByte = set_bit(_tmpByte, 2, Value.LoadsInSync);
    _tmpByte = set_bit(_tmpByte, 3, Value.WorkAreasInSync);
    _tmpByte = set_bit(_tmpByte, 4, Value.SoftwareLimitsInSync);
    _tmpByte = set_bit(_tmpByte, 5, Value.DefaultDynamicsInSync);
    _tmpByte = set_bit(_tmpByte, 6, Value.ReferenceDynamicsInSync);
    _tmpByte = set_bit(_tmpByte, 7, false);

    DATA_IN_SYNC_TO_STRING = BYTE_TO_STRING_BIN(_tmpByte);
    return DATA_IN_SYNC_TO_STRING;
}

}  // namespace srci
