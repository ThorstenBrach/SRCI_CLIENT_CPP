// SRCI Robot Library - C++ client: WordToArmConfigElbow (ST source: Functions/Convert/Misc/WordToArmConfigElbow.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/WordToArmConfigElbow.hpp"
#include "srci/functions/Swap/SwapWord.hpp"

namespace srci {

ArmConfigElbow WordToArmConfigElbow(WORD Value) {
    ArmConfigElbow WordToArmConfigElbow = ArmConfigElbow::USE_CONFIG;
    BYTE _tmpByte = 0;
    if (RobotLibraryParameter::SWAP_BYTE_ORDER) {
        Value = SwapWord(static_cast<UINT>(Value));
    }

    if (bit(Value, 1)) {
        WordToArmConfigElbow = ArmConfigElbow::DOWN;
    } else {
        WordToArmConfigElbow = ArmConfigElbow::UP;
    }
    return WordToArmConfigElbow;
}

}  // namespace srci
