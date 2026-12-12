#include <catch2/catch_test_macros.hpp>

#include "aoc26/days/Day1.hpp"
#include "aoc26/days/Day10.hpp"
#include "aoc26/days/Day11.hpp"
#include "aoc26/days/Day2.hpp"
#include "aoc26/days/Day3.hpp"
#include "aoc26/days/Day4.hpp"
#include "aoc26/days/Day5.hpp"
#include "aoc26/days/Day6.hpp"
#include "aoc26/days/Day7.hpp"
#include "aoc26/days/Day8.hpp"
#include "aoc26/days/Day9.hpp"

using namespace aoc2026;

TEST_CASE("Day 1 regression tests", "[Regression]") {
    Day1 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 239018234ull);
    REQUIRE(std::get<uint64_t>(d.part2()) == 136246968ull);
}

TEST_CASE("Day 2 regression tests", "[Regression]") {
    Day2 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 3690);
    REQUIRE(std::get<uint64_t>(d.part2()) == 6115);
}

TEST_CASE("Day 3 regression tests", "[Regression]") {
    Day3 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 281);
    REQUIRE(std::get<uint64_t>(d.part2()) == 944);
}

TEST_CASE("Day 4 regression tests", "[Regression]") {
    Day4 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 8144);
    REQUIRE(std::get<uint64_t>(d.part2()) == 1932);
}

TEST_CASE("Day 5 regression tests", "[Regression]") {
    Day5 d;
    d.parse();
    REQUIRE(std::get<int64_t>(d.part1()) == 17925);
    REQUIRE(std::get<int64_t>(d.part2()) == 41404222ll);
}

TEST_CASE("Day 6 regression tests", "[Regression]") {
    Day6 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 1282);
    REQUIRE(std::get<std::string>(d.part2()) == "42,37");
}

TEST_CASE("Day 7 regression tests", "[Regression]") {
    Day7 d;
    d.parse();
    REQUIRE(std::get<std::string>(d.part1()) == "11063,10112");
    REQUIRE(std::get<std::string>(d.part2()) == "19168,18757");
}

TEST_CASE("Day 8 regression tests", "[Regression]") {
    Day8 d;
    d.parse();
    REQUIRE(std::get<std::string>(d.part1()) == "krbknbpwkngqpwkr");
    REQUIRE(std::get<std::string>(d.part2()) == "bgqkwkrbgqpwnkrb");
}

TEST_CASE("Day 9 regression tests", "[Regression]") {
    Day9 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 7968858132ull);
    REQUIRE(std::get<uint64_t>(d.part2()) == 8735546897ull);
}

TEST_CASE("Day 10 regression tests", "[Regression]") {
    Day10 d;
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 39510761472ull);
    REQUIRE(std::get<uint64_t>(d.part2()) == 951962700ull);
}

TEST_CASE("Day 11 regression tests", "[Regression]") {
    Day11 d;
    d.parse();
    REQUIRE(std::get<int64_t>(d.part1()) == 144239902ll);
    REQUIRE(std::get<uint64_t>(d.part2()) == 169467959830040ull);
}
