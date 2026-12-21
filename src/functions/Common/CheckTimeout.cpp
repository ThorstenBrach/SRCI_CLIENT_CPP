// SRCI Robot Library - C++ client: CheckTimeout (ST source: Functions/Common/CheckTimeout.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Common/CheckTimeout.hpp"

namespace srci {

DINT CheckTimeout(TON* rTimer) {
    DINT CheckTimeout = 0;
    // Call timer
    (*rTimer)();

    // check if timer elapsed
    if (rTimer->Q == true) {
        // assign return value
        CheckTimeout = RobotLibraryConstants::OK;
    } else {
        // assign return value
        CheckTimeout = RobotLibraryConstants::RUNNING;
    }
    return CheckTimeout;
}

}  // namespace srci
