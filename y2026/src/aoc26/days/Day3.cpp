#include "Day3.hpp"
#include "common/loader/Loader.hpp"

namespace aoc2026 {

void Day3::parse() {
    points = common::Loader::loadMapAsPoints<common::Vec2d>(path, '#');
    std::cout << points.size() << std::endl;
}

common::Output Day3::part1() {
    uint64_t squares = 0;
    for (size_t i = 0; i < points.size() - 1; ++i) {
        auto point = points.at(i);
        std::vector<std::pair<common::Vec2d, int /* matchCount */>> edgeMatches;
        for (size_t j = i + 1; j < points.size(); ++j) {
            auto cornerPoint = points.at(j);
            if (point.y == cornerPoint.y) {
                edgeMatches.push_back({cornerPoint, 2});

            } else {
                for (auto& [refPoint, matchCount] : edgeMatches) {
                    auto len = refPoint.x - point.x;
                    if (
                        cornerPoint == common::Vec2d {
                            point.x, point.y + len
                        }
                        || cornerPoint == common::Vec2d {
                            point.x + len, point.y
                        }
                        || cornerPoint == common::Vec2d {
                            point.x + len, point.y + len
                        }
                    ) {
                        ++matchCount;
                    }
                }
            }
        }

        for (auto& [_, matchCount] : edgeMatches) {
            if (matchCount == 4) {
                ++squares;
            }
        }
    }

    return squares;
}

common::Output Day3::part2() {
    uint64_t squares = 0;
    for (size_t i = 0; i < points.size() - 1; ++i) {
        auto point = points.at(i);
        std::vector<std::pair<std::vector<common::Vec2d>, double /* len */>> possibleSquares;
        for (size_t j = i + 1; j < points.size(); ++j) {
            auto cornerPoint = points.at(j);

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
