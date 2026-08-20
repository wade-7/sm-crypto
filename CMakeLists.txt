cmake_minimum_required(VERSION 3.16)
project(sm-crypto CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sm3_demo main.cpp sm3.cpp)
