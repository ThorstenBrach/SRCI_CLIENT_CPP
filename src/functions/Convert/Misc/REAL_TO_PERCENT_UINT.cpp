// SRCI Robot Library - C++ client: REAL_TO_PERCENT_UINT (ST source: Functions/Convert/Misc/REAL_TO_PERCENT_UINT.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_UINT.hpp"

namespace srci {

UINT REAL_TO_PERCENT_UINT(REAL Value, BOOL IsOptional) {
    UINT REAL_TO_PERCENT_UINT = 0;
    // every value < 0 = use the default (also for not optional parameters)
    if (Value < 0.0F) {
        REAL_TO_PERCENT_UINT = 65535;
        return REAL_TO_PERCENT_UINT;
    }

    REAL_TO_PERCENT_UINT = convert<UINT>(Value * RobotLibraryConstants::REAL_CONVERSION_FACTOR);
    return REAL_TO_PERCENT_UINT;
}

}  // namespace srci
