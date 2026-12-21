// SRCI Robot Library - C++ client: WordToArmConfigShoulder (ST source: Functions/Convert/Misc/WordToArmConfigShoulder.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/WordToArmConfigShoulder.hpp"
#include "srci/functions/Swap/SwapWord.hpp"

namespace srci {

ArmConfigShoulder WordToArmConfigShoulder(WORD Value) {
    ArmConfigShoulder WordToArmConfigShoulder = ArmConfigShoulder::USE_CONFIG;
    BYTE _tmpByte = 0;
    if (RobotLibraryParameter::SWAP_BYTE_ORDER) {
        Value = SwapWord(static_cast<UINT>(Value));
    }

    if (bit(Value, 0)) {
        WordToArmConfigShoulder = ArmConfigShoulder::BACK;
    } else {
        WordToArmConfigShoulder = ArmConfigShoulder::FRONT;
    }
    return WordToArmConfigShoulder;
}

}  // namespace srci
