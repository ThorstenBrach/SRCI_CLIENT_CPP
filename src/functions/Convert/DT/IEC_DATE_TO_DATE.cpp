// SRCI Robot Library - C++ client: IEC_DATE_TO_DATE (ST source: Functions/Convert/DT/IEC_DATE_TO_DATE.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/DT/IEC_DATE_TO_DATE.hpp"

namespace srci {

DATE IEC_DATE_TO_DATE(UINT Value) {
    DATE IEC_DATE_TO_DATE = 0;
    DWORD _tmpDate1 = 0;
    DATE _initDate = 631152000;
    // IEC date format is Day since 01.01.1990
    // TwinCat Dateformat is seconds sinde 01.01.1970
    // Calculation :
    // ( [ TwinCat 01.01.1990] + [IEC Date]) * [Seconds a Day] = (TwinCat Format)
    // copy date to dword
    SysDepMemCpy(adr(&_tmpDate1), adr(&_initDate), 4);

    // calculate IEC Date :
    IEC_DATE_TO_DATE = convert<DATE>(LINT(_tmpDate1) + (Value * 86400));  // 86400 Seconds = 1 day
    return IEC_DATE_TO_DATE;
}

}  // namespace srci
