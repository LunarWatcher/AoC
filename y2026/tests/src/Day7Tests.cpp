#include "aoc26/days/Day7.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Day 7, input 1", "[D7]") {
    aoc2026::Day7 d("test/day7.1.txt");
    d.parse();

    SECTION("Parsing") {
        REQUIRE(d.points.contains("SHOVEL"));
        REQUIRE(d.points.contains("A"));
        REQUIRE(d.points.contains("B"));
        REQUIRE(d.points.contains("C"));
        REQUIRE(d.points.contains("D"));
        REQUIRE(d.points.contains("E"));
        REQUIRE(d.points.contains("F"));
        REQUIRE(d.points.contains("G"));
    }
    SECTION("Output") {
        REQUIRE(
            std::get<std::string>(d.part1())
            ==
            "10185,13797"
        );
    }
}

