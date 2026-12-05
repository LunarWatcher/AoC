#include <catch2/catch_test_macros.hpp>

#include <aoc26/days/Day5.hpp>

using namespace aoc2026;

TEST_CASE("Test button logic for appending", "[D5]") {
    Day5::Button a {
        5,
        Day5::OpType::Append
    };

    int64_t num = 0;
    a.apply(num);
    REQUIRE(num == 5);
    a.apply(num);
    REQUIRE(num == 55);
}

TEST_CASE("Test button logic for multiplying", "[D5]") {
    Day5::Button a {
        5,
        Day5::OpType::Multiply
    };

    int64_t num = 5;
    a.apply(num);
    REQUIRE(num == 25);
}

TEST_CASE("Test button logic for dividing", "[D5]") {
    Day5::Button a {
        5,
        Day5::OpType::Divide
    };

    int64_t num = 25;
    a.apply(num);
    REQUIRE(num == 5);
}

TEST_CASE("Test button logic for backspace", "[D5]") {
    Day5::Button a {
        5,
        Day5::OpType::Backspace
    };

    int64_t num = 255;
    a.apply(num);
    REQUIRE(num == 25);
    a.apply(num);
    REQUIRE(num == 2);
    a.apply(num);
    REQUIRE(num == 0);
}

TEST_CASE("Test button logic for octal conversion", "[D5]") {
    Day5::Button a {
        1,
        Day5::OpType::AsOctal
    };

    int64_t num = 8;
    a.apply(num);
    REQUIRE(num == 10);

    num = 173;
    a.apply(num);
    REQUIRE(num == 255);
}

TEST_CASE("Day 5, input 1", "[D5]") {
    Day5 d("test/day5.1.txt");
    d.parse();
    REQUIRE(
        std::get<int64_t>(d.part1()) == 4268
    );
    REQUIRE(
        std::get<int64_t>(d.part2()) == 35332647ll
    );
}
