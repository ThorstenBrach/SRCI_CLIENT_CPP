// SRCI Robot Library - C++ client: CONVEYOR_TYPE_TO_STRING (ST source: Functions/Convert/TO_STRING/CONVEYOR_TYPE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/CONVEYOR_TYPE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> CONVEYOR_TYPE_TO_STRING(ConveyorType Value) {
    STRING<80> CONVEYOR_TYPE_TO_STRING = STRING<80>();
    switch (Value) {
        case ConveyorType::LINEAR_CONVEYOR_TRACKING: {
            CONVEYOR_TYPE_TO_STRING = StrReplace("LINEAR_CONVEYOR_TRACKING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ConveyorType::CIRCULAR_CONVEYOR_TRACKING: {
            CONVEYOR_TYPE_TO_STRING = StrReplace("CIRCULAR_CONVEYOR_TRACKING ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            CONVEYOR_TYPE_TO_STRING = CONCAT("CONVEYOR_TYPE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return CONVEYOR_TYPE_TO_STRING;
}

}  // namespace srci
