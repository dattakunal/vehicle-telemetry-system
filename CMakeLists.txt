cmake_minimum_required(VERSION 3.16)

project(vehicle_telemetry_system)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

add_executable(vehicle_telemetry_system
    src/main.cpp
)
