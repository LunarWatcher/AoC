#include "Day11.hpp"
#include "common/loader/Loader.hpp"
#include <common/math/Range.hpp>
#include <cassert>
#include <limits>
#include <set>
#include <print>

namespace aoc2026 {

void Day11::parse() {
    auto lines = common::Loader::getRawLinesForProcessing(path);

    for (const auto& line : lines) {
        std::stringstream ss;
        ss << line;
        std::string word;
        ss >> word >> word;
        assert(word == "=");

        Instruction ins;
        
        assert(ss.peek() == ' ');
        ss.ignore();
        if (ss.peek() == 'a') {
            ss >> word;
            ins.op = Op::Add;
            ss >> word;
            assert(word == "+");
            ss >> ins.value;
        } else {
            ss >> ins.value;
            ins.op = Op::Subtract;
            ss >> word;
            assert(word == "-");
            ss >> word;
            assert(word == "acc");
        }

        if (ss >> word) {
            ins.cond = Condition {};
            assert(word == "if");
            ss >> word;
            assert(word == "acc");
            ss >> word;
            if (word == "<") {
                ins.cond->op = CondOp::LessThan;
            } else {
                ins.cond->op = CondOp::GreaterThan;
            }
            ss >> (ins.cond->value);
        }

        instructions.push_back(ins);
    }
}

common::Output Day11::part1() {
    int64_t acc = 2026;

    for (const auto& ins : instructions) {
        ins.apply(acc);
    }

    return acc;
}

common::Output Day11::part2() {
    // From experiments with __int128_t: given 429 + std::numeric_limits<__int128_t>::max(), the value is equally
    // small. The answer to the example is valid because there is a point after which it definitely grows forever, and
    // won't come back down assuming an int with infinite resolution
    //
    // Further, all the math is linear, so we can describe each step as a series of operations on the interval
    // [std::numeric_limits<int64_t>::min(), std::numeric_limits<int64_t>::max()]
    // This also reminds me of some other day using ranges. Very neat math
    //
    // The main complication is that the ranges are transformed, which means that N elements slowly decay to 2026, so
    // simply doing splitting like some day in 2024 probably did is not sufficient. We need to track the splits to
    // eventually track when they converge.
    // There's no range joining done, so I believe this should result in a bunch of disjoint sets that converge on the
    // same values. This was mostly trial and error once a count was needed. Have fun figuring this out the next time
    // you need to refactor, future me >:3

    std::unordered_map<common::Int64Range, size_t, common::Int64Range::hash> ranges {
        {
            { std::numeric_limits<int64_t>::min(), std::numeric_limits<int64_t>::max() }, 1
        }
    };

    for (auto& ins : instructions) {
        decltype(ranges) nextStep;
        for (const auto& data : ranges) {
            auto range = data.first;
            auto count = data.second;
            if (!ins.cond.has_value()) {
                // No condition, linear over all ranges
                ins.apply(range.left);
                ins.apply(range.right);
                range.forceIncrease();
                nextStep[range] += count;
            } else {
                // TODO: this could probably be done more elegantly, but day 9 has already put me off trying to do
                // things generally when there's an order difference (see the else statement in both differing in which
                // range is in bounds)
                auto split = ins.cond->value;
                if (ins.cond->op == CondOp::LessThan) {
                    if (range.left >= split) {
                        // Out of range
                        nextStep[range] += count;
                    } else if (range.right < split) {
                        // Whole range in range
                        ins.apply(range.left);
                        ins.apply(range.right);
                        range.forceIncrease();
                        nextStep[range] += count;
                    } else {
                        // range needs split
                        //
                        // [range.left, split - 1] (old; in range) and [split, range.right] (new)
                        auto leftRight = split - 1;
                        auto rightLeft = split;
                        common::Int64Range newRange {
                            rightLeft, range.right
                        };
                        range.right = leftRight;

                        ins.apply(range.left);
                        ins.apply(range.right);
                        range.forceIncrease();

                        nextStep[range] += count;
                        nextStep[newRange] += count;
                    }
                    continue;
                } else if (ins.cond->op == CondOp::GreaterThan) {
                    if (range.right <= split) {
                        // Out of range
                        nextStep[range] += count;
                    } else if (range.left > split) {
                        // Whole range in range
                        ins.apply(range.left);
                        ins.apply(range.right);
                        range.forceIncrease();
                        nextStep[range] += count;
                    } else {
                        // range needs split
                        //
                        // [range.left, split] (old) and [split + 1, range.right] (new; in range)
                        auto leftRight = split;
                        auto rightLeft = split + 1;
                        common::Int64Range newRange {
                            rightLeft, range.right
                        };
                        range.right = leftRight;

                        ins.apply(newRange.left);
                        ins.apply(newRange.right);
                        newRange.forceIncrease();

                        nextStep[range] += count;
                        nextStep[newRange] += count;
                    }
                }
            }
            // std::println("{}:{} -> {}:{}", left, right, ranges.at(i).left, ranges.at(i).right);
        }

        ranges = std::move(nextStep);
    }
    size_t sum = 0;

    for (auto& [range, count] : ranges) {
        // std::println("{}:{} w/count {}", range.left, range.right, count);
        if (range.includes(2026)) {
            sum += count;
        }
    }
    // std::println("{} ranges total", ranges.size());
    
    return sum;
}

}
