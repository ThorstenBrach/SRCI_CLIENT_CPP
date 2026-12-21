cmake_minimum_required(VERSION 3.16)

# the version is kept in one place: CLIENT_VERSION in include/srci/api.hpp
file(STRINGS include/srci/api.hpp version_line REGEX "CLIENT_VERSION = ")
string(REGEX REPLACE ".*\"([0-9.]+)\".*" "\\1" srci_version "${version_line}")
project(srci_client VERSION ${srci_version} LANGUAGES CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(top_level ON)
    if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
        set(CMAKE_BUILD_TYPE Release)
    endif()
else()
    set(top_level OFF)
endif()
option(SRCI_BUILD_EXAMPLES "Build the examples" ${top_level})

include(src/sources.cmake)
add_library(srci_client STATIC ${SRCI_SOURCES} src/api/client.cpp src/api/timer.cpp src/api/transport.cpp)
add_library(srci::client ALIAS srci_client)
target_compile_features(srci_client PUBLIC cxx_std_17)
target_include_directories(srci_client PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)

find_package(Threads REQUIRED)
target_link_libraries(srci_client PUBLIC Threads::Threads)
if(WIN32)
    target_link_libraries(srci_client PUBLIC ws2_32)
endif()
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

if(SRCI_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# cmake --install <build>: find_package(srci_client) and the target srci::client
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(package_dir ${CMAKE_INSTALL_LIBDIR}/cmake/srci_client)
set_target_properties(srci_client PROPERTIES EXPORT_NAME client)
install(TARGETS srci_client EXPORT srci_client_targets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/srci DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT srci_client_targets NAMESPACE srci:: DESTINATION ${package_dir})
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/srci_client-config.cmake
"include(CMakeFindDependencyMacro)
find_dependency(Threads)
include(\"\${CMAKE_CURRENT_LIST_DIR}/srci_client_targets.cmake\")
")
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/srci_client-config-version.cmake
                                 COMPATIBILITY SameMinorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/srci_client-config.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/srci_client-config-version.cmake DESTINATION ${package_dir})
