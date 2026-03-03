cmake_minimum_required(VERSION 3.16)
project(sil_bms_demo C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

add_library(bms_core
    src/tc74.c
    src/bms_thermal.c
)
target_include_directories(bms_core PUBLIC src)

# --- Host tests (SIL) ---
if(NOT CMAKE_CROSSCOMPILING)
    enable_testing()

    # Option 1: add_subdirectory if you vendored googletest:
    # add_subdirectory(third_party/googletest)

    # Option 2: FetchContent (recommended)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(test_all
        tests/test_tc74.cpp
        tests/test_bms_thermal.cpp
    )
    target_include_directories(test_all PRIVATE tests src)
    target_link_libraries(test_all PRIVATE bms_core gtest gmock gtest_main)

    add_test(NAME all COMMAND test_all)
endif()
