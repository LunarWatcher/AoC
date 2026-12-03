#include "aoc26/days/Day1.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Day 1, input 1", "[D1]") {
    aoc2026::Day1 d("test/day1.1.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 186276);
    REQUIRE(std::get<uint64_t>(d.part2()) == 193050);
}
