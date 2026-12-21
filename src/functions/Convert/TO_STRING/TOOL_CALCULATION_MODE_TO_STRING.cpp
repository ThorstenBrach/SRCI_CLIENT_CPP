// SRCI Robot Library - C++ client: TOOL_CALCULATION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/TOOL_CALCULATION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/TOOL_CALCULATION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> TOOL_CALCULATION_MODE_TO_STRING(ToolCalculationMode Value) {
    STRING<80> TOOL_CALCULATION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case ToolCalculationMode::TWO_POINT_Z_METHOD: {
            TOOL_CALCULATION_MODE_TO_STRING = StrReplace("TWO_POINT_Z_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ToolCalculationMode::THREE_POINT_METHOD: {
            TOOL_CALCULATION_MODE_TO_STRING = StrReplace("THREE_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ToolCalculationMode::FOUR_POINT_METHOD: {
            TOOL_CALCULATION_MODE_TO_STRING = StrReplace("FOUR_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ToolCalculationMode::FIVE_POINT_METHOD: {
            TOOL_CALCULATION_MODE_TO_STRING = StrReplace("FIVE_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ToolCalculationMode::SIX_POINT_METHOD: {
            TOOL_CALCULATION_MODE_TO_STRING = StrReplace("SIX_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ToolCalculationMode::ABC_WORLD_METHOD: {
            TOOL_CALCULATION_MODE_TO_STRING = StrReplace("ABC_WORLD_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case ToolCalculationMode::ABC_TWO_POINT_METHOD: {
            TOOL_CALCULATION_MODE_TO_STRING = StrReplace("ABC_TWO_POINT_METHOD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            TOOL_CALCULATION_MODE_TO_STRING = CONCAT("TOOL_CALCULATION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return TOOL_CALCULATION_MODE_TO_STRING;
}

}  // namespace srci
