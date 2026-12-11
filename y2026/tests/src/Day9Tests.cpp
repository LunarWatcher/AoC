#include "aoc26/days/Day9.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;

TEST_CASE("Day 9, input 1", "[D9]") {
    Day9 d("test/day9.1.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 1853455);
    REQUIRE(std::get<uint64_t>(d.part2()) == 2663193);
}


TEST_CASE("Day 9, input 1, internal validation", "[D9]") {
    Day9 d("test/day9.1.txt");
    d.parse();

    SECTION("Validate value() bounds") {
        REQUIRE(
            d.value(d.map, 0, 0) == Day9::TileType::Damaged
        );
        REQUIRE(
            d.value(d.map, -1, 0) == Day9::TileType::Obstruction
        );
        REQUIRE(
            d.value(d.map, d.width, 0) == Day9::TileType::Obstruction
        );
        REQUIRE(
            d.value(d.map, 0, -1) == Day9::TileType::Obstruction
        );
        REQUIRE(
            d.value(d.map, 0, d.height) == Day9::TileType::Obstruction
        );
    }

    SECTION("Validate connects()") {
        REQUIRE(
            d.connects(
                Day9::TileType::BotRightCorner,
                Day9::TileType::BotLeftCorner,
                false
            )
        );
        REQUIRE(
            d.connects(
                Day9::TileType::BotRightCorner,
                Day9::TileType::Damaged,
                false
            )
        );
    }

    SECTION("Validate resolveLegalTiles") {
        auto topLeft = d.resolveLegalTiles(d.map, 0, 0);
        REQUIRE(topLeft.has_value());
        REQUIRE((*topLeft) == Day9::TileType::BotRightCorner);
        auto topRight = d.resolveLegalTiles(d.map, d.width - 1, 0);
        REQUIRE(topRight.has_value());
        REQUIRE((*topRight) == Day9::TileType::BotLeftCorner);
        auto botLeft = d.resolveLegalTiles(d.map, 0, d.height - 1);
        REQUIRE(botLeft.has_value());
        REQUIRE((*botLeft) == Day9::TileType::TopRightCorner);
        auto botRight = d.resolveLegalTiles(d.map, d.width - 1, d.height - 1);
        REQUIRE(botRight.has_value());
        REQUIRE((*botRight) == Day9::TileType::TopLeftCorner);
    }

    SECTION("Validate edge-case with corner handling") {
        REQUIRE(
            d.connects(Day9::TileType::Horizontal, Day9::TileType::Damaged, false)
        );

        d.map.at(0).at(4) = Day9::TileType::Horizontal;
        REQUIRE(
            !d.resolveLegalTiles(d.map, 5, 0).has_value()
        );
    }
    SECTION("Validate edge-case with horizontal handling") {
        REQUIRE(
            d.resolveLegalTiles(d.map, 2, 1).has_value()
        );
        REQUIRE(
            (*d.resolveLegalTiles(d.map, 2, 1)) == Day9::TileType::Vertical
        );
    }
    SECTION("Validate edge-case with tri-graph resolution") {
        REQUIRE(
            !d.resolveLegalTiles(d.map, 5, 6).has_value()
        );
        REQUIRE(
            d.resolveLegalTiles(d.map, 7, 8).has_value()
        );
        REQUIRE(
            (*d.resolveLegalTiles(d.map, 7, 8)) == Day9::TileType::Horizontal
        );
    }
    SECTION("Validate edge-case with tri-graph resolution p2") {
        d.map.at(d.height - 1).at(d.width - 1) = Day9::TileType::TopLeftCorner;

        REQUIRE(
            d.resolveLegalTiles(d.map, d.width - 1, d.height - 2).has_value()
        );
        REQUIRE(
            (*d.resolveLegalTiles(d.map, d.width - 1, d.height - 2)) == Day9::TileType::BotLeftCorner
        );
    }

    SECTION("Misc") {
        REQUIRE(
            d.connects(Day9::TileType::Horizontal, Day9::TileType::BotLeftCorner, false)
        );
    }
}
