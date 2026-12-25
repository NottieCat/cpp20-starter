cmake_minimum_required(VERSION 3.21)
project(cpp20_starter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_ASAN "Enable AddressSanitizer + UndefinedBehaviorSanitizer" OFF)
option(ENABLE_TSAN "Enable ThreadSanitizer" OFF)

# Shared compiler/linker flags target
add_library(project_options INTERFACE)
target_compile_options(project_options INTERFACE
    -Wall -Wextra -Wpedantic -Werror
    $<$<CONFIG:Release>:-O3 -march=native -DNDEBUG>
    $<$<CONFIG:Debug>:-g -O1 -fno-omit-frame-pointer>
)

if(ENABLE_ASAN)
    target_compile_options(project_options INTERFACE -fsanitize=address,undefined)
    target_link_options(project_options INTERFACE -fsanitize=address,undefined)
elseif(ENABLE_TSAN)
    target_compile_options(project_options INTERFACE -fsanitize=thread)
    target_link_options(project_options INTERFACE -fsanitize=thread)
endif()

# Your header-only library (same pattern used for STL/HFT libs)
add_library(starter_lib INTERFACE)
target_include_directories(starter_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(starter_lib INTERFACE project_options)

# Main executable
add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE starter_lib)

# Unit tests with GoogleTest
enable_testing()
find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(starter_tests tests/math_test.cpp)
target_link_libraries(starter_tests PRIVATE starter_lib GTest::gtest_main)
gtest_discover_tests(starter_tests)
