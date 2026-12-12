add_library(aoc2026src STATIC
    aoc26/days/Day1.cpp
    aoc26/days/Day2.cpp
    aoc26/days/Day3.cpp
    aoc26/days/Day4.cpp
    aoc26/days/Day5.cpp
    aoc26/days/Day6.cpp
    aoc26/days/Day7.cpp
    aoc26/days/Day8.cpp
    aoc26/days/Day9.cpp
    aoc26/days/Day10.cpp
    aoc26/days/Day11.cpp
    # ADD_SOURCE
)
add_executable(aoc-2026 aoc26/Main.cpp)

target_compile_definitions(
    aoc-2026 PUBLIC AOC_YEAR=2026
)
target_include_directories(aoc2026src PUBLIC ./)
target_link_libraries(
    aoc2026src
PUBLIC
    aoc-common
)

target_link_libraries(aoc-2026 aoc2026src)
# vim:ft=cmake
