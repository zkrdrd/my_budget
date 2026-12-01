cmake_minimum_required(VERSION 3.16)
project(test_base CXX)

enable_testing()

# Настройка Google Test
find_package(GTest REQUIRED)
include(GoogleTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(vallet_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/vallet/base.cpp
)

target_include_directories(vallet_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
    # ${CMAKE_CURRENT_SOURCE_DIR}/../src/vallet
)

add_executable(test_vallet
    test_base.cpp
)

enable_testing()

target_link_libraries(test_vallet PRIVATE vallet_lib GTest::gtest_main)

gtest_discover_tests(test_vallet)