#pragma once

#include <common/Day.hpp>
#include <unordered_set>
#include <unordered_map>

namespace aoc2026 {

class Day6 : public common::Day {
public:
    // TODO: inline?
    struct GridNode {
        std::unordered_set<size_t> connections;
    };

    std::unordered_map<size_t, GridNode> nodes;

    DECLARE_DAY(2026, 6);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
