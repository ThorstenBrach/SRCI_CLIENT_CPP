// SRCI Robot Library - C++ client: PERCENT_INT_TO_REAL (ST source: Functions/Convert/Misc/PERCENT_INT_TO_REAL.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/PERCENT_INT_TO_REAL.hpp"

namespace srci {

REAL PERCENT_INT_TO_REAL(INT Value, BOOL IsOptional) {
    REAL PERCENT_INT_TO_REAL = 0.0F;
    // 16#FFFF for not supported values
    if ((convert<WORD>(Value) == 65535) && IsOptional) {
        PERCENT_INT_TO_REAL = -1.0F;
    } else {
        PERCENT_INT_TO_REAL = convert<REAL>(Value) / RobotLibraryConstants::REAL_CONVERSION_FACTOR;
    }
    return PERCENT_INT_TO_REAL;
}

}  // namespace srci
