// SRCI Robot Library - C++ client: StrReplace (ST source: Functions/String/StrReplace.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<255> StrReplace(const STRING<255>& Str, const STRING<255>& SubStr1, const STRING<255>& SubStr2) {
    STRING<255> StrReplace = STRING<255>();
    STRING<255> Str_copy = Str;
    while (FIND(Str_copy, SubStr1) > 0) {
        Str_copy = REPLACE(Str_copy, SubStr2, LEN(SubStr1), FIND(Str_copy, SubStr1));
    }

    StrReplace = Str_copy;
    return StrReplace;
}

}  // namespace srci
