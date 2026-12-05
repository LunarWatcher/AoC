#include "Day5.hpp"
#include "common/loader/Loader.hpp"

#include <algorithm>
#include <print>
#include <queue>
#include <unordered_set>
#include <cassert>

namespace aoc2026 {

void Day5::parse() {
    // TODO: I think I've seen the [num] format before, might be worth standardising the parsing
    auto raw = common::Loader::getRawLinesForProcessing(path).at(0);

    std::stringstream ss;
    ss << raw;
    while (ss) {
        assert(ss.peek() == '[');

        ss.ignore();
        if (ss.peek() == '/') {
            ss.ignore();
            int64_t val;
            bool result = bool(ss >> val);
            assert(result);
            buttons.push_back({
                val,
                OpType::Divide
            });
        } else if (ss.peek() == '*') {
            ss.ignore();
            int64_t val;
            ss >> val;
            buttons.push_back({
                val,
                OpType::Multiply
            });
        } else if (ss.peek() == 'o') {
            buttons.push_back({
                1,
                OpType::AsOctal
            });
        } else if (ss.peek() == 'b') {
            buttons.push_back({
                1,
                OpType::Backspace
            });
        } else {
            int64_t a, b;
            ss >> a;
            if (ss.peek() == '-') {
                ss.ignore(); // consume -
                ss.ignore(); // consume >

                ss >> b;

                buttons.push_back({
                    a,
                    OpType::Translate,
                    b
                });
            } else {
                buttons.push_back({
                    a,
                    OpType::Append
                });
            }
        }

        char ch;
        while (ss >> ch) {
            if (ch == ']') {
                break;
            }
        }

        if (ss.peek() == ' ') {
            ss.ignore();
        } else if (ss.peek() == '\n') {
            break;
        }
    }

    size_t i = 0;
    for (auto& btn : buttons) {
        btn.id = ++i;
    }

    // for (auto& btn : buttons) {
    //     std::println(
    //         "btntype {} with val {} and extras {}",
    //         static_cast<int>(btn.type),
    //         btn.numValue,
    //         btn.extra
    //     );
    // }
}

common::Output Day5::part1() {
    std::unordered_set<int64_t> sums = {};

    for (size_t a = 0; a < buttons.size(); ++a) {
        int64_t sum = 0;
        buttons.at(a).apply(sum);
        // std::println(
        //     "Sum={} for btntype={}",
        //     sum,
        //     static_cast<int>(buttons.at(a).type)
        // );
        sums.insert(sum);
        for (size_t b = 0; b < buttons.size(); ++b) {
            int64_t sumB = sum;
            buttons.at(b).apply(sumB);
            sums.insert(sumB);
            for (size_t c = 0; c < buttons.size(); ++c) {
                int64_t finalSum = sumB;
                buttons.at(c).apply(finalSum);
                sums.insert(finalSum);
            }
        }
    }

    int64_t result = 0;
    for (auto sum : sums) {
        result += sum;
    }
    return result;
}

common::Output Day5::part2() {
    std::unordered_set<int64_t> sums = {};

    std::queue<int64_t> searchQueue;
    searchQueue.push(0);

    while (!searchQueue.empty()) {
        auto prevSum = searchQueue.front();
        searchQueue.pop();

        for (auto button : buttons) {
            auto nextSum = prevSum;
            button.apply(nextSum);

            if (sums.insert(nextSum).second == false) {
                // Not actually inserted, so the sum exists. Continuing is pointless, it's already being searched
                continue;
            }

            searchQueue.push(nextSum);
        }
    }

    int64_t result = 0;
    for (auto sum : sums) {
        result += sum;
    }
    return result;
}

void Day5::Button::apply(int64_t& sum)
{
    auto oldSum = sum;
    switch (type) {
    case OpType::Multiply: {
        sum *= numValue;
    } break;
    case OpType::Divide: {
        sum /= numValue;
    } break;
    case OpType::Translate: {
        std::string tmp = std::to_string(sum);
        stc::string::replaceAll(tmp, std::to_string(numValue), std::to_string(extra));
        sum = std::stoll(tmp);
    } break;
    case OpType::Append: {
        sum *= 10;
        sum += numValue;
        // std::println("SET {}", sum);
    } break;
    case OpType::AsOctal: {
        int64_t in = sum;
        sum = 0;
        for (size_t n = 0; in != 0; ++n) {
            auto [result, rem] = std::lldiv(in, 8ll);
            sum += rem * std::pow(10, n);
            in = result;
        }

    } break;
    case OpType::Backspace: {
        sum /= 10;
    } break;
    default:
        std::unreachable();
    }

    if (sum >= 10000) {
        sum = oldSum;
    }
}

}
