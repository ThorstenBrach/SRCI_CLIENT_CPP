// SRCI Robot Library - C++ client: SwapWord (ST source: Functions/Swap/SwapWord.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"
#include "srci/functions/Swap/SwapWord.hpp"

namespace srci {

WORD SwapWord(UINT Value) {
    WORD SwapWord = 0;
    SwapBytes(adr(&Value), 2);

    SwapWord = static_cast<WORD>(Value);
    return SwapWord;
}

}  // namespace srci
