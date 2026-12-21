// SRCI Robot Library - C++ client: IEC_TIMESTAMP_TO_SYSTEMTIME (ST source: Functions/Convert/DT/IEC_TIMESTAMP_TO_SYSTEMTIME.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/DT/IEC_DATE_TO_DATE.hpp"
#include "srci/functions/Convert/DT/IEC_TIMESTAMP_TO_SYSTEMTIME.hpp"
#include "srci/functions/Convert/DT/IEC_TIME_TO_TIME.hpp"

namespace srci {

SystemTime IEC_TIMESTAMP_TO_SYSTEMTIME(const IEC_TIMESTAMP& Value) {
    SystemTime IEC_TIMESTAMP_TO_SYSTEMTIME = SystemTime();
    // internal date
    DATE _date = 0;
    // internal date as string
    STRING<80> _dateStr = STRING<80>();
    // internal time
    TOD _time = 0;
    // internal time as string
    STRING<80> _timeStr = STRING<80>();
    IEC_TIMESTAMP_TO_SYSTEMTIME.SystemDate = IEC_DATE_TO_DATE(Value.IEC_DATE);
    IEC_TIMESTAMP_TO_SYSTEMTIME.SystemTime_ = IEC_TIME_TO_TIME(Value.IEC_TIME);
    return IEC_TIMESTAMP_TO_SYSTEMTIME;
}

}  // namespace srci
