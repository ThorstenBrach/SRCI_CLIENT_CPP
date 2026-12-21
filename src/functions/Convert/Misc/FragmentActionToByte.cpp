// SRCI Robot Library - C++ client: FragmentActionToByte (ST source: Functions/Convert/Misc/FragmentActionToByte.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/FragmentActionToByte.hpp"

namespace srci {

BYTE FragmentActionToByte(const FragmentAction& FragmentAction) {
    BYTE FragmentActionToByte = 0;
    FragmentActionToByte = set_bit(FragmentActionToByte, 0, FragmentAction.Complete);
    FragmentActionToByte = set_bit(FragmentActionToByte, 1, FragmentAction.Reset);
    FragmentActionToByte = set_bit(FragmentActionToByte, 2, FragmentAction.Clear);
    FragmentActionToByte = set_bit(FragmentActionToByte, 3, FragmentAction.BIT03);
    FragmentActionToByte = set_bit(FragmentActionToByte, 4, FragmentAction.BIT04);
    FragmentActionToByte = set_bit(FragmentActionToByte, 5, FragmentAction.BIT05);
    FragmentActionToByte = set_bit(FragmentActionToByte, 6, FragmentAction.BIT06);
    FragmentActionToByte = set_bit(FragmentActionToByte, 7, FragmentAction.BIT07);
    return FragmentActionToByte;
}

}  // namespace srci
