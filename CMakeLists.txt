cmake_minimum_required(VERSION 3.24)
project(tetris)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(tetris main.cpp)

target_link_libraries(tetris PRIVATE raylib)
