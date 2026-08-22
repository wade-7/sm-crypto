cmake_minimum_required(VERSION 3.19)
project(SM_GUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 你的 sm3 算法库：直接编译源文件，并把 sm-crypto 根目录加进 include 路径
# 路径：gui/SM_GUI/CMakeLists.txt → ../../sm3/sm3.cpp 定位到 sm-crypto/sm3/
add_library(sm3 STATIC ${CMAKE_CURRENT_SOURCE_DIR}/../../sm3/sm3.cpp)
target_include_directories(sm3 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../..)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(SM_GUI
    WIN32 MACOSX_BUNDLE
    main.cpp
    main_window.cpp
    main_window.h
    main_window.ui
)

target_link_libraries(SM_GUI
    PRIVATE
        Qt::Core
        Qt::Widgets
        sm3
)
