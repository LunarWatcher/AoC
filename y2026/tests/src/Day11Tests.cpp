#include "aoc26/days/Day11.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;

TEST_CASE("Day 11, input 1", "[D11]") {
    Day11 d("test/day11.1.txt");
    d.parse();

    REQUIRE(
        std::get<int64_t>(d.part1()) == 3545
    );
    REQUIRE(
        std::get<uint64_t>(d.part2()) == 40
    );
}
