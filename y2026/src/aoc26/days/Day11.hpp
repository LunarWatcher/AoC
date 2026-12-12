#pragma once

#include <bits/sat_arith.h>
#include <common/Day.hpp>
#include <utility>
#include <vector>

namespace aoc2026 {

class Day11 : public common::Day {
public:
    enum class Op {
        Add,
        Subtract
    };

    enum class CondOp {
        GreaterThan,
        LessThan
    };

    struct Condition {
        int64_t value;
        CondOp op;

        bool eval(const int64_t& acc) const {
            switch (op) {
            case CondOp::GreaterThan:
                return acc > value;
            case CondOp::LessThan:
                return acc < value;
            default:
                std::unreachable();
            }
        }
    };

    struct Instruction {
        std::int64_t value;
        Op op;

        std::optional<Condition> cond;

        void apply(int64_t& acc) const {
            if (cond.has_value() && !cond->eval(acc)) {
                return;
            }

            switch (op) {
            case Op::Add:
                // acc += value;
                acc = std::saturating_add(acc, value);
                break;
            case Op::Subtract:
                // acc = value - acc;
                acc = std::saturating_sub(value, acc);
                break;
            default:
                std::unreachable();
            }
        }
    };
    std::vector<Instruction> instructions;

    DECLARE_DAY(2026, 11);

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
