#include "aoc26/days/Day9.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace aoc2026;

TEST_CASE("Day 9, input 1", "[D9]") {
    Day9 d("test/day9.1.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 1853455);
    REQUIRE(std::get<uint64_t>(d.part2()) == 2663193);
}

TEST_CASE("Post-p1 validation", "[D9]") {
    Day9 d("test/day9.1.txt");
    d.parse();

    REQUIRE(std::get<uint64_t>(d.part1()) == 1853455);

    for (int64_t x = 0; x < d.width; ++x) {
        for (int64_t y = 0; y < d.height; ++y) {
            if (d.map.at(y).at(x) != Day9::TileType::Damaged) {
                continue;
            }

            INFO("x,y=" << x << "," << y);
            REQUIRE(
                d.getPossibleTiles(
                    d.map, { x, y }
                ).size() > 1
            );
        }
    }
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

TEST_CASE("Loop detection") {
    Day9 d("test/day9.1-illegalsolve.txt");
    d.parse();

    for (int64_t x = 4; x < d.width; ++x) {
        for (int64_t y = d.height - 2; y < d.height; ++y) {
            INFO("x,y=" << x << "," << y);
            REQUIRE(
                d.isCycle(
                    d.map,
                    { x, y }
                ) == Day9::CycleResult::Invalid
            );
        }
    }
}

TEST_CASE("Connection derivation", "[D9]") {
    Day9 d("day9.txt");

    SECTION("BotRightCorner") {
        auto [a, b] = d.getConnectionTiles(
            { 0, 0 }, Day9::TileType::BotRightCorner
        );

        REQUIRE(
            a == common::Vec2 { 0, 1 }
        );
        REQUIRE(
            b == common::Vec2 { 1, 0 }
        );
    }

    SECTION("BotLeftCorner") {
        auto [a, b] = d.getConnectionTiles(
            { 1, 0 }, Day9::TileType::BotLeftCorner
        );

        REQUIRE(
            a == common::Vec2 { 1, 1 }
        );
        REQUIRE(
            b == common::Vec2 { 0, 0 }
        );
    }
}

TEST_CASE("Day 9, input 2", "[D9]") {
    Day9 d("test/day9.2.txt");
    d.parse();
    auto map = d.map;

    d.part1();
    REQUIRE(d.map == map);

    auto result = std::get<uint64_t>(d.part2());

    Day9 expected("test/day9.2-solved.txt");
    expected.parse();
    REQUIRE(expected.map == d.map);

    REQUIRE(
        std::get<uint64_t>(expected.part2()) == result
    );
    REQUIRE(expected.map == d.map);
}

TEST_CASE("Day 9, input 3", "[D9]") {
    Day9 d("test/day9.3.txt");
    d.parse();
    REQUIRE(std::get<uint64_t>(d.part1()) == 290521);
    REQUIRE(std::get<uint64_t>(d.part2()) == 662985);
}

TEST_CASE("Day 9, fucked handling on real input", "[D9]") {
    Day9 d("test/day9.4.txt");
    d.parse();
    // REQUIRE(std::get<uint64_t>(d.part1()) == 290521);
    // REQUIRE(std::get<uint64_t>(d.part2()) == 662985);

    auto possible = d.getPossibleTiles(
        d.map,
        {1, 2}
    );
    REQUIRE(possible.size() == 2);

    possible = d.getPossibleTiles(
        d.map,
        {2, 2}
    );
    REQUIRE(possible.size() == 2);

    d.map.at(2).at(2) = Day9::TileType::TopLeftCorner;

    possible = d.getPossibleTiles(d.map, { 1, 2 });
    REQUIRE(possible.size() == 1);
    REQUIRE(possible.at(0) == Day9::TileType::Horizontal);
    d.print(d.map);

    REQUIRE(
        d.solvePart1(d.map, true)
    );
}
