#include "Day8.hpp"
#include "common/loader/Loader.hpp"
#include <cassert>
#include <cmath>
#include <print>

namespace aoc2026 {

void Day8::parse() {
    auto lines = common::Loader::getRawLinesForProcessing(path);
    seed = lines.at(0).substr(lines.at(0).find(':') + 2);
    start = std::stoll(lines.at(1).substr(lines.at(1).find(':') + 2));
    len = std::stoll(lines.at(2).substr(lines.at(2).find(':') + 2));
}

std::string Day8::solve(
    int64_t start
) {
    // Observation: most of the characters are trash. This looks like a log(n) problem (I think). We don't need to
    // compute the steps, we just need to trace them backwards by index, which we can do analytically
    //
    // Generate row index:
    // N(N + 1) / 2 = start + i
    // 1/2*N^2 + 1/2N - (start + i) = 0
    // N = (-1/2) + sqrt((1/2)^2 + 4 * 1/2 * (start + i)) / (2 * 1/2)
    //   \approx sqrt(2*(start + i))
    // We can disregard the sqrt(1/4) and -1/2 because it's insignificant at these scales
    // 
    // this means it was taken from the row ending at N. $-N$ to get to the start.
    // An offset relative to the row start can be derived, and used in reverse (relative to N + N) so the string flips
    // properly.
    //
    // Trace back until < len if an appropriately sized and populated container, then create the string from those chars
    //
    // Each character has to be done individually, since there's no guarantee they don't flip between different rows,
    // especially as the row count gets smaller

    std::string out;
    out.reserve(len);
    for (int64_t i = start; i < start + len; ++i) {
        auto chIdx = i;
        // std::println("processing {}", chIdx);
        do {
            chIdx -= (int64_t) seed.length();

            int64_t N = std::round(
                std::sqrt(chIdx * 2)
            );
            int64_t rawPosition = N * (N + 1) / 2 - chIdx;
            chIdx = rawPosition + N;
        } while (chIdx > (int64_t) seed.size());

        out += seed.at(chIdx - 1);
    }
    return out;
}

common::Output Day8::part1() {
    // std::string buff = seed;

    // size_t i = 0;
    // while (buff.size() < start + len + 1) {
    //     size_t substrLen = i + 1;
    //     auto tmp = buff.substr(i, substrLen);
    //     std::reverse(tmp.begin(), tmp.end());
    //     buff += tmp;

    //     ++i;
    // }

    // return buff.substr(start - 1, len);
    return solve(
        start
    );
}

common::Output Day8::part2() {
    int64_t start = this->start + 100000000000000ll;
    return solve(
        start
    );
}

}
