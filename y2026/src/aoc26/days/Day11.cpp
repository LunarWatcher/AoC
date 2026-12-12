#include "Day11.hpp"
#include "common/loader/Loader.hpp"
#include <cassert>
#include <fstream>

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
    size_t it = 0;

    std::ofstream o("data.csv");

    for (int64_t i : std::vector<int64_t>{
            429,
            429 + std::numeric_limits<int64_t>::max()
    }) {
        int64_t acc = i;

        for (const auto& ins : instructions) {
            ins.apply(acc);
        }

        o << i << "\t" << acc << std::endl;
    }
    
    return it;
}

}
