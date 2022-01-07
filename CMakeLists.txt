cmake_minimum_required(VERSION 3.11)

project(pfeclib VERSION 0.0.1 DESCRIPTION "Wrapper library for pairing-friendly EC arithmetic")

# C11
set(CMAKE_C_STANDARD 11)

# Fix for sh.exe in path
set(DCMAKE_SH="CMAKE_SH-NOTFOUND")

# Set folder paths
SET(SRC_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")
SET(HEADER_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")
SET(LIB_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lib")
SET(TEST_PATH "${CMAKE_CURRENT_SOURCE_DIR}/test")


# Includes
include_directories(${HEADER_PATH})

# Add libraries' subdirectories
add_subdirectory("${LIB_PATH}/Miracl_BLS12381_32b")

# Miracle Core BLS381_32bits instantiation
SET(M_BLS381_32 "pfec_Miracl_Bls381_32")

SET(M_BLS381_32_SRC_PATH "${SRC_PATH}/Miracl_BLS12381_32b")

add_library(${M_BLS381_32} STATIC 
        "${M_BLS381_32_SRC_PATH}/types.h"
        "${M_BLS381_32_SRC_PATH}/Zp.c"
        "${M_BLS381_32_SRC_PATH}/g1.c"
        "${M_BLS381_32_SRC_PATH}/g2.c"
        "${M_BLS381_32_SRC_PATH}/g3.c"
        "${M_BLS381_32_SRC_PATH}/pair.c")

target_link_libraries(${M_BLS381_32}
        mcbls381_32b)

# Example executable
add_executable(example_test 
        "${SRC_PATH}/example/main_test.c")

target_link_libraries(example_test
        ${M_BLS381_32})

# Testing (with cmocka)
enable_testing()
add_subdirectory("${TEST_PATH}/cmocka")

add_cmocka_test(testWithCmocka 
                SOURCES "${TEST_PATH}/main.c" 
                LINK_LIBRARIES ${M_BLS381_32} cmocka)

# Modifying output folders for libs/binaries
set_target_properties(${M_BLS381_32} example_test testWithCmocka
PROPERTIES
ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/lib"
LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/lib"
RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/bin"
)