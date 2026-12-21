// SRCI Robot Library - C++ client: TRAJECTORY_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/TRAJECTORY_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TRAJECTORY_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TRAJECTORY_MODE_TO_STRING(TrajectoryMode Value) {
    STRING<80> TRAJECTORY_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case TrajectoryMode::INVALID: {
            TRAJECTORY_MODE_TO_STRING = StrReplace("INVALID ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TrajectoryMode::LINEAR_MOVEMENT: {
            TRAJECTORY_MODE_TO_STRING = StrReplace("LINEAR_MOVEMENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TrajectoryMode::PTP_MOVEMENT: {
            TRAJECTORY_MODE_TO_STRING = StrReplace("PTP_MOVEMENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TRAJECTORY_MODE_TO_STRING = CONCAT("TRAJECTORY_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TRAJECTORY_MODE_TO_STRING;
}

}  // namespace srci
