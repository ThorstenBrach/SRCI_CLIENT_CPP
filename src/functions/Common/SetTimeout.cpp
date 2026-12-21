// SRCI Robot Library - C++ client: SetTimeout (ST source: Functions/Common/SetTimeout.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Common/SetTimeout.hpp"

namespace srci {

DINT SetTimeout(TIME PT, TON* rTimer) {
    DINT SetTimeout = 0;
    rTimer->IN = false;  // Reset timer
    (*rTimer)();
    rTimer->PT = PT;  // Start timer
    rTimer->IN = true;
    (*rTimer)();

    // assign return value
    SetTimeout = RobotLibraryConstants::OK;
    return SetTimeout;
}

}  // namespace srci
