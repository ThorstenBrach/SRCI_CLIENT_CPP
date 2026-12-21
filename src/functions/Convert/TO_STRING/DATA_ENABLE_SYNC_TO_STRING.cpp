// SRCI Robot Library - C++ client: DATA_ENABLE_SYNC_TO_STRING (ST source: Functions/Convert/TO_STRING/DATA_ENABLE_SYNC_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/BYTE_TO_STRING_BIN.hpp"
#include "srci/functions/Convert/TO_STRING/DATA_ENABLE_SYNC_TO_STRING.hpp"

namespace srci {

STRING<80> DATA_ENABLE_SYNC_TO_STRING(const DataEnableSync& Value) {
    STRING<80> DATA_ENABLE_SYNC_TO_STRING = STRING<80>();
    // temporary byte
    BYTE _tmpByte = 0;
    _tmpByte = set_bit(_tmpByte, 0, Value.EnableSyncTool);
    _tmpByte = set_bit(_tmpByte, 1, Value.EnableSyncFrame);
    _tmpByte = set_bit(_tmpByte, 2, Value.EnableSyncLoad);
    _tmpByte = set_bit(_tmpByte, 3, Value.EnableSyncWorkArea);
    _tmpByte = set_bit(_tmpByte, 4, Value.EnableSyncSWLimits);
    _tmpByte = set_bit(_tmpByte, 5, Value.EnableSyncDefaultDynamics);
    _tmpByte = set_bit(_tmpByte, 6, Value.EnableSyncReferenceDynamics);

    DATA_ENABLE_SYNC_TO_STRING = BYTE_TO_STRING_BIN(_tmpByte);
    return DATA_ENABLE_SYNC_TO_STRING;
}

}  // namespace srci
