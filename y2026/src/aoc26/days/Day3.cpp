#include "Day3.hpp"
#include "common/loader/Loader.hpp"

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
    for (size_t i = 0; i < vecPoints.size() - 1; ++i) {
        auto point = vecPoints.at(i);
        std::vector<std::pair<std::vector<common::Vec2d>, double /* len */>> possibleSquares;
        for (size_t j = i + 1; j < vecPoints.size(); ++j) {
            auto cornerPoint = vecPoints.at(j);

            for (auto& [arr, len] : possibleSquares) {
                if (arr.size() == 4) {
                    continue;
                }
                bool hasLegalLength = true;

                int hypCount = 0;
                for (const auto& it : arr) {
                    if (
                        it.euclidiean(cornerPoint) != len
                    )  {
                        if (hypCount < 2 && std::abs(
                            it.euclidiean(cornerPoint) - std::sqrt(2.0 * len * len)
                            ) < std::numeric_limits<float>::epsilon()) {
                            ++hypCount;
                            continue;
                        }
                        hasLegalLength = false;
                        break;
                    }
                }

                if (!hasLegalLength) {
                    continue;
                }

                auto copy = arr;
                copy.push_back(cornerPoint);

                possibleSquares.push_back({
                    copy, len
                });
            }

            possibleSquares.push_back(
                {
                    { point, cornerPoint },
                    point.euclidiean(cornerPoint)
                }
            );
        }

        for (auto& [l, _] : possibleSquares) {
            if (l.size() == 4) {
                ++squares;
                // std::cout
                //     << l.at(0) << " "
                //     << l.at(1) << " "
                //     << l.at(2) << " "
                //     << l.at(3) << "\n";
            }
        }
    }

    return squares;
}

}
