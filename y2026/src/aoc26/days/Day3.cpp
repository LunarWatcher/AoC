#include "Day3.hpp"
#include "common/loader/Loader.hpp"
#include "common/math/Vec.hpp"

namespace aoc2026 {

void Day3::parse() {
    vecPoints = common::Loader::loadMapAsPoints<common::Vec2d>(path, '#');
    this->points.insert(
        vecPoints.begin(), vecPoints.end()
    );
}

common::Output Day3::part1() {
    uint64_t squares = 0;
    for (size_t i = 0; i < points.size() - 1; ++i) {
        auto point = vecPoints.at(i);
        for (size_t j = i + 1; j < points.size(); ++j) {
            auto cornerPoint = vecPoints.at(j);

            if (point.y != cornerPoint.y) {
                continue;
            }

            auto len = cornerPoint.x - point.x;

            if (
                points.contains({point.x, point.y + len})
                && points.contains({cornerPoint.x, point.y + len})
            ) {
                ++squares;
            }
        }
    }

    return squares;
}

common::Output Day3::part2() {
    uint64_t squares = 0;
    std::vector<std::unordered_set<common::Vec2d, common::Vec2d::Hash>> visited;
    for (size_t i = 0; i < vecPoints.size() - 1; ++i) {
        auto point = vecPoints.at(i);
        for (size_t j = i + 1; j < vecPoints.size(); ++j) {
            auto cornerPoint = vecPoints.at(j);

            common::Vec2d diff;
            if (cornerPoint.x > point.x && cornerPoint.y > point.y) {
                continue;
            }

            auto ab = cornerPoint.y > point.y ? cornerPoint - point : point - cornerPoint;
            diff = {
                ab.y,
                -ab.x
            };

            auto c = point + diff;
            auto d = cornerPoint + diff;
            std::unordered_set<common::Vec2d, common::Vec2d::Hash> vec {
                point, cornerPoint, c, d
            };
            if (
                points.contains(point + diff)
                && points.contains(cornerPoint + diff)
                && std::find(visited.begin(), visited.end(), vec) == visited.end()
            ) {
                ++squares;
                visited.push_back(vec);
            }
        }
    }

    return squares;
}

}
