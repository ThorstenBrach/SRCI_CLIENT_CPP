// SRCI Robot Library - C++ client: SYSTEMTIME_TO_IEC_TIMESTAMP (ST source: Functions/Convert/DT/SYSTEMTIME_TO_IEC_TIMESTAMP.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/DT/DATE_TO_IEC_DATE.hpp"
#include "srci/functions/Convert/DT/SYSTEMTIME_TO_IEC_TIMESTAMP.hpp"
#include "srci/functions/Convert/DT/TIME_TO_IEC_TIME.hpp"

namespace srci {

IEC_TIMESTAMP SYSTEMTIME_TO_IEC_TIMESTAMP(const SystemTime& SystemTime) {
    IEC_TIMESTAMP SYSTEMTIME_TO_IEC_TIMESTAMP = IEC_TIMESTAMP();
    SYSTEMTIME_TO_IEC_TIMESTAMP.IEC_DATE = DATE_TO_IEC_DATE(SystemTime.SystemDate);
    SYSTEMTIME_TO_IEC_TIMESTAMP.IEC_TIME = TIME_TO_IEC_TIME(SystemTime.SystemTime_);
    return SYSTEMTIME_TO_IEC_TIMESTAMP;
}

}  // namespace srci
