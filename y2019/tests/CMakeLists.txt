add_executable(tests-2019
    src/Day1Tests.cpp
    src/Day2Tests.cpp
    src/Day3Tests.cpp
    src/Day4Tests.cpp
    src/Day6Tests.cpp
    src/Day7Tests.cpp
    src/Day8Tests.cpp
    src/Day10Tests.cpp
    src/Day12Tests.cpp
    src/Day14Tests.cpp
    src/Day16Tests.cpp
    src/Day17Tests.cpp
    # ADD_TEST_SOURCE

    src/IntCodeTests.cpp

    # Exists to allow for improvements without needing to manually check new answers.
    # This contains tests against the expected output on the real input.
    src/RegressionTests.cpp
)

target_link_libraries(tests-2019 Catch2::Catch2WithMain)
target_link_libraries(tests-2019 aoc2019src)

# vim:ft=cmake
