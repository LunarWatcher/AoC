#include "Day9.hpp"
#include "common/data/DisjointSet.hpp"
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

    // print(map);
    //
    solvePart1(map);

    return score(map);
}

common::Output Day9::part2() {
    // common::DisjointSet<size_t> groups(width * height - obstruction);
    // size_t acc = 0;
    // std::unordered_map<common::Vec2, size_t, common::Vec2::Hash> point2pos;

    // std::unordered_set<common::Vec2, common::Vec2::Hash> visited;
    std::unordered_set<common::Vec2, common::Vec2::Hash> damaged;

    for (int64_t y = 0; y < height; ++y) {
        for (int64_t x = 0; x < width; ++x) {
            common::Vec2 curr { x, y };
            // auto next = curr;
            if (map.at(y).at(x) == TileType::Damaged) {
                damaged.insert(curr);
            }
        }
    }

    // std::println("Need to solve {} tiles", damaged.size());
    size_t changes = 1;
    while (changes != 0 && damaged.size() != 0) {
        changes = 0;

        std::unordered_set<common::Vec2, common::Vec2::Hash> kill;
        kill.reserve(damaged.size());
        for (auto& p : damaged) {
            // Avoid reprocessing constraint-propagated points
            if (map.at(p.y).at(p.x) != TileType::Damaged) {
                kill.insert(p);
                continue;
            }
            auto possibleTiles = getPossibleTiles(map, p);

            assert(!possibleTiles.empty());
            if (possibleTiles.size() == 2) {
                std::optional<decltype(map)> legalMap = std::nullopt;
                for (auto tile : possibleTiles) {
                    // std::println("Test {} at {},{}", static_cast<int>(tile), p.x, p.y);
                    auto newMap = map;
                    // auto newGroups = groups;
                    newMap.at(p.y).at(p.x) = tile;

                    auto [a, b] = getConnectionTiles(p, tile);

                    [[maybe_unused]]
                    auto aTile = value(newMap, a.x, a.y);
                    [[maybe_unused]]
                    auto bTile = value(newMap, b.x, b.y);

                    // This should have >2 non-damaged neighbours
                    assert(aTile != TileType::Damaged || bTile != TileType::Damaged);

                    if (!solvePart1(newMap, true)) {
                        continue;
                    }
                    for (int64_t x = 0; x < width; ++x) {
                        for (int64_t y = 0; y < height; ++y) {
                            if (
                                map.at(y).at(x) == TileType::Damaged
                                || map.at(y).at(x) == TileType::Obstruction
                            ) {
                                continue;
                            }
                            auto result = isCycle(newMap, { x, y });
                            
                            if (result == CycleResult::Full) {
                                goto done;
                            } else if (result == CycleResult::Invalid) {
                                // std::println("Found cycle at {},{}", x, y);
                                // print(newMap);
                                goto invalid;
                            }
                        }
                    }
                done:

                    // std::println("Found possible legal at {},{}", p.x, p.y);

                    if (legalMap.has_value()) {
                        goto nope;
                    }
                    kill.insert(p);
                    legalMap = newMap;
                    break;
                invalid:
                }

                if (legalMap) {
                    map = *legalMap;
                    ++changes;
                    // std::println("boop");
                    // break;
                }

            nope:
            } else if (possibleTiles.size() == 1) {
                map.at(p.y).at(p.x) = possibleTiles.at(0);
                ++changes;
                kill.insert(p);
            }
        }

        std::erase_if(
            damaged,
            [&](auto& v) -> bool { return kill.contains(v); }
        );

        std::println("{} remain", damaged.size());
        // print(map);
    }
    assert(damaged.size() == 0);
    // assert(groups.remaining == 1);

    // print(map);

    // assert(result);
    return score(map);
}

}
