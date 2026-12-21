# Your own project with the ready-made package of a release (README.md): this folder does not need the
# source code of the library and can be copied anywhere.
#
#   cmake -S . -B build -DCMAKE_PREFIX_PATH=<unpacked package>
#   cmake --build build --config Release
cmake_minimum_required(VERSION 3.16)
project(my_robot_program LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
option(USE_SHARED "Use the shared library (DLL / .so) instead of the static one" ON)

find_package(srci_client REQUIRED)

add_executable(my_robot_program main.cpp)
if(USE_SHARED)
    target_link_libraries(my_robot_program PRIVATE srci::client_shared)
    if(WIN32)
        # the DLL must be next to the program
        add_custom_command(TARGET my_robot_program POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:srci::client_shared> $<TARGET_FILE_DIR:my_robot_program>)
    endif()
else()
    target_link_libraries(my_robot_program PRIVATE srci::client)
endif()
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT my_robot_program)
