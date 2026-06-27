cmake_minimum_required(VERSION 3.20)
project(raceforge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(raceforge
    src/main.cpp
    src/scenarios/phantom_race.cpp
    src/scenarios/silent_deadlock.cpp
)

target_compile_options(raceforge PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
