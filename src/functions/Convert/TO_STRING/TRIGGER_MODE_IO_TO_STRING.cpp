// SRCI Robot Library - C++ client: TRIGGER_MODE_IO_TO_STRING (ST source: Functions/Convert/TO_STRING/TRIGGER_MODE_IO_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TRIGGER_MODE_IO_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TRIGGER_MODE_IO_TO_STRING(TriggerModeIo Value) {
    STRING<80> TRIGGER_MODE_IO_TO_STRING = STRING<80>();
    switch (Value) {
        case TriggerModeIo::INVALID: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INVALID ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_INPUT_RISING_EDGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_INPUT_RISING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_INPUT_FALLING_EDGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_INPUT_FALLING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_INPUT_RISING_OR_FALLING_EDGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_INPUT_RISING_OR_FALLING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_INPUT_RISING_OR_FALLING_EDGE_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_INPUT_RISING_OR_FALLING_EDGE_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_OUTPUT_RISING_EDGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_OUTPUT_RISING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_OUTPUT_FALLING_EDGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_OUTPUT_FALLING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_OUTPUT_RISING_OR_FALLING_EDGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_OUTPUT_RISING_OR_FALLING_EDGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::DIGITAL_OUTPUT_RISING_OR_FALLING_EDGE_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("DIGITAL_OUTPUT_RISING_OR_FALLING_EDGE_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_EXCEEDING_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_EXCEEDING_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_ENTERING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_ENTERING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_ENTERING_OR_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_ENTERING_OR_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_INPUT_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_INPUT_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_EXCEEDING_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_EXCEEDING_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_ENTERING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_ENTERING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_ENTERING_OR_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_ENTERING_OR_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::ANALOG_OUTPUT_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("ANALOG_OUTPUT_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_EXCEEDING_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_EXCEEDING_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_VALUE_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_VALUE_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_ENTERING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_ENTERING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::INTEGER_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("INTEGER_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_EXCEEDING_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_EXCEEDING_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_EXCEEDING_OR_FALLING_BELOW_DEFINED_THRESHOLD_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_ENTERING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_ENTERING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case TriggerModeIo::REAL_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED: {
            TRIGGER_MODE_IO_TO_STRING = StrReplace("REAL_REGISTER_ENTERING_OR_LEAVING_DEFINED_RANGE_INVERTED ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TRIGGER_MODE_IO_TO_STRING = CONCAT("TRIGGER_MODE_IO_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TRIGGER_MODE_IO_TO_STRING;
}

}  // namespace srci
