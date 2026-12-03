#include "Day1.hpp"

#include "common/loader/Loader.hpp"
#include <limits>

namespace aoc2026 {

void Day1::parse() {
    items = common::Loader::loadIntVector<uint64_t>(
        this->path
    );
}
common::Output Day1::part1() {
    std::vector<uint64_t> numbers;

    // All the numbers are <1000
    numbers.resize(1000);
    
    for (auto num : items) {
        ++numbers.at(num);
    }

    std::vector<std::pair<uint64_t, uint64_t>> top = {
        {0, 0},
        {0, 0},
        {0, 0},
    };

    for (size_t i = 0; i < numbers.size(); ++i) {
        auto uses = numbers.at(i);
        if (uses == 0) {
            continue;
        }

        for (size_t offset = 0; offset < top.size(); ++offset) {
            auto [_, count] = top.at(offset);
            if (uses > count) {
                top.insert(top.begin() + offset, {i, uses });
                top.pop_back();
                break;
            }
        }
    }

    return top.at(0).first * top.at(1).first * top.at(2).first;
}
common::Output Day1::part2() {
    std::vector<uint64_t> numbers;

    // All the numbers are <1000
    numbers.resize(1000);
    
    for (auto num : items) {
        ++numbers.at(num);
    }

    std::vector<std::pair<uint64_t, uint64_t>> top = {
        {0, std::numeric_limits<uint64_t>::max()},
        {0, std::numeric_limits<uint64_t>::max()},
        {0, std::numeric_limits<uint64_t>::max()},
    };

    for (size_t i = 0; i < numbers.size(); ++i) {
        auto uses = numbers.at(i);
        if (uses == 0) {
            continue;
        }

        for (size_t offset = 0; offset < top.size(); ++offset) {
            auto [_, count] = top.at(offset);
            if (uses < count) {
                top.insert(top.begin() + offset, {i, uses });
                top.pop_back();
                break;
            }
        }
    }

    return top.at(0).first * top.at(1).first * top.at(2).first;
}

}
