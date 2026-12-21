cmake_minimum_required(VERSION 3.16)
project(srci_client VERSION 1.5.8 LANGUAGES CXX)

include(src/sources.cmake)
add_library(srci_client STATIC ${SRCI_SOURCES})
add_library(srci::client ALIAS srci_client)
target_compile_features(srci_client PUBLIC cxx_std_17)
target_include_directories(srci_client PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    # /MP: compile in parallel; /bigobj: many inline functions
    target_compile_options(srci_client PRIVATE /MP /bigobj /utf-8 /permissive-)
endif()

# Library parameters: -DSRCI_TOOL_MAX=20 ... (names see include/srci/parameters.hpp). They change the
# memory layout, so they are PUBLIC: the application is compiled with the same values.
foreach(name
        TOOL_MAX
        FRAME_MAX
        LOAD_MAX
        WORK_AREAS_MAX
        SYSTEM_LOG_MAX
        MESSAGE_LOG_MAX
        MESSAGE_TEXT_LEN
        LIST_ENTRIES_MAX
        PARAMETER_PAYLOAD_MAX
        RESPONSE_PAYLOAD_MAX
        SUB_PROGRAM_DATA_MAX
        SPLINE_DATA_MAX
        ACTIVE_CMD_REGISTER_ENTRIES_MAX
        MESSAGE_CODES_MAX
        FRAGMENT_MAX
        SWAP_BYTE_ORDER
        INVALID_FRAMES_CHECK_TIMEOUT
        ACR_USAGE_WARNING_LIMIT
        LOG_LINE_LEN)
    if(DEFINED SRCI_${name})
        target_compile_definitions(srci_client PUBLIC SRCI_${name}=${SRCI_${name}})
    endif()
endforeach()
