// SRCI Robot Library - C++ client: DwordToRaStatusWord (ST source: Functions/Convert/Misc/DwordToRaStatusWord.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/DwordToRaStatusWord.hpp"

namespace srci {

RaStatusWord DwordToRaStatusWord(DWORD Value) {
    RaStatusWord DwordToRaStatusWord = RaStatusWord();
    DwordToRaStatusWord.IsMoving = bit(Value, 0);
    DwordToRaStatusWord.PrimarySequencePaused = bit(Value, 1);
    DwordToRaStatusWord.InPrimaryPos = bit(Value, 2);
    DwordToRaStatusWord.SecondarySequenceActive = bit(Value, 3);
    DwordToRaStatusWord.IsBlending = bit(Value, 4);
    DwordToRaStatusWord.ErrorPending = bit(Value, 5);
    DwordToRaStatusWord.RestartInProgress = bit(Value, 6);
    DwordToRaStatusWord.Enabled = bit(Value, 7);
    DwordToRaStatusWord.RaSequenceState = set_bit(DwordToRaStatusWord.RaSequenceState, 0, bit(Value, 8));
    DwordToRaStatusWord.RaSequenceState = set_bit(DwordToRaStatusWord.RaSequenceState, 1, bit(Value, 9));
    DwordToRaStatusWord.OperationMode = set_bit(DwordToRaStatusWord.OperationMode, 0, bit(Value, 10));
    DwordToRaStatusWord.OperationMode = set_bit(DwordToRaStatusWord.OperationMode, 1, bit(Value, 11));
    DwordToRaStatusWord.OperationMode = set_bit(DwordToRaStatusWord.OperationMode, 2, bit(Value, 12));
    DwordToRaStatusWord.CollisionDetectedEnabled = false;  // not in the status word (table 5-105)
    DwordToRaStatusWord.CollisionDetected = bit(Value, 13);
    DwordToRaStatusWord.RestartRequested = bit(Value, 14);
    DwordToRaStatusWord.Accelerating = bit(Value, 15);
    DwordToRaStatusWord.Decelerating = bit(Value, 16);
    DwordToRaStatusWord.ConstantVelocity = bit(Value, 17);  // bit 18 reserved
    DwordToRaStatusWord.Bit19 = bit(Value, 19);
    DwordToRaStatusWord.Bit20 = bit(Value, 20);
    DwordToRaStatusWord.Bit21 = bit(Value, 21);
    DwordToRaStatusWord.Bit22 = bit(Value, 22);
    DwordToRaStatusWord.Bit23 = bit(Value, 23);
    DwordToRaStatusWord.Bit24 = bit(Value, 24);
    DwordToRaStatusWord.Bit25 = bit(Value, 25);
    DwordToRaStatusWord.Bit26 = bit(Value, 26);
    DwordToRaStatusWord.Bit27 = bit(Value, 27);
    DwordToRaStatusWord.Bit28 = bit(Value, 28);
    DwordToRaStatusWord.Bit29 = bit(Value, 29);
    DwordToRaStatusWord.Bit30 = bit(Value, 30);
    DwordToRaStatusWord.Bit31 = bit(Value, 31);
    return DwordToRaStatusWord;
}

}  // namespace srci
