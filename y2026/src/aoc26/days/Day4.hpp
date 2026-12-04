#pragma once

#include <common/Day.hpp>
#include <unordered_map>
#include <vector>
#include <string>

namespace aoc2026 {

class Day4 : public common::Day {
public:
    std::vector<std::string> patterns;
    std::string full;

    DECLARE_DAY(2026, 4);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
