#pragma once

#include "common/math/Vec.hpp"
#include <cassert>
#include <common/Day.hpp>
#include <print>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace aoc2026 {

class Day9 : public common::Day {
public:
    enum class TileType : short {
        Obstruction = 0,
        Damaged = 1,
        Vertical = 2,
        Horizontal = 3,
        // Note: the corners are named by how they connect, NOT where they go.
        BotRightCorner = 4, // F
        BotLeftCorner = 5, // 7
        TopRightCorner = 6, // L
        TopLeftCorner = 7, // J
    };
private:
    const inline static std::unordered_map<TileType, std::unordered_set<TileType>> connectsVertical {
        {
            TileType::Vertical,
            {
                TileType::TopLeftCorner,
                TileType::TopRightCorner,
                TileType::Vertical,
                TileType::Damaged,
            }
        },
        {
            TileType::Horizontal,
            {}
        },
        {
            TileType::BotLeftCorner,
            {
                TileType::TopLeftCorner,
                TileType::TopRightCorner,
                TileType::Vertical,
                TileType::Damaged,
            }
        },
        {
            TileType::BotRightCorner,
            {
                TileType::TopLeftCorner,
                TileType::TopRightCorner,
                TileType::Vertical,
                TileType::Damaged,
            }
        },
        {
            TileType::TopLeftCorner,
            {}
        },
        {
            TileType::TopRightCorner,
            {}
        },
        {
            TileType::Damaged,
            {
                TileType::TopLeftCorner,
                TileType::TopRightCorner,
                TileType::Vertical,
                TileType::Damaged,
            }
        }
    };
    const inline static std::unordered_map<TileType, std::unordered_set<TileType>> connectsHorizontal {
        {
            TileType::Vertical,
            {}
        },
        {
            TileType::Horizontal,
            {
                TileType::TopLeftCorner,
                TileType::BotLeftCorner,
                TileType::Horizontal,
                TileType::Damaged,
            }
        },
        {
            TileType::BotLeftCorner,
            {}
        },
        {
            TileType::BotRightCorner,
            {
                TileType::BotLeftCorner,
                TileType::TopLeftCorner,
                TileType::Horizontal,
                TileType::Damaged,
            }
        },
        {
            TileType::TopLeftCorner,
            {}
        },
        {
            TileType::TopRightCorner,
            {
                TileType::BotLeftCorner,
                TileType::TopLeftCorner,
                TileType::Horizontal,
                TileType::Damaged,
            }
        },
        {
            TileType::Damaged,
            {
                TileType::TopLeftCorner,
                TileType::BotLeftCorner,
                TileType::Horizontal,
                TileType::Damaged,
            }
        }
    };

    static inline std::unordered_set<TileType> expectsTileRight {
        TileType::Horizontal,
        TileType::BotRightCorner,
        TileType::TopRightCorner,
    };
    static inline std::unordered_set<TileType> expectsTileLeft {
        TileType::Horizontal,
        TileType::BotLeftCorner,
        TileType::TopLeftCorner,
    };
    static inline std::unordered_set<TileType> expectsTileBot {
        TileType::Vertical,
        TileType::BotLeftCorner,
        TileType::BotRightCorner,
    };
    static inline std::unordered_set<TileType> expectsTileTop {
        TileType::Vertical,
        TileType::TopLeftCorner,
        TileType::TopRightCorner,
    };

    static inline std::unordered_map<int, TileType> conv {
        { 0b1100, TileType::Horizontal },
        { 0b0011, TileType::Vertical },
        { 0b1010, TileType::TopLeftCorner },
        { 0b0101, TileType::BotRightCorner },
        { 0b1001, TileType::BotLeftCorner },
        { 0b0110, TileType::TopRightCorner },
    };
public:
    std::vector<std::vector<TileType>> map;
    int64_t width, height;
    int64_t obstruction = 0;

    DECLARE_DAY(2026, 9);

    uint64_t getPrintTime(
        const decltype(map)& map,
        uint64_t x,
        uint64_t y
    ) {
        uint64_t base = 1 + x * 1000 + y;

        switch (map.at(y).at(x)) {
        case TileType::Vertical:
            return base * 2;
        case TileType::Horizontal:
            return base * 3;
        case TileType::BotRightCorner:
            return base * 5;
        case TileType::BotLeftCorner:
            return base * 7;
        case TileType::TopRightCorner:
            return base * 11;
        case TileType::TopLeftCorner:
            return base * 13;
        default:
            return 0;
        }
    }

    /**
     * \param a             The tile on the left or top
     * \param b             The tile on the right or bottom
     */
    bool connects(
        TileType a,
        TileType b,
        bool isVertical,
        bool ignoreDamaged = false
    ) {
        // never connects to anything
        if (
            a == TileType::Obstruction || b == TileType::Obstruction
            || (
                ignoreDamaged && (a == TileType::Damaged || b == TileType::Damaged)
            )
        ) {
            return false;
        }
        auto& set = isVertical ? connectsVertical : connectsHorizontal;
        return set.at(a).contains(b);
    }

    bool legalInsertion(
        const decltype(map)& map,
        TileType type,
        int64_t x, int64_t y
    ) {
        auto top = value(map, x, y - 1);
        auto bot = value(map, x, y + 1);
        auto left = value(map, x - 1, y);
        auto right = value(map, x + 1, y);

        if (type == TileType::Horizontal) {
            return
                connects(left, type, false)
                && connects(type, right, false)
                && !expectsTileBot.contains(top)
                && !expectsTileTop.contains(bot);
        } else if (type == TileType::Vertical) {
            return
                connects(top, type, true)
                && connects(type, bot, true)
                && !expectsTileLeft.contains(right)
                && !expectsTileRight.contains(left);
        } else if (type == TileType::TopLeftCorner) {
            return
                connects(top, type, true)
                && connects(left, type, false)
                && !expectsTileTop.contains(bot)
                && !expectsTileLeft.contains(right);
        } else if (type == TileType::BotLeftCorner) {
            return
                connects(type, bot, true)
                && connects(left, type, false)
                && !expectsTileBot.contains(top)
                && !expectsTileLeft.contains(right);
        } else if (type == TileType::TopRightCorner) {
            return
                connects(top, type, true)
                && connects(type, right, false)
                && !expectsTileTop.contains(bot)
                && !expectsTileRight.contains(left);
        } else if (type == TileType::BotRightCorner) {
            return
                connects(type, bot, true)
                && connects(type, right, false)
                && !expectsTileBot.contains(top)
                && !expectsTileRight.contains(left);
        }

        std::unreachable();
    }

    TileType value(
        const decltype(map)& map,
        int64_t x, int64_t y
    ) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return TileType::Obstruction;
        }
        return map.at(y).at(x);
    }

    /**
     * Returns which tiles are legal in this position. Returns std::nullopt if there's more than one possible tile, or
     * if there is a tile at this position already.
     */
    std::optional<TileType> resolveLegalTiles(
        decltype(map)& map,
        int64_t x, int64_t y
    ) {
        // auto x = (int64_t) rx;
        // auto y = (int64_t) ry;
        // std::vector<common::Vec2> adjacent {
        //     { x + 1, y },
        //     { x - 1, y },
        //     { x, y + 1 },
        //     { x, y - 1 },
        // };
        if (map.at(y).at(x) != TileType::Damaged) {
            return std::nullopt;
        }

        bool connectsLeft = connects(value(map, x - 1, y), value(map, x, y), false);
        bool connectsRight = connects(value(map, x, y), value(map, x + 1, y), false);
        bool connectsTop = connects(value(map, x, y - 1), value(map, x, y), true);
        bool connectsBot = connects(value(map, x, y), value(map, x, y + 1), true);

        // std::println("x/y={},{}, mask {},{},{},{}", x, y, connectsLeft, connectsRight, connectsTop, connectsBot);

        int mask = 0;
        mask |= ((int) connectsLeft) << 3;
        mask |= ((int) connectsRight) << 2;
        mask |= ((int) connectsTop) << 1;
        mask |= ((int) connectsBot) << 0;
        
        auto it = conv.find(mask);
        if (it != conv.end()) {
            return it->second;
        }

        auto left = value(map, x - 1, y);
        auto right = value(map, x + 1, y);
        auto top = value(map, x, y - 1);
        auto bot = value(map, x, y + 1);
        auto leftExpectsTile = expectsTileRight.contains(left);
        auto rightExpectsTile = expectsTileLeft.contains(right);
        auto topExpectsTile = expectsTileBot.contains(top);
        auto botExpectsTile = expectsTileTop.contains(bot);
        mask = 0;

        mask |= ((int) leftExpectsTile) << 3;
        mask |= ((int) rightExpectsTile) << 2;
        mask |= ((int) topExpectsTile) << 1;
        mask |= ((int) botExpectsTile) << 0;
        // std::println("\tstrong mask {},{},{},{}", leftExpectsTile, rightExpectsTile, topExpectsTile, botExpectsTile);
        
        it = conv.find(mask);
        if (it != conv.end()) {
            return it->second;
        }
        

        return std::nullopt;
    }

    void print(const decltype(map)& map) {
        for (const auto& row : map) {
            for (const auto& tile : row) {
                switch (tile) {
                case TileType::Obstruction:
                    std::print("#");
                    break;
                case TileType::Damaged:
                    std::print(".");
                    break;
                case TileType::Vertical:
                    std::print("|");
                    break;
                case TileType::Horizontal:
                    std::print("-");
                    break;
                case TileType::BotRightCorner:
                    std::print("F");
                    break;
                case TileType::BotLeftCorner:
                    std::print("7");
                    break;
                case TileType::TopRightCorner:
                    std::print("L");
                    break;
                case TileType::TopLeftCorner:
                    std::print("J");
                    break;
                }
            }
            std::println();
        }
    }

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

    uint64_t score(const decltype(map)& map) {
        uint64_t out = 0;
        for (int64_t y = 0; y < height; ++y) {
            for (int64_t x = 0; x < width; ++x) {
                out += getPrintTime(map, x, y);
            }
        }
        return out;
    }


    bool dfs(
        const decltype(map)& map,
        std::unordered_set<common::Vec2, common::Vec2::Hash> visited,
        common::Vec2 next
    ) {
        const static std::vector<TileType> nextTile {
            TileType::BotRightCorner,
            TileType::BotLeftCorner,
            TileType::TopRightCorner,
            TileType::TopLeftCorner,
            TileType::Vertical,
            TileType::Horizontal,
        };
        if (map.at(next.y).at(next.x) != TileType::Damaged) {
            while (map.at(next.y).at(next.x) != TileType::Damaged) {
                // std::println("Currently at {},{} ({})", next.x, next.y, static_cast<int>(map.at(next.y).at(next.x)));
                // for (auto& v : visited) {
                //     std::println("\tvisited {},{}", v.x, v.y);
                // }
                // every tile has two possible legal moves, which is fairly easy to identify


                if (next == common::Vec2 { 0, 1 }) {
                    // We (may) have reached the end
                    if (
                        (int64_t) visited.size() + 1 != width * height - obstruction
                    ) {
                        return false;
                    }

                    this->map = map;
                    return true;
                }

                if (
                    connects(value(map, next.x, next.y), value(map, next.x + 1, next.y), false)
                    && !visited.contains({ next.x + 1, next.y })
                ) {
                    visited.insert(next);
                    next = { next.x + 1, next.y };
                    continue;
                }
                if (
                    connects(value(map, next.x - 1, next.y), value(map, next.x, next.y), false)
                    && !visited.contains({ next.x - 1, next.y })
                ) {
                    visited.insert(next);
                    next = { next.x - 1, next.y };
                    continue;
                }

                if (
                    connects(value(map, next.x, next.y), value(map, next.x, next.y + 1), true)
                    && !visited.contains({ next.x, next.y + 1 })
                ) {
                    visited.insert(next);
                    next = { next.x, next.y + 1 };
                    continue;
                }
                if (
                    connects(value(map, next.x, next.y - 1), value(map, next.x, next.y), true)
                    && !visited.contains({ next.x, next.y - 1 })
                ) {
                    visited.insert(next);
                    next = { next.x, next.y - 1 };
                    continue;
                }

                // print(map);

                // std::println("Unreachable coords at {},{}", next.x, next.y);
                // std::unreachable();
                // Probably a cycle
                return false;
            }
        }
        visited.insert(next);

        // std::println("At damaged at {},{}", next.x, next.y);

        assert(map.at(next.y).at(next.x) == TileType::Damaged);

        for (const auto& tile : nextTile) {
            if (!legalInsertion(map, tile, next.x, next.y)) {
                // std::println(
                //     "{} is not legal", static_cast<int>(tile)
                // );
                continue;
            }
            auto newMap = map;
            newMap.at(next.y).at(next.x) = tile;

            // print(newMap);
            // std::this_thread::sleep_for(std::chrono::seconds(1));
            
            if (
                connects(value(newMap, next.x, next.y), value(newMap, next.x + 1, next.y), false)
                && !visited.contains({ next.x + 1, next.y })
            ) {
                auto result = dfs(newMap, visited, { next.x + 1, next.y });

                if (result) {
                    return true;
                }
            }
            if (
                connects(value(newMap, next.x - 1, next.y), value(newMap, next.x, next.y), false)
                && !visited.contains({ next.x - 1, next.y })
            ) {
                auto result = dfs(newMap, visited, { next.x - 1, next.y });

                if (result) {
                    return true;
                }
            }
            if (
                connects(value(newMap, next.x, next.y - 1), value(newMap, next.x, next.y), true)
                && !visited.contains({ next.x, next.y - 1 })
            ) {
                auto result = dfs(newMap, visited, { next.x, next.y - 1 });

                if (result) {
                    return true;
                }
            }

            if (
                connects(value(newMap, next.x, next.y), value(newMap, next.x, next.y + 1), true)
                && !visited.contains({ next.x, next.y + 1 })
            ) {
                auto result = dfs(newMap, visited, { next.x, next.y + 1 });

                if (result) {
                    return true;
                }
            }
        }

        return false;
    }
};

}
