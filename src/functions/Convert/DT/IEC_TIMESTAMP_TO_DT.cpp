// SRCI Robot Library - C++ client: IEC_TIMESTAMP_TO_DT (ST source: Functions/Convert/DT/IEC_TIMESTAMP_TO_DT.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/DT/IEC_DATE_TO_DATE.hpp"
#include "srci/functions/Convert/DT/IEC_TIMESTAMP_TO_DT.hpp"
#include "srci/functions/Convert/DT/IEC_TIME_TO_TIME.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

DT IEC_TIMESTAMP_TO_DT(const IEC_TIMESTAMP& Value) {
    DT IEC_TIMESTAMP_TO_DT = 0;
    // internal date
    DATE _date = 0;
    // internal date as string
    STRING<80> _dateStr = STRING<80>();
    // internal time
    TOD _time = 0;
    // internal time as string
    STRING<80> _timeStr = STRING<80>();
    _date = IEC_DATE_TO_DATE(Value.IEC_DATE);
    _time = IEC_TIME_TO_TIME(Value.IEC_TIME);

    // Example : DATE#2025-1-5
    _dateStr = DATE_TO_STRING(_date);
    // Example : DT#2025-1-5
    _dateStr = StrReplace(_dateStr, "D#", "DT#");

    // Example : TOD#15:18:4.567
    _timeStr = TOD_TO_STRING(_time);
    // Example : -15:18:4.567
    _timeStr = StrReplace(_timeStr, "TOD#", "-");

    // Example : DT#2025-1-5-15:18:4.567
    IEC_TIMESTAMP_TO_DT = string_to<DT>(CONCAT(_dateStr, _timeStr));
    return IEC_TIMESTAMP_TO_DT;
}

}  // namespace srci
