cmake_minimum_required(VERSION 3.16)
project(sm-crypto CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 可选：构建 Qt 图形界面（默认 OFF，需要 Qt 6）
option(BUILD_GUI "Build the Qt GUI" OFF)

# ===== SM3 算法库 =====
add_library(sm3 sm3/sm3.cpp)
target_include_directories(sm3 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(sm3 PRIVATE -Wall -Wextra)

# ===== 命令行工具：标准输入 → SM3 杂凑 =====
add_executable(sm3_demo main.cpp)
target_link_libraries(sm3_demo PRIVATE sm3)

# ===== 测试程序：国标附录 A 测试向量 =====
add_executable(sm3_test test/test_sm3.cpp)
target_link_libraries(sm3_test PRIVATE sm3)

# 注册 ctest 测试（供 ctest --test-dir build 使用）
enable_testing()
add_test(NAME sm3_test COMMAND sm3_test)

# ===== Qt 图形界面（可选）=====
if(BUILD_GUI)
    add_subdirectory(gui/SM_GUI)
endif()
