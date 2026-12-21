# Uses the installed library with find_package, like the program of a user:
#   cmake -S .github/package_test -B build/use -DCMAKE_PREFIX_PATH=<installation>
cmake_minimum_required(VERSION 3.16)
project(srci_package_test LANGUAGES CXX)
enable_testing()
find_package(srci_client REQUIRED)
foreach(library client client_shared)
    if(TARGET srci::${library})
        add_executable(use_${library} main.cpp)
        target_link_libraries(use_${library} PRIVATE srci::${library})
        add_test(NAME use_${library} COMMAND use_${library})
    endif()
endforeach()
if(WIN32 AND TARGET srci::client_shared)
    add_custom_command(TARGET use_client_shared POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:srci::client_shared> $<TARGET_FILE_DIR:use_client_shared>)
endif()
