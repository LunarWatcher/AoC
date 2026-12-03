#pragma once

#include <unordered_set>
#include <vector>
#include <common/Day.hpp>
#include "common/math/Vec.hpp"

namespace aoc2026 {

class Day3 : public common::Day {
public:
    std::vector<common::Vec2d> vecPoints;
    std::unordered_set<common::Vec2d, common::Vec2d::Hash> points;

    DECLARE_DAY(2026, 3);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

    // Fucked in debug, not in release, and idfk why
    bool p2borked() override { return true; }
};

}
