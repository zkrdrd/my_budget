cmake_minimum_required(VERSION 3.16)
project(my_budget CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(vallet_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vallet/base.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vallet/base_vallet.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/uuid7/uuid7.cpp

)

target_include_directories(vallet_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/uuid7
    # ${CMAKE_CURRENT_SOURCE_DIR}/../src/vallet
)

add_executable(my_budget
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)

target_link_libraries(my_budget PRIVATE vallet_lib )

