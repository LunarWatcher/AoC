#pragma once

#include <common/Day.hpp>
#include <vector>

namespace aoc2026 {

class Day2 : public common::Day {
public:
    std::vector<unsigned short> program;

    DECLARE_DAY(2026, 2);

    void parse() override;

    uint64_t getLength(const std::vector<unsigned short>& program);
    
    common::Output part1() override;
    common::Output part2() override;

};

}
