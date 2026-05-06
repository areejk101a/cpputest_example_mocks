cmake_minimum_required(VERSION 3.16)
project(embedded_project C CXX)

set(CMAKE_C_STANDARD 14)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED True)


# -------------------------
# Paths
# -------------------------
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(TEST_DIR ${CMAKE_SOURCE_DIR}/test)
set(MOCK_DIR ${CMAKE_SOURCE_DIR}/mocks)
set(PLATFORM_DIR ${CMAKE_SOURCE_DIR}/platform)

set(THIRD_PARTY ${CMAKE_SOURCE_DIR}/third_party)
set(CPPUTEST_HOME ${THIRD_PARTY}/cpputest)


# -------------------------
# Source Files
# -------------------------

# Core logic (NO main, NO platform)
file(GLOB_RECURSE COMMON_SOURCES
    ${SRC_DIR}/common/*.c
    ${SRC_DIR}/common/*.cpp
    ${SRC_DIR}/services/*.c
    ${SRC_DIR}/services/*.cpp
)

# Platform-specific (real hardware)
file(GLOB_RECURSE PLATFORM_SOURCES
    ${PLATFORM_DIR}/*.c
    ${PLATFORM_DIR}/*.cpp
)

# Application entry point
file(GLOB_RECURSE APP_MAIN
    ${SRC_DIR}/*.c
    ${SRC_DIR}/*.cpp
)

# Tests + mocks
file(GLOB_RECURSE TEST_SOURCES
    ${TEST_DIR}/unit/*.cpp
    ${TEST_DIR}/test_main.cpp
    ${MOCK_DIR}/*.cpp
)


# -------------------------
# Core Library
# -------------------------
# app_lib = reusable core logic (services + common)

add_library(app_lib ${COMMON_SOURCES})

target_include_directories(app_lib PUBLIC
    ${INCLUDE_DIR}
)

# -------------------------
# Production Executable
# -------------------------

# app = main + platform (hardware-specific)
add_executable(app
    ${APP_MAIN}
    ${PLATFORM_SOURCES}
)
# app = (main + platform) + app_lib
target_link_libraries(app
    app_lib
)


# -------------------------
# CppUTest
# -------------------------
add_subdirectory(${CPPUTEST_HOME})

# # Only tests need CppUTest includes — NOT app_lib
# target_include_directories(app_lib PUBLIC
#     ${INCLUDE_DIR}
# )
# target_include_directories(test_runner PRIVATE
#     ${CPPUTEST_HOME}/include
# )

# # Instead of global link_directories (better practice)
# # Look in this folder when resolving libraries like -lCppUTest
# link_directories(
#     ${CPPUTEST_HOME}/cpputest_build/src/.libs
# )

# -------------------------
# Test Executable
# -------------------------


# test_runner = test code + mocks
add_executable(test_runner
    ${TEST_SOURCES}
)

target_include_directories(test_runner PRIVATE
    ${INCLUDE_DIR}
    ${CPPUTEST_HOME}/include
    ${MOCK_DIR}
)

# test_runner = (tests + mocks) + app_lib + CppUTest
target_link_libraries(test_runner
    app_lib
    CppUTest
    CppUTestExt
)

target_compile_options(test_runner PRIVATE
    -Wall
    -Wextra
    -Werror
    -g
)

target_link_options(test_runner PRIVATE
    -Wl,--no-undefined
)
