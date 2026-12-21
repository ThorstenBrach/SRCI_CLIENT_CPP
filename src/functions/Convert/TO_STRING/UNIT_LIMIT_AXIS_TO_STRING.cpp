// SRCI Robot Library - C++ client: UNIT_LIMIT_AXIS_TO_STRING (ST source: Functions/Convert/TO_STRING/UNIT_LIMIT_AXIS_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/UNIT_LIMIT_AXIS_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> UNIT_LIMIT_AXIS_TO_STRING(UnitLimitAxis Value) {
    STRING<80> UNIT_LIMIT_AXIS_TO_STRING = STRING<80>();
    switch (Value) {
        case UnitLimitAxis::PERCENTAGE: {
            UNIT_LIMIT_AXIS_TO_STRING = StrReplace("PERCENTAGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case UnitLimitAxis::NEWTONMETER: {
            UNIT_LIMIT_AXIS_TO_STRING = StrReplace("NEWTONMETER ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case UnitLimitAxis::MILLIAMPERE: {
            UNIT_LIMIT_AXIS_TO_STRING = StrReplace("MILLIAMPERE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            UNIT_LIMIT_AXIS_TO_STRING = CONCAT("UNIT_LIMIT_AXIS_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return UNIT_LIMIT_AXIS_TO_STRING;
}

}  // namespace srci
