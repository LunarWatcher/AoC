# The bulk of the source files are separated into a library for them to be testable.
add_library(aoc2025src STATIC
    aoc25/days/Day1.cpp
    aoc25/days/Day2.cpp
    aoc25/days/Day3.cpp
    aoc25/days/Day4.cpp
    aoc25/days/Day5.cpp
    aoc25/days/Day6.cpp
    aoc25/days/Day7.cpp
    aoc25/days/Day8.cpp
    aoc25/days/Day9.cpp
    aoc25/days/Day10.cpp
    aoc25/days/Day11.cpp
    aoc25/days/Day12.cpp
)
add_executable(aoc-2025 aoc25/Main.cpp)

target_compile_definitions(
    aoc-2025 PUBLIC AOC_YEAR=2025
)
target_include_directories(aoc2025src PUBLIC ./)
target_link_libraries(
    aoc2025src
PUBLIC
    aoc-common
)

target_link_libraries(aoc-2025 aoc2025src)
# vim:ft=cmake
