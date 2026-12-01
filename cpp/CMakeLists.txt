cmake_minimum_required(VERSION 4.0)

set(CMAKE_PROJECT_TOP_LEVEL_INCLUDES ${CMAKE_CURRENT_SOURCE_DIR}/cmake/conan.cmake)

project(AdventOfCode
    DESCRIPTION "Advent of Code solutions in C++."
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(aoc ${CMAKE_BINARY_DIR}/aoc-lib)

find_package(CLI11 CONFIG REQUIRED)

file(GLOB_RECURSE AOC_SOLUTIONS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(aoc main.cpp ${AOC_SOLUTIONS})
target_link_libraries(aoc PRIVATE aoc::aoc CLI11::CLI11)
