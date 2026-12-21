// SRCI Robot Library - C++ client: SENSOR_CONNECTION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/SENSOR_CONNECTION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/SENSOR_CONNECTION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> SENSOR_CONNECTION_MODE_TO_STRING(SensorConnectionMode Value) {
    STRING<80> SENSOR_CONNECTION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case SensorConnectionMode::RC_SENSOR_ALGORITHM: {
            SENSOR_CONNECTION_MODE_TO_STRING = StrReplace("RC_SENSOR_ALGORITHM ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SensorConnectionMode::PLC_SENSOR_RC_ALGORITHM: {
            SENSOR_CONNECTION_MODE_TO_STRING = StrReplace("PLC_SENSOR_RC_ALGORITHM ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case SensorConnectionMode::PLC_SENSOR_ALGORITHM: {
            SENSOR_CONNECTION_MODE_TO_STRING = StrReplace("PLC_SENSOR_ALGORITHM ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            SENSOR_CONNECTION_MODE_TO_STRING = CONCAT("SENSOR_CONNECTION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return SENSOR_CONNECTION_MODE_TO_STRING;
}

}  // namespace srci
