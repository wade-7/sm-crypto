cmake_minimum_required(VERSION 3.16)
project(sm-crypto CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SM3 算法库
add_library(sm3 sm3/sm3.cpp)
target_include_directories(sm3 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 演示程序
add_executable(sm3_demo main.cpp)
target_link_libraries(sm3_demo PRIVATE sm3)
