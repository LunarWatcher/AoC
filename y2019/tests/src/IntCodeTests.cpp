#include "aoc19/intcode/IntCode.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Day 2 IntCode examples", "[D2][IntCode]") {
    SECTION("Main example") {
        aoc2019::IntCode computer {
            {{ 1,9,10,3,2,3,11,0,99,30,40,50 }}
        };

        auto result = computer.run();

        REQUIRE(result == 3500);
    }
}

TEST_CASE("Mode parsing", "[IntCode]") {
    aoc2019::IntCode computer{{}};
    SECTION("Sample from day 4") {
        REQUIRE(computer.resolveMode(1001, 0) == 0);
        REQUIRE(computer.resolveMode(1001, 1) == 1);
        for (size_t i = 0; i < 60; ++i) {
            REQUIRE(computer.resolveMode(1001, 2 + i) == 0);
        }
    }
    SECTION("Test handling of a full 3 digit modeset") {
        REQUIRE(computer.resolveMode(10101, 0) == 1);
        REQUIRE(computer.resolveMode(10101, 1) == 0);
        REQUIRE(computer.resolveMode(10101, 2) == 1);
    }
    SECTION("No modes specified should still work") {
        REQUIRE(computer.resolveMode(2, 0) == 0);
        REQUIRE(computer.resolveMode(2, 1) == 0);
        REQUIRE(computer.resolveMode(2, 2) == 0);
    }
}

TEST_CASE("Day 5 part 2 features", "[IntCode]") {
    aoc2019::IntCode computer{ 
        aoc2019::Program {
            {
                3,21,1008,21,8,20,1005,20,22,107,8,21,20,1006,20,31,
                1106,0,36,98,0,0,1002,21,125,20,4,20,1105,1,46,104,
                999,1105,1,46,1101,1000,1,20,4,20,1105,1,46,98,99
            }
        }
    };

    SECTION("Value < 8") {
        computer.input.push(6);
        computer.run();
        REQUIRE(computer.diagnostic() == 999);
    }
}

TEST_CASE("Relative mode") {
    SECTION("Small case") {
        aoc2019::IntCode computer {
            aoc2019::Program { { 104,1125899906842624ll,99 } }
        };
        computer.run();
        REQUIRE(computer.diagnostic() == 1125899906842624ll);
    }
    SECTION("Quine") {
        std::vector<int64_t> program = { 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99 };
        aoc2019::IntCode computer {
            aoc2019::Program {
                program
            }
        };

        computer.runUntilHalted();

        auto output = computer.output.data;
        REQUIRE(output.size() == program.size());
        REQUIRE(output == program);

    }
}
