add_executable(tests-2026
    src/Day1Tests.cpp
    src/Day2Tests.cpp
    src/Day3Tests.cpp
    src/Day4Tests.cpp
    src/Day5Tests.cpp
    src/Day6Tests.cpp
    src/Day7Tests.cpp
    src/Day8Tests.cpp
    src/Day9Tests.cpp
    src/Day10Tests.cpp
    src/Day11Tests.cpp
    # ADD_TEST_SOURCE

    # Exists to allow for improvements without needing to manually check new answers.
    # This contains tests against the expected output on the real input.
    src/RegressionTests.cpp
)

target_link_libraries(tests-2026 Catch2::Catch2WithMain)
target_link_libraries(tests-2026 aoc2026src)

# vim:ft=cmake
