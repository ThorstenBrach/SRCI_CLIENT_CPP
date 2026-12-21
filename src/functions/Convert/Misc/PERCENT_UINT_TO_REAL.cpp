// SRCI Robot Library - C++ client: PERCENT_UINT_TO_REAL (ST source: Functions/Convert/Misc/PERCENT_UINT_TO_REAL.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/PERCENT_UINT_TO_REAL.hpp"

namespace srci {

REAL PERCENT_UINT_TO_REAL(UINT Value, BOOL IsOptional) {
    REAL PERCENT_UINT_TO_REAL = 0.0F;
    // 16#FFFF_FFFF for not supported values
    // 16#0000_FFFF for not supported values
    if (((Value == 4294967295U) && IsOptional) || ((Value == 65535) && IsOptional)) {
        PERCENT_UINT_TO_REAL = -1.0F;
        return PERCENT_UINT_TO_REAL;
    }

    PERCENT_UINT_TO_REAL = convert<REAL>(Value) / RobotLibraryConstants::REAL_CONVERSION_FACTOR;
    return PERCENT_UINT_TO_REAL;
}

}  // namespace srci
