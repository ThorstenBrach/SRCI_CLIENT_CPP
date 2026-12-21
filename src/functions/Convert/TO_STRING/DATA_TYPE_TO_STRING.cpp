// SRCI Robot Library - C++ client: DATA_TYPE_TO_STRING (ST source: Functions/Convert/TO_STRING/DATA_TYPE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/DATA_TYPE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> DATA_TYPE_TO_STRING(DataType Value) {
    STRING<80> DATA_TYPE_TO_STRING = STRING<80>();
    switch (Value) {
        case DataType::TYPE_BOOL: {
            DATA_TYPE_TO_STRING = StrReplace("BOOL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_BYTE: {
            DATA_TYPE_TO_STRING = StrReplace("BYTE ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_WORD: {
            DATA_TYPE_TO_STRING = StrReplace("WORD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_DWORD: {
            DATA_TYPE_TO_STRING = StrReplace("DWORD ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_SINT: {
            DATA_TYPE_TO_STRING = StrReplace("SINT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_USINT: {
            DATA_TYPE_TO_STRING = StrReplace("USINT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_INT: {
            DATA_TYPE_TO_STRING = StrReplace("INT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_UINT: {
            DATA_TYPE_TO_STRING = StrReplace("UINT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_DINT: {
            DATA_TYPE_TO_STRING = StrReplace("DINT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_UDINT: {
            DATA_TYPE_TO_STRING = StrReplace("UDINT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_REAL: {
            DATA_TYPE_TO_STRING = StrReplace("REAL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_CHAR: {
            DATA_TYPE_TO_STRING = StrReplace("CHAR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case DataType::TYPE_CHAR_ARRAY: {
            DATA_TYPE_TO_STRING = StrReplace("ARRAY[0..3] OF CHAR ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            DATA_TYPE_TO_STRING = CONCAT("DATA_TYPE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return DATA_TYPE_TO_STRING;
}

}  // namespace srci
