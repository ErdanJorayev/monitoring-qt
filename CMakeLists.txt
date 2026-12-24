cmake_minimum_required(VERSION 3.16)

project(TaskManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(TaskManager
    src/main.cpp
    src/window.h
    src/window.cpp
    src/monitor.h
    src/monitor.cpp
)

target_link_libraries(TaskManager PRIVATE Qt6::Widgets)