cmake_minimum_required(VERSION 3.15)

project(MiniEDR)

set(CMAKE_CXX_STANDARD 17)

add_executable(
    MiniEDR
    src/main.cpp
    src/process_monitor.cpp
)