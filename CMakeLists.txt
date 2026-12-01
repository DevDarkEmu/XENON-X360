cmake_minimum_required(VERSION 3.22)

project(XENON_X360 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(xenon_core STATIC

    core/cpu/PowerPCInterpreter.cpp

    core/memory/Memory.cpp

)

target_include_directories(xenon_core PUBLIC

    core/cpu

    core/memory

)

target_compile_options(xenon_core PRIVATE

    -Wall
    -Wextra
    -Wpedantic

)
