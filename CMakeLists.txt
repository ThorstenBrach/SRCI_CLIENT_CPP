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

option(SRCI_BUILD_SHARED "Additionally build the shared library srci::client_shared" OFF)

find_package(Threads REQUIRED)
include(src/sources.cmake)
list(APPEND SRCI_SOURCES src/api/client.cpp src/api/clock.cpp src/api/timer.cpp src/api/transport.cpp)

# Library parameters: -DSRCI_TOOL_MAX=20 ... (names see include/srci/parameters.hpp). They change the
# memory layout, so they are PUBLIC: the application is compiled with the same values.
set(parameters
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

function(srci_library target type)
    add_library(${target} ${type} ${SRCI_SOURCES})
    target_compile_features(${target} PUBLIC cxx_std_17)
    target_include_directories(${target} PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)
    target_link_libraries(${target} PUBLIC Threads::Threads)
    if(WIN32)
        target_link_libraries(${target} PUBLIC ws2_32)
    endif()
    if(MSVC)
        # /MP: compile in parallel; /bigobj: many inline functions
        target_compile_options(${target} PRIVATE /MP /bigobj /utf-8 /permissive-)
    endif()
    foreach(name ${parameters})
        if(DEFINED SRCI_${name})
            target_compile_definitions(${target} PUBLIC SRCI_${name}=${SRCI_${name}})
        endif()
    endforeach()
    # Debug and Release can be installed into the same folder
    set_target_properties(${target} PROPERTIES DEBUG_POSTFIX d POSITION_INDEPENDENT_CODE ON)
endfunction()

srci_library(srci_client STATIC)
add_library(srci::client ALIAS srci_client)
set_target_properties(srci_client PROPERTIES EXPORT_NAME client)
set(libraries srci_client)
if(SRCI_BUILD_SHARED)
    srci_library(srci_client_shared SHARED)
    add_library(srci::client_shared ALIAS srci_client_shared)
    set_target_properties(srci_client_shared PROPERTIES EXPORT_NAME client_shared WINDOWS_EXPORT_ALL_SYMBOLS ON
        VERSION ${PROJECT_VERSION} SOVERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR})
    list(APPEND libraries srci_client_shared)
endif()

if(SRCI_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# cmake --install <build>: find_package(srci_client) and the target srci::client
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(package_dir ${CMAKE_INSTALL_LIBDIR}/cmake/srci_client)
install(TARGETS ${libraries} EXPORT srci_client_targets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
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
