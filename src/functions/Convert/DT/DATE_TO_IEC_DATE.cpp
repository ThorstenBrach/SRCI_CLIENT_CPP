// SRCI Robot Library - C++ client: DATE_TO_IEC_DATE (ST source: Functions/Convert/DT/DATE_TO_IEC_DATE.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/DT/DATE_TO_IEC_DATE.hpp"

namespace srci {

UINT DATE_TO_IEC_DATE(DATE Value) {
    UINT DATE_TO_IEC_DATE = 0;
    DWORD _tmpDate1 = 0;
    DWORD _tmpDate2 = 0;
    DATE _initDate = 631152000;
    // IEC date format is Day since 01.01.1990
    // TwinCat Dateformat is seconds sinde 01.01.1970
    // Calculation :
    // ( [TwinCat current date] - [ TwinCat 01.01.1970] ) / [Seconds a Day] = Days sinde 01.01.1990 (IEC format)
    // copy date to dword
    SysDepMemCpy(adr(&_tmpDate1), adr(&Value), 4);
    // copy date to dword
    SysDepMemCpy(adr(&_tmpDate2), adr(&_initDate), 4);

    // calculate IEC Date :
    DATE_TO_IEC_DATE = convert<UINT>(idiv(LINT(_tmpDate1) - LINT(_tmpDate2), 86400));  // 86400 Seconds = 1 day
    return DATE_TO_IEC_DATE;
}

}  // namespace srci
