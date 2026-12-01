#pragma once

#include <common/Day.hpp>
#include <vector>
#include <cstdint>

namespace aoc2026 {

class Day1 : public common::Day {
private:
    std::vector<uint64_t> items;
public:
    DECLARE_DAY(2026, 1);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
