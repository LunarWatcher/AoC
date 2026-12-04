#pragma once

#include <common/Day.hpp>
#include <cstdint>
#include <vector>
#include <sstream>

namespace aoc2019 {

class Day16 : public common::Day {
private:
    int64_t stringify(const std::vector<int64_t>& buff, size_t start = 0, size_t prefix = 8) {
        std::stringstream ss;
        for (size_t i = start; i < start + prefix; ++i) {
            ss << buff.at(i);
        }
        uint64_t out;
        ss >> out;
        return out;
    }

    int64_t getPattern(int64_t relPtr, int64_t row) {
        static std::vector<int64_t> basePattern = { 0, 1, 0, -1 };
        int ptr = (relPtr + 1) / (row + 1);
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
