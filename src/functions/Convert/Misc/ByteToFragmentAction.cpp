// SRCI Robot Library - C++ client: ByteToFragmentAction (ST source: Functions/Convert/Misc/ByteToFragmentAction.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/ByteToFragmentAction.hpp"

namespace srci {

FragmentAction ByteToFragmentAction(BYTE FragmentAction) {
    ::srci::FragmentAction ByteToFragmentAction = ::srci::FragmentAction();
    ByteToFragmentAction.Complete = bit(FragmentAction, 0);
    ByteToFragmentAction.Reset = bit(FragmentAction, 1);
    ByteToFragmentAction.Clear = bit(FragmentAction, 2);
    ByteToFragmentAction.BIT03 = bit(FragmentAction, 3);
    ByteToFragmentAction.BIT04 = bit(FragmentAction, 4);
    ByteToFragmentAction.BIT05 = bit(FragmentAction, 5);
    ByteToFragmentAction.BIT06 = bit(FragmentAction, 6);
    ByteToFragmentAction.BIT07 = bit(FragmentAction, 7);
    return ByteToFragmentAction;
}

}  // namespace srci
