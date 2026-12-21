// SRCI Robot Library - C++ client: IEC_TIME_TO_STRING (ST source: Functions/Convert/TO_STRING/IEC_TIME_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/DT/IEC_TIME_TO_TIME.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_TIME_TO_STRING.hpp"

namespace srci {

STRING<80> IEC_TIME_TO_STRING(TOD Value) {
    STRING<80> IEC_TIME_TO_STRING = STRING<80>();
    // temporary date
    DATE _tmpData = 0;
    IEC_TIME_TO_STRING = TOD_TO_STRING(IEC_TIME_TO_TIME(Value));
    return IEC_TIME_TO_STRING;
}

}  // namespace srci
