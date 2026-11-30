cmake_minimum_required(VERSION 3.25)
project(lab1)

set(CMAKE_CXX_STANDARD 17)

find_program(CLANG_TIDY clang-tidy)

if (CLANG_TIDY)
    set(CMAKE_CXX_CLANG_TIDY ${CLANG_TIDY})
endif ()

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(priority_queue_lib priority_queue.cpp priority_queue.h)
target_include_directories(priority_queue_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(
        lab1
        priority_queue.cpp
        priority_queue.h
        priority_queue_tests.cpp
)

target_link_libraries(lab1 GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(lab1)