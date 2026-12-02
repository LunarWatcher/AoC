#include "Day2.hpp"
#include "common/loader/Loader.hpp"
#include <utility>

namespace aoc2026 {

void Day2::parse() {
    std::string raw = common::Loader::loadString(this->path);

    program.reserve(raw.size());

    for (auto ch : raw) {
        if (ch == 'r') {
            program.push_back(0);
        } else if (ch == 'o') {
            program.push_back(1);
        } else if (ch == 'y') {
            program.push_back(2);
        } else if (ch == 'g') {
            program.push_back(3);
        } else if (ch == 'b') {
            program.push_back(4);
        } else if (ch == 'v') {
            program.push_back(5);
        } else if (ch == '\n' || ch == '\r') {
            continue;
        } else {
            std::unreachable();
        }
    }
}

uint64_t Day2::getLength(const std::vector<unsigned short>& program) {
    uint64_t position = 0;

    for (const auto offset : program) {
        auto relPosition = position % 6;
        if (offset <= relPosition) {
            // target is in next block
            position += 6 - relPosition;
        }

        position += offset - relPosition;
    }

    return position;
}

common::Output Day2::part1() {
    return getLength(program);
}

common::Output Day2::part2() {
    // much more elegant, but 22µs instead of the current 4.9µs
    // std::sort(
    //     program.begin(),
    //     program.end(),
    //     [](unsigned short a, unsigned short b) {
    //         if (a == 0 && b != 0) {
    //             return true;
    //         } else if (a != 0 && b == 0) {
    //             return false;
    //         }
    //         return a > b;
    //     }
    // );
    std::vector<unsigned short> newProgram;
    newProgram.reserve(program.size());

    std::vector<uint64_t> counts;
    counts.resize(6);

    for (auto offset : program) {
        ++counts.at(offset);
    }

    newProgram.resize(counts.at(0), 0);
    for (size_t offset = 5; offset > 0; --offset) {
        newProgram.resize(newProgram.size() + counts.at(offset), offset);
    }
    
    return getLength(newProgram);
}

}
