// SRCI Robot Library - C++ client: constants
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/structs.hpp"

namespace srci {

/// Global variable list RobotLibraryConstants of the PLC library.
struct RobotLibraryConstants {
    /// Version of SRCI specification Bit 0-4 : Minor version = Features (0..31) Bit 5-7 : Major version
    /// = Breaking change (0..07)
    inline static const ::srci::VersionStruct SRCIVersion = [] { ::srci::VersionStruct v; v.MajorVersion = 1; v.MinorVersion = 5; v.PatchVersion = 0; return v; }();
    /// Version of the PLC library
    inline static const ::srci::VersionStruct PLCLibraryVersion = [] { ::srci::VersionStruct v; v.MajorVersion = 1; v.MinorVersion = 5; v.PatchVersion = 8; return v; }();
    /// Minimal axes group ID
    static constexpr ::srci::BYTE AXES_GROUP_ID_MIN = 0;
    /// Maximal axes groups ID
    static constexpr ::srci::BYTE AXES_GROUP_ID_MAX = 15;
    /// OK = 0
    static constexpr ::srci::DINT OK = 0;
    /// Running = 1
    static constexpr ::srci::DINT RUNNING = 1;
    /// HasError = -1
    static constexpr ::srci::DINT HAS_ERROR = -1;
    /// Null pointer
    static constexpr ::srci::DWORD XNULL = 0;
    /// Null pointer
    inline static const ::srci::BYTE* NULL_POINTER = nullptr;
    /// Real conversion factor ( REAL * 100 -> TO_INT )
    static constexpr ::srci::REAL REAL_CONVERSION_FACTOR = 100.0F;
    /// Active command
    static constexpr ::srci::UDINT ACTIVE_CMD = 1;
    /// Buffered command
    static constexpr ::srci::UDINT BUFFER_CMD = 2;
    /// Maximal length of additional text
    static constexpr ::srci::DINT MAX_ADD_TEXT_LENGTH = 40;
    /// characters of a log line per ReadServerLog response (SRCI SDK 1.1: 179; spec table 6-124: 187)
    static constexpr ::srci::DINT SERVER_LOG_CONTENT_MAX = 179;
    /// Upper index of the cyclic sub program data: 26 bytes (spec table 5-88, 6-711) one constant for
    /// all arrays of the cyclic sub program data
    static constexpr ::srci::DINT CYCLIC_SUB_PROGRAM_DATA_MAX = 25;
};

/// Global variable list RobotLibraryDefines of the PLC library.
struct RobotLibraryDefines {
    /// Maximal length of type name
    inline static ::srci::INT MaxTypeNameLength = 0;
};

}  // namespace srci
