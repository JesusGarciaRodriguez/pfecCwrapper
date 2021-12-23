cmake_minimum_required(VERSION 3.5)

project(pfeclib VERSION 0.0.1 DESCRIPTION "Wrapper library for pairing-friendly EC arithmetic")

SET(SRC_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")

SET(HEADER_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")

include_directories(${HEADER_PATH})

add_library(pfec STATIC 
        "${SRC_PATH}/AMCLcore/Zp.c")

add_executable(example_test 
        "${SRC_PATH}/example/main_test.c")

target_link_libraries(example_test
        pfec)

set_target_properties( pfec example_test
    PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/lib"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/bin"
)