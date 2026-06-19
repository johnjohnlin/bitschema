cmake_minimum_required(VERSION 3.10)
project(bitschema VERSION 1.0.0)

find_package(GTest REQUIRED)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Coverage
option(ENABLE_COVERAGE "Enable coverage reporting" OFF)
if(ENABLE_COVERAGE)
    set(CMAKE_BUILD_TYPE Debug)
    add_compile_options(--coverage)
    add_link_options(--coverage)
endif()

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-fno-exceptions -Wall -Wextra -Wpedantic -Wno-sign-compare)
elseif (MSVC)
    add_compile_options(/W4)
endif()

# Include current source directory for headers
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

#######################################
# build our library
#######################################

# Collect cpp files (recursively) and split regular library sources vs tests (files ending with ".test.cpp")
file(GLOB_RECURSE BITSCHEMA_FILES
    "bitschema/*.cpp"
)

# Lists to populate
# We have 2 lists
# 1. BITSCHEMA_SRCS - all non-test source files
# 2. BITSCHEMA_TEST_MAIN - all test source files that will be compiled into executables and run by ctest (ending with .test.cpp)
set(BITSCHEMA_SRCS "")
set(BITSCHEMA_TEST_MAIN "")

foreach(FP ${BITSCHEMA_FILES})
    # get the filename with extension, e.g. "*.test.cpp"
    get_filename_component(FNAME ${FP} NAME)
    if(FNAME MATCHES ".*\\.test\\.cpp$")
        list(APPEND BITSCHEMA_TEST_MAIN "${FP}")
    else()
        list(APPEND BITSCHEMA_SRCS "${FP}")
    endif()
endforeach()

# Create bitschema library from non-test sources
add_library(bitschema STATIC ${BITSCHEMA_SRCS})
target_include_directories(bitschema PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Build unittest targets for each *.test.cpp and register with CTest
enable_testing()
foreach(TEST_SRC ${BITSCHEMA_TEST_MAIN})
    get_filename_component(FNAME ${TEST_SRC} NAME)
    string(REGEX REPLACE "\\.cpp$" "" TEST_NAME_NO_EXT ${FNAME})
    # sanitize a valid CMake target name (replace dots with underscores)
    string(REPLACE "." "_" TEST_TARGET ${TEST_NAME_NO_EXT})
	set(TEST_TARGET ut_${TEST_TARGET})
    add_executable(${TEST_TARGET} ${TEST_SRC})
    target_link_libraries(${TEST_TARGET} PRIVATE bitschema GTest::GTest GTest::Main)
    add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET})
endforeach()
