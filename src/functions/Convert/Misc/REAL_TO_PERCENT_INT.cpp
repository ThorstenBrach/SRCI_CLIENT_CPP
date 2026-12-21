// SRCI Robot Library - C++ client: REAL_TO_PERCENT_INT (ST source: Functions/Convert/Misc/REAL_TO_PERCENT_INT.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/REAL_TO_PERCENT_INT.hpp"

namespace srci {

INT REAL_TO_PERCENT_INT(REAL Value, BOOL IsOptional) {
    INT REAL_TO_PERCENT_INT = 0;
    // every value < 0 = use the default (also for not optional parameters)
    if (Value < 0.0F) {
        REAL_TO_PERCENT_INT = convert<INT>(65535);
        return REAL_TO_PERCENT_INT;
    }

    REAL_TO_PERCENT_INT = convert<INT>(Value * RobotLibraryConstants::REAL_CONVERSION_FACTOR);
    return REAL_TO_PERCENT_INT;
}

}  // namespace srci
