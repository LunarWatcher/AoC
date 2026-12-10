#pragma once

#include "common/math/Vec.hpp"
#include <common/Day.hpp>
#include <print>
#include <unordered_map>
#include <unordered_set>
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
    std::vector<std::vector<TileType>> map;
    int64_t width, height;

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
        bool ignoreDamaged = true
    ) {
        // never connects to anything
        if (
            a == TileType::Obstruction || b == TileType::Obstruction
            || (
                !ignoreDamaged && (a == TileType::Damaged || b == TileType::Damaged)
            )
        ) {
            return false;
        }
        const static std::unordered_map<TileType, std::unordered_set<TileType>> connectsVertical {
            {
                TileType::Vertical,
                {
                    TileType::BotRightCorner,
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
        const static std::unordered_map<TileType, std::unordered_set<TileType>> connectsHorizontal {
            {
                TileType::Vertical,
                {}
            },
            {
                TileType::Horizontal,
                {
                    TileType::TopLeftCorner,
                    TileType::TopRightCorner,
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
        auto& set = isVertical ? connectsVertical : connectsHorizontal;
        return set.at(a).contains(b);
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

        static std::unordered_map<int, TileType> conv {
            { 0b1100, TileType::Horizontal },
            { 0b0011, TileType::Vertical },
            { 0b1010, TileType::TopLeftCorner },
            { 0b0101, TileType::BotRightCorner },
            { 0b1001, TileType::BotLeftCorner },
            { 0b0110, TileType::TopRightCorner },
        };

        int mask = 0;
        mask |= ((int) connectsLeft) << 3;
        mask |= ((int) connectsRight) << 2;
        mask |= ((int) connectsTop) << 1;
        mask |= ((int) connectsBot) << 0;
        
        auto it = conv.find(mask);
        if (it != conv.end()) {
            return it->second;
        }

        static std::unordered_set<TileType> expectsTileRight {
            TileType::Horizontal,
            TileType::BotRightCorner,
            TileType::TopRightCorner,
        };
        static std::unordered_set<TileType> expectsTileLeft {
            TileType::Horizontal,
            TileType::BotLeftCorner,
            TileType::TopLeftCorner,
        };
        static std::unordered_set<TileType> expectsTileBot {
            TileType::Vertical,
            TileType::BotLeftCorner,
            TileType::BotRightCorner,
        };
        static std::unordered_set<TileType> expectsTileTop {
            TileType::Vertical,
            TileType::TopLeftCorner,
            TileType::TopRightCorner,
        };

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

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
