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

namespace {

std::string solve(
    const std::string& seed,
    int64_t start,
    int64_t len
) {
    // Observation: most of the characters are trash. This looks like a log(n) problem (I think). We don't need to
    // compute the steps, we just need to trace them backwards by index, which we can do analytically
    // Generate step index:
    // N(N + 1) / 2 = start + len
    // 1/2*N^2 + 1/2N - (start + len) = 0
    // N = (-1/2) + sqrt((1/2)^2 + 4 * 1/2 * (start + len)) / (2 * 1/2)
    // this means it was taken from character N. Trace back until < len
    std::string buff = seed;

    int64_t nMax = std::ceil(
        -1.0/2.0 + std::sqrt(
            1.0 / 4.0 - 2.0 * (double) (-(start + len))
        )
    );
    // std::println("{}", nMax);
    int64_t i = 0;
    while ((int64_t) buff.size() < nMax * 2) {
        size_t substrLen = i + 1;
        auto tmp = buff.substr(i, substrLen);
        std::reverse(tmp.begin(), tmp.end());
        buff += tmp;

        ++i;
        // std::println("{}", i);
    }
    // buff = buff.substr(seed.size());
    // std::cout << buff << std::endl;
    // std::cout << buff.at(10) << std::endl;

    // start -= seed.size();
    std::stringstream out;
    for (int64_t i = start; i < start + len; ++i) {
        auto chIdx = i;
        // std::println("processing {}", chIdx);
        do {
            // iteration
            int64_t N = std::ceil(
                -1.0/2.0 + std::sqrt(
                    1.0 / 4.0 - 2.0 * (double) (-chIdx + (int64_t) seed.size())
                )
            );
            assert(N <= chIdx);
            // Start index (^ in reverse)
            auto startIdx = (N) * (N + 1) / 2 - N;
            // std::println("\tdN = {}, chIdx = {}, startIdx = {}", N, chIdx, startIdx);
            // assert(chIdx >= startIdx && chIdx <= (N * (N + 1) / 2));
            // assert(endIdx > chIdx);
            auto delta = chIdx - startIdx;
            assert(delta > 0);
            // std::println("\t{} - {}", N, delta);
            chIdx = N + N - delta;
            assert(chIdx >= 0);
        } while (chIdx >= (int64_t) buff.size());
        chIdx += seed.size();
        chIdx -= 1;

        out << buff.at(chIdx);
        // std::cout << "push " << buff.at(chIdx) << "for final index " << chIdx << std::endl;
    }
    return out.str();


    // size_t N = std::round(
    //     -1.0/2.0 + std::sqrt(
    //         1.0 / 4.0 + 2.0 * (double) (start + len)
    //     )
    // ) + 1;
    // size_t N_min = std::round(
    //     -1.0/2.0 + std::sqrt(
    //         1.0 / 4.0 + 2.0 * (double) (start)
    //     )
    // ) + 1;
    // size_t delta = start - (N_min * (N_min + 1) / 2 - N_min + 1); 
    // std::println("Delta: {}", delta);
    // std::println("start = {}", start);
    // std::println("n_min = {}, n = {}", N_min, N);
    // std::string buff = seed;
    // size_t i = 0;
    // while (buff.size() < N + N) {
    //     auto tmp = buff.substr(i, i + 1);
    //     std::reverse(tmp.begin(), tmp.end());
    //     buff += tmp;

    //     ++i;
    // }

    // std::string nBlocks;
    // for (size_t i = N_min - 1; i <= N - 1; ++i) {
    //     auto sub = buff.substr(i - 1, i);
    //     std::reverse(sub.begin(), sub.end());
    //     nBlocks += sub;
    // }

    // auto result = nBlocks.substr( delta - seed.size(), len);
    // result = nBlocks.substr(0);

    // return result;
}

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
        seed,
        start,
        len
    );
}

common::Output Day8::part2() {
    int64_t start = this->start + 100000000000000ll;
    return solve(
        seed,
        start,
        len
    );
}

}
