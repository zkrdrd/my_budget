cmake_minimum_required(VERSION 3.16)
project(test_base CXX)

enable_testing()

# Настройка Google Test
find_package(GTest REQUIRED)
include(GoogleTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# add_library(base STATIC
#     base.cpp
#     # сюда добавляете новые .cpp
# )

add_executable(test_base 
    test_base.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/base.cpp
)

target_include_directories(test_base PRIVATE
   # ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)
enable_testing()

target_link_libraries(test_base PRIVATE GTest::gtest_main)

gtest_discover_tests(test_base)