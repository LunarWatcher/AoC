add_library(aoc2026src STATIC
    aoc/days/Day1.cpp
    aoc/days/Day2.cpp
)
add_executable(aoc-2026 aoc/Main.cpp)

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
