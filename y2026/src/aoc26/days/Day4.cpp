#include "Day4.hpp"
#include "common/loader/Loader.hpp"
#include <unordered_set>
#include <utility>

namespace aoc2026 {

void Day4::parse() {
    patterns = common::Loader::getRawLinesForProcessing(path);

    for (const auto& p : patterns) {
        full += p;
    }
}

namespace {
size_t solve(const std::string& pattern) {
    for (size_t i = 1; i <= pattern.size(); ++i) {
        std::vector<char> expectedAt;
        expectedAt.reserve(pattern.size());
        for (size_t j = 0; j < pattern.size(); ++j) {
            auto partIdx = j % i;
            if (expectedAt.size() < partIdx + 1) {
                expectedAt.push_back(pattern.at(j));
            } else if (
                expectedAt.at(partIdx) == '?' && pattern.at(j) != '?'
            ) {
                expectedAt.at(partIdx) = pattern.at(j);
            }
            if (
                !(
                    expectedAt.at(partIdx) == pattern.at(j)
                    || expectedAt.at(partIdx) == '?'
                    || pattern.at(j) == '?'
                )
            ) {
                goto fail;
            }
        }

        return i;
    fail:
    }
    std::unreachable();
}
}

common::Output Day4::part1() {
    uint64_t sum = 0;

    for (const auto& pattern : patterns) {
        sum += solve(pattern);
    }

    return sum;
}

common::Output Day4::part2() {
    return solve(full);
}

}
