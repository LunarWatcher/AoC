#include "Day4.hpp"
#include "common/loader/Loader.hpp"
#include <unordered_set>
#include <utility>
#include <print>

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
        // std::cout << i << std::endl;
        // Iterate through offsets
        for (size_t partIdx = 0; partIdx < i; ++partIdx) {
            char expected = pattern.at(partIdx);
            for (size_t m = partIdx; m < pattern.size(); m += i) {
                if (expected == '?' && pattern.at(m) != '?') {
                    expected = pattern.at(m);
                } else if (
                    expected != pattern.at(m)
                    && pattern.at(m) != '?'
                ) {
                    goto fail;
                }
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
