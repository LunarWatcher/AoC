#include <catch2/catch_test_macros.hpp>

#include "aoc/days/Day1.hpp"

using namespace aoc2026;

TEST_CASE("Day 1 regression tests", "[Regression]") {
    Day1 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 239018234ull);
    REQUIRE(std::get<uint64_t>(d.part2()) == 136246968ull);
}
