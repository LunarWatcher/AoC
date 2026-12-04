#include "Day16.hpp"
#include "common/loader/Loader.hpp"

namespace aoc2019 {

void Day16::parse() {
    auto rawNums = common::Loader::getRawLinesForProcessing(path).at(0);

    for (auto ch : rawNums) {
        this->number.push_back((int64_t) (ch - '0'));
    }
}

common::Output Day16::part1() {
    auto operatingSet = this->number;
    auto operatingOutput = operatingSet;

    for (int64_t i = 0; i < 100; ++i) {
        for (int64_t i = 0; i < (int64_t) operatingSet.size(); ++i) {
            int64_t value = 0;
            for (size_t ptr = i; ptr < operatingSet.size(); ++ptr) {
                value += operatingSet.at(ptr) * getPattern(ptr, i);
            }
            operatingOutput.at(i) = (int64_t) std::abs(value) % 10;
        }

        operatingSet = operatingOutput;
    }

    return getRangeAsNumber(operatingSet);
}

common::Output Day16::part2() {
    // The pattern causes any numbers before a number to not matter. In my input, N = 650, and offset = 5979351, which
    // means we only need to consider about 600000 numbers, which is a lot more doable.
    // This only really matters for computation, we still load the entire x10k buffer into memory because it makes for
    // easier offset management. Most of the array is dead however
    // The solution could probably be optimized further by avoiding this dead initialization (that results in dead
    // copies at runtime), but for now, I'm happy with this
    auto offset = getRangeAsNumber(number, 0, 7);
    decltype(this->number) operatingSet;

    while (operatingSet.size() < number.size() * 10000) {
        operatingSet.insert(
            operatingSet.end(),
            this->number.begin(),
            this->number.end()
        );
    }

    auto operatingOutput = operatingSet;

    // int64_t minSearch = number.size() * 5000;
    // We technically don't need to care about anything below the offset, since any position only considers the number
    // at its own position
    // I have not found a way to optimize the computations after (aside using a buffer obviously)
    int64_t minSearch = offset - 1;

    std::vector<int64_t> buffer(operatingSet.size(), 0);
    for (int64_t it = 0; it < 100; ++it) {
        {
            int64_t i = minSearch;
            int64_t sum = 0;
            for (int64_t start = operatingSet.size() - 1; start >= i; --start) {
                sum += operatingSet.at(start) * getPattern(start, i);
                buffer.at(start) = sum;
            }
        }
        for (int64_t i = minSearch + 1; i < (int64_t) operatingSet.size(); ++i) {
            operatingOutput.at(i) = (int64_t) std::abs(buffer.at(i)) % 10;
        }

        operatingSet = operatingOutput;
    }

    return getRangeAsNumber(operatingSet, offset, 8);
}

}
