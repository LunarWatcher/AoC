#include "aoc26/days/Day4.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Day 4, input 1", "[D4]") {
    aoc2026::Day4 d("test/day4.1.txt");
    d.parse();
    
    REQUIRE(
        std::get<uint64_t>(d.part1()) == 16
    );
}
