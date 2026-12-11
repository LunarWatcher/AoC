#include "Day9.hpp"
#include "common/loader/Loader.hpp"
#include <cassert>
#include <optional>
#include <queue>
#include <utility>
#include <print>

namespace aoc2026 {

void Day9::parse() {
    this->map = common::Loader::loadMap<TileType>(
        path,
        [&](char ch) {
            switch (ch) {
            case '#': {
                ++obstruction;
                return TileType::Obstruction;
            }
            case '.':
                return TileType::Damaged;
            case '|':
                return TileType::Vertical;
            case '-':
                return TileType::Horizontal;
            case 'F':
                return TileType::BotRightCorner;
            case '7':
                return TileType::BotLeftCorner;
            case 'L':
                return TileType::TopRightCorner;
            case 'J':
                return TileType::TopLeftCorner;
            default:
                std::unreachable();
            }
        }
    );

    this->width = map.at(0).size();
    this->height = map.size();
}

common::Output Day9::part1() {
    // auto map = this->map;
    // Always pre-add the corners. This means we don't need to explicitly look for obstructions
    // map.at(0).at(0) = TileType::BotRightCorner;
    // map.at(width - 1).at(0) = TileType::BotLeftCorner;
    // map.at(0).at(map.size() - 1) = TileType::TopRightCorner;
    // map.at(width - 1).at(map.size() - 1) = TileType::TopLeftCorner;

    size_t changes = 1;
    while (changes != 0) {
        changes = 0;
        for (int64_t y = 0; y < height; ++y) {
            for (int64_t x = 0; x < width; ++x) {
                auto tile = resolveLegalTiles(map, x, y);
                if (tile) {
                    map.at(y).at(x) = *tile;
                    ++changes;
                    // std::println("CHANGE {},{}", x, y);
                }
            }
        }
    }

    print(map);

    return score(map);
}


common::Output Day9::part2() {
    return "This implementation will not return in the lifetime of the universe probably";

    [[maybe_unused]]
    bool result = dfs(map, {{0, 0}}, {1, 0});

    // assert(result);
    return score(map);
}

}
