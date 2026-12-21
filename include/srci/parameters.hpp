// SRCI Robot Library - C++ client: library parameters
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/enums.hpp"

namespace srci {

/// Global variable list RobotLibraryParameter of the PLC library.
struct RobotLibraryParameter {
    /// Maximal amount of tools
#ifdef SRCI_TOOL_MAX
    static constexpr ::srci::DINT TOOL_MAX = SRCI_TOOL_MAX;
#else
    static constexpr ::srci::DINT TOOL_MAX = 20;
#endif
    /// Maximal amount of frames
#ifdef SRCI_FRAME_MAX
    static constexpr ::srci::DINT FRAME_MAX = SRCI_FRAME_MAX;
#else
    static constexpr ::srci::DINT FRAME_MAX = 20;
#endif
    /// Maximal amount of loads
#ifdef SRCI_LOAD_MAX
    static constexpr ::srci::DINT LOAD_MAX = SRCI_LOAD_MAX;
#else
    static constexpr ::srci::DINT LOAD_MAX = 20;
#endif
    /// Maximal amount of work areas
#ifdef SRCI_WORK_AREAS_MAX
    static constexpr ::srci::DINT WORK_AREAS_MAX = SRCI_WORK_AREAS_MAX;
#else
    static constexpr ::srci::DINT WORK_AREAS_MAX = 16;
#endif
    /// Maximal amount of system logs
#ifdef SRCI_SYSTEM_LOG_MAX
    static constexpr ::srci::DINT SYSTEM_LOG_MAX = SRCI_SYSTEM_LOG_MAX;
#else
    static constexpr ::srci::DINT SYSTEM_LOG_MAX = 32;
#endif
    /// Maximal amount of message logs
#ifdef SRCI_MESSAGE_LOG_MAX
    static constexpr ::srci::DINT MESSAGE_LOG_MAX = SRCI_MESSAGE_LOG_MAX;
#else
    static constexpr ::srci::DINT MESSAGE_LOG_MAX = 100;
#endif
    /// Maximum string length for message texts
#ifdef SRCI_MESSAGE_TEXT_LEN
    static constexpr ::srci::DINT MESSAGE_TEXT_LEN = SRCI_MESSAGE_TEXT_LEN;
#else
    static constexpr ::srci::DINT MESSAGE_TEXT_LEN = 255;
#endif
    /// Maximal amount of List entries
#ifdef SRCI_LIST_ENTRIES_MAX
    static constexpr ::srci::DINT LIST_ENTRIES_MAX = SRCI_LIST_ENTRIES_MAX;
#else
    static constexpr ::srci::DINT LIST_ENTRIES_MAX = 100;
#endif
    /// Maximal amount of bytes for the parameter payload
#ifdef SRCI_PARAMETER_PAYLOAD_MAX
    static constexpr ::srci::DINT PARAMETER_PAYLOAD_MAX = SRCI_PARAMETER_PAYLOAD_MAX;
#else
    static constexpr ::srci::DINT PARAMETER_PAYLOAD_MAX = 255;
#endif
    /// Maximal amount of bytes for the response payload
#ifdef SRCI_RESPONSE_PAYLOAD_MAX
    static constexpr ::srci::DINT RESPONSE_PAYLOAD_MAX = SRCI_RESPONSE_PAYLOAD_MAX;
#else
    static constexpr ::srci::DINT RESPONSE_PAYLOAD_MAX = 255;
#endif
    /// Maximal amount of bytes that can be exchanged with the sub program on the RC
#ifdef SRCI_SUB_PROGRAM_DATA_MAX
    static constexpr ::srci::DINT SUB_PROGRAM_DATA_MAX = SRCI_SUB_PROGRAM_DATA_MAX;
#else
    static constexpr ::srci::DINT SUB_PROGRAM_DATA_MAX = 189;
#endif
    /// Maximal amount of spline data
#ifdef SRCI_SPLINE_DATA_MAX
    static constexpr ::srci::DINT SPLINE_DATA_MAX = SRCI_SPLINE_DATA_MAX;
#else
    static constexpr ::srci::DINT SPLINE_DATA_MAX = 64;
#endif
    /// Maximal amount of entries in the Active Command Register
#ifdef SRCI_ACTIVE_CMD_REGISTER_ENTRIES_MAX
    static constexpr ::srci::DINT ACTIVE_CMD_REGISTER_ENTRIES_MAX = SRCI_ACTIVE_CMD_REGISTER_ENTRIES_MAX;
#else
    static constexpr ::srci::DINT ACTIVE_CMD_REGISTER_ENTRIES_MAX = 50;
#endif
    /// Maximal amount of message codes
#ifdef SRCI_MESSAGE_CODES_MAX
    static constexpr ::srci::DINT MESSAGE_CODES_MAX = SRCI_MESSAGE_CODES_MAX;
#else
    static constexpr ::srci::DINT MESSAGE_CODES_MAX = 15;
#endif
    /// Maximal amount of fragments
#ifdef SRCI_FRAGMENT_MAX
    static constexpr ::srci::DINT FRAGMENT_MAX = SRCI_FRAGMENT_MAX;
#else
    static constexpr ::srci::DINT FRAGMENT_MAX = 31;
#endif
    /// Flag to indicate that the byte order must be changed
#ifdef SRCI_SWAP_BYTE_ORDER
    static constexpr ::srci::BOOL SWAP_BYTE_ORDER = SRCI_SWAP_BYTE_ORDER;
#else
    static constexpr ::srci::BOOL SWAP_BYTE_ORDER = true;
#endif
    /// Timeout for checking for invalid frames
#ifdef SRCI_INVALID_FRAMES_CHECK_TIMEOUT
    static constexpr ::srci::TIME INVALID_FRAMES_CHECK_TIMEOUT = SRCI_INVALID_FRAMES_CHECK_TIMEOUT;
#else
    static constexpr ::srci::TIME INVALID_FRAMES_CHECK_TIMEOUT = 60000;
#endif
    /// Warning limit for ACR registers running low
#ifdef SRCI_ACR_USAGE_WARNING_LIMIT
    static constexpr ::srci::REAL ACR_USAGE_WARNING_LIMIT = SRCI_ACR_USAGE_WARNING_LIMIT;
#else
    static constexpr ::srci::REAL ACR_USAGE_WARNING_LIMIT = 80.0F;
#endif
    /// maximal length of a log line of ReadServerLog / ReadClientLog (element of LogFile)
#ifdef SRCI_LOG_LINE_LEN
    static constexpr ::srci::DINT LOG_LINE_LEN = SRCI_LOG_LINE_LEN;
#else
    static constexpr ::srci::DINT LOG_LINE_LEN = 1023;
#endif
};

}  // namespace srci
