#pragma once

#include <common/Day.hpp>

namespace aoc2026 {

class Day8 : public common::Day {
public:
    std::string seed;
    int64_t start;
    int64_t len;

    DECLARE_DAY(2026, 8);

    std::string solve(int64_t start);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
