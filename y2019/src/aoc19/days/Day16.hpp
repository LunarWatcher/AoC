#pragma once

#include <common/Day.hpp>
#include <cstdint>
#include <vector>
#include <sstream>

namespace aoc2019 {

class Day16 : public common::Day {
private:
    int64_t getRangeAsNumber(const std::vector<int64_t>& buff, size_t start = 0, size_t prefix = 8) {
        std::stringstream ss;
        for (size_t i = start; i < start + prefix; ++i) {
            ss << buff.at(i);
        }
        uint64_t out;
        ss >> out;
        return out;
    }

    int64_t getPattern(int64_t addNumber, int64_t outputNumberIdx) {
        static std::vector<int64_t> basePattern = { 0, 1, 0, -1 };
        // TODO: I'm not entirely sure why this works. This is imported from my previous attempt at solving 2019, and
        // had no notes on why it worked.
        int ptr = (addNumber + 1) / (outputNumberIdx + 1);
        return basePattern.at(ptr % 4);
    }
public:
    std::vector<int64_t> number;

    DECLARE_DAY(2019, 16);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
