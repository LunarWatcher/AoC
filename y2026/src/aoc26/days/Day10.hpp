#pragma once

#include "common/math/Vec.hpp"
#include <common/Day.hpp>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace aoc2026 {

class Day10 : public common::Day {
public:
    enum class TileType {
        Open,
        Wall,
        Robot,
        Shelter
    };
    using Map = std::vector<std::vector<TileType>>;
    using Dist = std::unordered_map<common::Vec2, size_t, common::Vec2::Hash>;

    std::vector<Map> maps;

    std::vector<std::vector<common::Vec2>>
        robots,
        shelters;
    std::vector<Dist> distances;
    

    DECLARE_DAY(2026, 10);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

    uint64_t dist(size_t map, const std::vector<common::Vec2>& currPositions) {
        uint64_t out = 0;

        for (size_t i = 0; i < currPositions.size(); ++i) {
            out += currPositions.at(i).manhatten(this->robots.at(map).at(i));
        }

        return out;
    }

};

}
