#pragma once

#include "common/hardmath/EqSystem.hpp"
#include "common/math/Vec.hpp"
#include <common/Day.hpp>
#include <unordered_map>

namespace aoc2026 {

class Day7 : public common::Day {
public:
    enum class PointType {
        Exact,
        Relative,
        Between
    };
    struct Declaration {
        PointType type;
        common::Vec2 locationOrOffset = {0, 0};
        std::optional<std::string> pointA = std::nullopt;
        std::optional<std::string> pointB = std::nullopt;
    };
    std::unordered_multimap<std::string, Declaration> points;

    DECLARE_DAY(2026, 7);

    void recursePoints(
        const std::string& curr,
        std::unordered_map<std::string, common::Vec2>& coords
    );

    void parse() override;
    common::Output part1() override;
    common::Output part2() override;

};

}
