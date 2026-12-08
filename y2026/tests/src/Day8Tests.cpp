#include "aoc26/days/Day8.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Day 8, input 1", "[D8]") {
    aoc2026::Day8 d("test/day8.1.txt");
    d.parse();
    REQUIRE(
        std::get<std::string>(d.part1()) == "dceacbed"
    );
    REQUIRE(
        std::get<std::string>(d.part2()) == "edebcaac"
    );
}
