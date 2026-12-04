#include "aoc19/days/Day16.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Day 16, input 1", "[D16]") {
    aoc2019::Day16 d("test/day16.1.txt");
    d.parse();
    REQUIRE(std::get<int64_t>(d.part2()) == 84462026ull);
        
}
