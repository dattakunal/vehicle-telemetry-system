cmake_minimum_required(VERSION 3.16)

project(vehicle_telemetry_system)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

add_executable(vehicle_telemetry_system
    src/main.cpp
)

enable_testing()
add_subdirectory(tests)