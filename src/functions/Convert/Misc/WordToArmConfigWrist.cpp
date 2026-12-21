// SRCI Robot Library - C++ client: WordToArmConfigWrist (ST source: Functions/Convert/Misc/WordToArmConfigWrist.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/WordToArmConfigWrist.hpp"
#include "srci/functions/Swap/SwapWord.hpp"

namespace srci {

ArmConfigWrist WordToArmConfigWrist(WORD Value) {
    ArmConfigWrist WordToArmConfigWrist = ArmConfigWrist::USE_CONFIG;
    BYTE _tmpByte = 0;
    if (RobotLibraryParameter::SWAP_BYTE_ORDER) {
        Value = SwapWord(static_cast<UINT>(Value));
    }

    if (bit(Value, 2)) {
        WordToArmConfigWrist = ArmConfigWrist::FLIP;
    } else {
        WordToArmConfigWrist = ArmConfigWrist::NON_FLIP;
    }
    return WordToArmConfigWrist;
}

}  // namespace srci
