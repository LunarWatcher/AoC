#include "Day9.hpp"
#include "common/loader/Loader.hpp"
#include <utility>
#include <print>

namespace aoc2026 {

void Day9::parse() {
    this->map = common::Loader::loadMap<TileType>(
        path,
        [](char ch) {
            switch (ch) {
            case '#':
                return TileType::Obstruction;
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
    auto map = this->map;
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

    // for (const auto& row : map) {
    //     for (const auto& tile : row) {
    //         switch (tile) {
    //         case TileType::Obstruction:
    //             std::print("#");
    //             break;
    //         case TileType::Damaged:
    //             std::print(".");
    //             break;
    //         case TileType::Vertical:
    //             std::print("|");
    //             break;
    //         case TileType::Horizontal:
    //             std::print("-");
    //             break;
    //         case TileType::BotRightCorner:
    //             std::print("F");
    //             break;
    //         case TileType::BotLeftCorner:
    //             std::print("7");
    //             break;
    //         case TileType::TopRightCorner:
    //             std::print("L");
    //             break;
    //         case TileType::TopLeftCorner:
    //             std::print("J");
    //             break;
    //         }
    //     }
    //     std::println();
    // }

    uint64_t out = 0;
    for (int64_t y = 0; y < height; ++y) {
        for (int64_t x = 0; x < width; ++x) {
            out += getPrintTime(map, x, y);
        }
    }
    return out;
}

common::Output Day9::part2() {
    uint64_t out = 0;
    for (int64_t y = 0; y < height; ++y) {
        for (int64_t x = 0; x < width; ++x) {
            out += getPrintTime(map, x, y);
        }
    }
    return out;
}

}
