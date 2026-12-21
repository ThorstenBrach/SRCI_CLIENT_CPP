cmake_minimum_required(VERSION 3.16)
project(srci_client VERSION 1.5.8 LANGUAGES CXX)

add_library(srci_client INTERFACE)
add_library(srci::client ALIAS srci_client)
target_compile_features(srci_client INTERFACE cxx_std_17)
target_include_directories(srci_client INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
