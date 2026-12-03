#include "aoc26/days/Day2.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Day 2, input 1", "[D2]") {
    aoc2026::Day2 d("test/day2.1.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 16);
}

TEST_CASE("Day 2, input 2", "[D2]") {
    aoc2026::Day2 d("test/day2.2.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 16);
    REQUIRE(std::get<uint64_t>(d.part2()) == 32);
}
