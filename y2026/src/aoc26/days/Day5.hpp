#pragma once

#include <cmath>
#include <common/Day.hpp>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>
#include <stc/StringUtil.hpp>

namespace aoc2026 {

class Day5 : public common::Day {
public:
    enum class OpType {
        Multiply,
        Divide,
        Translate,
        Append,
        AsOctal,
        Backspace,
    };
    struct Button {
        int64_t numValue;
        OpType type;
        int64_t extra = 0;
        size_t id = 0;

        void apply(int64_t& sum);

        bool operator<(const Button& other) const {
            return id < other.id;
        }
    };

    std::vector<Button> buttons;

    DECLARE_DAY(2026, 5);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;
};

}
