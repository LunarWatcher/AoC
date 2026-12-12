#include <catch2/catch_test_macros.hpp>

#include <aoc26/days/Day10.hpp>

using namespace aoc2026;

TEST_CASE("Day 10, input 1", "[D10]") {
    Day10 d("test/day10.1.txt");
    d.parse();
    REQUIRE(d.maps.size() == 3);

    REQUIRE(std::get<uint64_t>(d.part1()) == 48384);
    REQUIRE(std::get<uint64_t>(d.part2()) == 21 * 16 * 34);
}
