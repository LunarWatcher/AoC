#include <catch2/catch_test_macros.hpp>
#include "aoc26/days/Day3.hpp"

TEST_CASE("Day 3, input 1", "[D3]") {
    aoc2026::Day3 d("test/day3.1.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 2);
    REQUIRE(std::get<uint64_t>(d.part2()) == 2);
}

TEST_CASE("Day 3, input 2", "[D3]") {
    aoc2026::Day3 d("test/day3.2.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 5);
    REQUIRE(std::get<uint64_t>(d.part2()) == 6);
}
