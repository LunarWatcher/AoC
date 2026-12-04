#pragma once

#include <common/Day.hpp>

namespace aoc2019 {

class Day16 : public common::Day {
public:

    DECLARE_DAY(2019, 16);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
