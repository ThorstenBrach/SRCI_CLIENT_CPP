// SRCI Robot Library - C++ client: SwapBytes (ST source: Functions/Swap/SwapBytes.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Swap/SwapBytes.hpp"

namespace srci {

void SwapBytes(BYTE* pValue, UDINT Size) {
    // Pointer to low word low byte
    BYTE* _pLwLb = nullptr;
    // Pointer to low word high byte
    BYTE* _pLwHb = nullptr;
    // Pointer to high word low byte
    BYTE* _pHwLb = nullptr;
    // Pointer to high word high byte
    BYTE* _pHwHb = nullptr;
    // temporary bytes
    ARRAY<1, 4, BYTE> _tmpBytes = ARRAY<1, 4, BYTE>();
    if (RobotLibraryParameter::SWAP_BYTE_ORDER && (Size == 2U)) {
        _pLwLb = pValue + 0;
        _pLwHb = pValue + 1;

        // swap bytes
        _tmpBytes[1] = (*_pLwHb);
        _tmpBytes[2] = (*_pLwLb);

        // copy bytes to data type
        SysDepMemCpy(pValue, adr(&_tmpBytes), Size);
    }

    if (RobotLibraryParameter::SWAP_BYTE_ORDER && (Size == 4U)) {
        _pLwLb = pValue + 0;
        _pLwHb = pValue + 1;
        _pHwLb = pValue + 2;
        _pHwHb = pValue + 3;

        // swap bytes
        _tmpBytes[1] = (*_pHwHb);
        _tmpBytes[2] = (*_pHwLb);
        _tmpBytes[3] = (*_pLwHb);
        _tmpBytes[4] = (*_pLwLb);

        // copy bytes to data type
        SysDepMemCpy(pValue, adr(&_tmpBytes), Size);
    }
}

}  // namespace srci
