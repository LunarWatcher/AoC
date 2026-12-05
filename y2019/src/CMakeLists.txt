add_library(aoc2019src STATIC
    aoc19/days/Day1.cpp
    aoc19/days/Day2.cpp
    aoc19/days/Day3.cpp
    aoc19/days/Day4.cpp
    aoc19/days/Day5.cpp
    aoc19/days/Day6.cpp
    aoc19/days/Day7.cpp
    aoc19/days/Day8.cpp
    aoc19/days/Day9.cpp
    aoc19/days/Day10.cpp
    aoc19/days/Day11.cpp
    aoc19/days/Day12.cpp
    aoc19/days/Day13.cpp
    aoc19/days/Day14.cpp
    aoc19/days/Day15.cpp
    aoc19/days/Day16.cpp
    aoc19/days/Day17.cpp
    # ADD_SOURCE

    aoc19/intcode/IntCode.cpp
)
add_executable(aoc-2019 aoc19/Main.cpp)

target_include_directories(aoc2019src PUBLIC ./)
target_link_libraries(
    aoc2019src
PUBLIC
    aoc-common
)

target_link_libraries(aoc-2019 aoc2019src)
# vim:ft=cmake
