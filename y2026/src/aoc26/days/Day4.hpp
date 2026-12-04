#pragma once

#include <common/Day.hpp>

namespace aoc2026 {

class Day4 : public common::Day {
public:

    DECLARE_DAY(2026, 4);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
