#include "Day7.hpp"
#include "common/hardmath/EqSystem.hpp"
#include "common/loader/Loader.hpp"
#include "common/math/Vec.hpp"
#include <cassert>
#include <fstream>
#include <print>
#include <queue>
#include <unordered_set>

namespace aoc2026 {

void Day7::parse() {
    std::ifstream f(path);
    common::Loader::assertStream(f, path);

    std::string word;
    while (f) {
        std::string id;
        if (!(f >> id)) {
            break;
        }

        f >> word;
        assert(word == "is");
        size_t offset = f.tellg();
        f >> word;
        if (word.at(0) == 'a') {
            assert(word == "at");
            // exact point
            int64_t x, y;
            f >> x;
            assert(f.peek() == ',');
            f.ignore();
            f >> y;

            points.insert({
                    id,
                    {
                        .type = PointType::Exact,
                        .locationOrOffset = common::Vec2 { x, y }
                    }
                }
            );
        } else if (word.at(0) == 'b') {
            assert(word == "between");
            std::string pointA, pointB;
            f >> pointA >> word >> pointB;
            assert(word == "and");

            points.insert({
                    id,
                    {
                        .type = PointType::Between,
                        .pointA = pointA,
                        .pointB = pointB
                    }
                }
            );
        } else {
            // offset; revert first
            f.seekg(offset);
            int64_t x, y;
            f >> x;
            assert(f.peek() == ',');
            f.ignore();
            f >> y;
            f >> word;
            assert(word == "from");
            f >> word;

            points.insert({
                    id,
                    {
                        .type = PointType::Relative,
                        .locationOrOffset = common::Vec2 { x, y },
                        .pointA = word,
                    }
                }
            );
        }
        assert(f.peek() == '\n');
    }
}

void Day7::recursePoints(
    const std::string& curr,
    std::unordered_map<std::string, common::Vec2>& coords
) {
    if (coords.contains(curr)) {
        return;
    }
    auto currPointIt = points.find(curr);
    auto [_, currPoint] = *currPointIt;

    switch (currPoint.type) {
    case PointType::Exact:
        coords[curr] = currPoint.locationOrOffset;
        break;
    case PointType::Relative: {
        if (!coords.contains(*currPoint.pointA)) {
            recursePoints(*currPoint.pointA, coords);
        }
        auto v = coords.at(*currPoint.pointA) + currPoint.locationOrOffset;
        coords[curr] = v;
    } break;
    case PointType::Between: {
        if (!coords.contains(*currPoint.pointA)) {
            recursePoints(*currPoint.pointA, coords);
        }
        if (!coords.contains(*currPoint.pointB)) {
            recursePoints(*currPoint.pointB, coords);
        }

        auto diff = coords.at(*currPoint.pointB) - coords.at(*currPoint.pointA);
        diff = diff / 2;

        coords[curr] = coords.at(*currPoint.pointA) + diff;
    } break;
    }
    // std::cout << curr << " at " << coords.at(curr) << std::endl;
}

common::Output Day7::part1() {
    std::unordered_map<std::string, common::Vec2> coords;
    recursePoints("SHOVEL", coords);

    common::Vec2 point = coords.at("SHOVEL");
    return std::format(
        "{},{}",
        point.x, point.y
    );
}

common::Output Day7::part2() {
    constexpr bool enableShovelDebug = false;
    std::unordered_map<std::string, common::Vec2> coords;
    if constexpr (!enableShovelDebug) {
        recursePoints("SHOVEL", coords);
    }
    std::unordered_set<std::string> count;

    for (auto [id, node] : points) {
        if (coords.contains(id)) {
            continue;
        }
        count.insert(id);
        switch (node.type) {
        case PointType::Exact:
            // Nothing to do
            break;
        case PointType::Relative:
            count.insert(*node.pointA);
            break;
        case PointType::Between:
            count.insert(*node.pointA);
            count.insert(*node.pointB);
            break;
        }
    }

    auto activeNodes = count.size();

    common::EqSystem system(
        activeNodes,
        activeNodes + 2,
        activeNodes
    );

    std::unordered_map<std::string, size_t> matPos;
    size_t colAcc = 0, row = 0;

    for (auto& [curr, currPoint] : this->points) {
        if (coords.contains(curr)) {
            continue;
        }
        // std::println("{}", curr);
        if (!matPos.contains(curr)) {
            matPos[curr] = ++colAcc;
        }

        switch (currPoint.type) {
        case PointType::Exact:
            system(row, matPos.at(curr)) = 1;
            system(row, system.cols() - 2) = currPoint.locationOrOffset.x;
            system(row, system.cols() - 1) = currPoint.locationOrOffset.y;
            break;
        case PointType::Relative: {
            if (!matPos.contains(*currPoint.pointA)) {
                matPos[*currPoint.pointA] = ++colAcc;
            }

            // curr is [offset] from A
            // curr - A = { offset.x, offset.y }
            system(row, matPos.at(curr)) = 1;
            system(row, matPos.at(*currPoint.pointA)) = -1;
            system(row, system.cols() - 2) = currPoint.locationOrOffset.x;
            system(row, system.cols() - 1) = currPoint.locationOrOffset.y;
        } break;
        case PointType::Between: {
            if (!matPos.contains(*currPoint.pointA)) {
                matPos[*currPoint.pointA] = ++colAcc;
            }
            if (!matPos.contains(*currPoint.pointB)) {
                matPos[*currPoint.pointB] = ++colAcc;
            }

            // curr is between A and B
            // curr = (A + B) / 2
            // 2[curr] - A - B = { 0, 0 }
            system(row, matPos.at(curr)) = 2;
            system(row, matPos.at(*currPoint.pointA)) = -1;
            system(row, matPos.at(*currPoint.pointB)) = -1;
        } break;
        }

        ++row;
    }
    assert(matPos.size() == activeNodes);

    // std::cout << system << std::endl;
    system.gaussEliminate();
    // std::cout << system << std::endl;

    const auto& mat = system.getRaw();

    common::Vec2 point{-1,-1};
    for (const auto& row : mat) {
        auto x = row.at(matPos.at("X"));
        if (x != 0) {
            point = {
                row.at(system.cols() - 2) / x,
                row.at(system.cols() - 1) / x
            };
            // std::println("Found {},{}", point.x, point.y);
        }

        if constexpr (enableShovelDebug) {
            if (row.at(matPos.at("SHOVEL")) != 0) {
                common::Vec2 point = {
                    row.at(system.cols() - 2) / row.at(matPos.at("SHOVEL")),
                    row.at(system.cols() - 1) / row.at(matPos.at("SHOVEL"))
                };
                std::println("Test: Found shovel at {},{}", point.x, point.y);
            }
        }
    }
    return std::format(
        "{},{}",
        point.x,
        point.y
    );
}

}
