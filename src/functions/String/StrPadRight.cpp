// SRCI Robot Library - C++ client: StrPadRight (ST source: Functions/String/StrPadRight.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/String/StrPadRight.hpp"

namespace srci {

STRING<255> StrPadRight(const STRING<255>& Str, const STRING<255>& SubStr, INT Length) {
    STRING<255> StrPadRight = STRING<255>();
    STRING<255> Str_copy = Str;
    while (LEN(Str_copy) < Length) {
        Str_copy = CONCAT(Str_copy, SubStr);
    }

    StrPadRight = Str_copy;
    return StrPadRight;
}

}  // namespace srci
