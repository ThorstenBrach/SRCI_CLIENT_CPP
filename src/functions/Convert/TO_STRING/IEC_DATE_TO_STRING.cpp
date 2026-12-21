// SRCI Robot Library - C++ client: IEC_DATE_TO_STRING (ST source: Functions/Convert/TO_STRING/IEC_DATE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/DT/IEC_DATE_TO_DATE.hpp"
#include "srci/functions/Convert/TO_STRING/IEC_DATE_TO_STRING.hpp"

namespace srci {

STRING<80> IEC_DATE_TO_STRING(UINT Value) {
    STRING<80> IEC_DATE_TO_STRING = STRING<80>();
    // temporary date
    DATE _tmpData = 0;
    IEC_DATE_TO_STRING = DATE_TO_STRING(IEC_DATE_TO_DATE(Value));
    return IEC_DATE_TO_STRING;
}

}  // namespace srci
