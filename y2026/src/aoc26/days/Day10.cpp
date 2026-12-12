#include "Day10.hpp"
#include "common/loader/Loader.hpp"
#include <cassert>
#include <queue>
#include <unordered_map>
#include <utility>
#include <common/constants/Grid.hpp>
#include <print>

namespace aoc2026 {

void Day10::parse() {
    maps = common::Loader::loadMultiMap<TileType>(path, [](char ch) {
        switch (ch) {
        case '#':
            return TileType::Wall;
        case '.':
            return TileType::Open;
        case '@':
            return TileType::Robot;
        case 'S':
            return TileType::Shelter;
        default:
            std::unreachable();
        }
    });

    for (auto& map : maps) {
        std::vector<common::Vec2>
            mapBots,
            mapShelters;
        auto width = (int64_t) map.at(0).size();
        auto height = (int64_t) map.size();
        for (int64_t x = 0; x < width; ++x) {
            if (map.at(1).at(x) == TileType::Robot) {
                mapBots.push_back({x, 1});
            }

            if (map.at(height - 2).at(x) == TileType::Shelter) {
                mapShelters.push_back({x, height - 2});
                // std::println("{},{}", mapShelters.back().x, mapShelters.back().y);
            }
        }
        robots.push_back(mapBots);
        shelters.push_back(mapShelters);
    }
}

common::Output Day10::part1() {
    uint64_t out = 1;
    for (size_t mapIdx = 0; mapIdx < maps.size(); ++mapIdx) {
        const auto& map = maps.at(mapIdx);
        std::unordered_map<common::Vec2, size_t, common::Vec2::Hash> visited;
        for (auto start : shelters.at(mapIdx)) {
            visited[start] = 0;
            std::queue<common::Vec2> q;
            q.push(start);

            while (!q.empty()) {
                auto curr = q.front();
                q.pop();
                auto nextDist = visited.at(curr) + 1;

                for (const auto& offset : common::Constants::NonHorizontal2DGridOffsets) {
                    auto next = curr + offset;

                    if (visited.contains(next)) {
                        continue;
                    }

                    auto tile = map.at(next.y).at(next.x);

                    if (tile == TileType::Wall) {
                        continue;
                    }

                    visited[next] = nextDist;
                    visited.insert({next, nextDist});
                    q.push(next);
                }
            }
        }
        // std::println("Map {} finished with {} points visited", mapIdx, visited.size());
        int64_t sum = 0;
        for (auto robot : robots.at(mapIdx)) {
            sum += visited.at(robot);
        }
        out *= sum;

        distances.push_back(std::move(visited));
    }
    return out;
}

namespace {
using MoveOrder = std::vector<common::Constants::NonHorizontalMoves>;
struct AStarData {
    std::vector<common::Vec2> currRobotPositions;
    MoveOrder moves;
};

}

common::Output Day10::part2() {
    size_t out = 1;
    for (size_t mapIdx = 0; mapIdx < maps.size(); ++mapIdx) {
        const auto& map = maps.at(mapIdx);
        const auto& bots = this->robots.at(mapIdx);
        const auto& shelters = this->shelters.at(mapIdx);
        int64_t sum = 0;
        std::priority_queue<
            AStarData,
            std::vector<AStarData>,
            std::function<bool(const AStarData& a, const AStarData& b)>
        > q (
            [&](const auto& a, const auto& b) -> bool {
                // return dist(mapIdx, a.currRobotPositions)
                //     < dist(mapIdx, b.currRobotPositions);

                size_t maxA = 0, maxB = 0;
                for (size_t i = 0; i < a.currRobotPositions.size(); ++i) {
                    maxA = std::max(maxA, this->distances.at(mapIdx).at(a.currRobotPositions.at(i)));
                    maxB = std::max(maxB, this->distances.at(mapIdx).at(b.currRobotPositions.at(i)));
                }
                return maxA + a.moves.size() > maxB + b.moves.size();
            }
        );

        q.push({
                bots, {}
        });

        std::unordered_map<
            std::vector<common::Vec2>,
            std::vector<common::Constants::NonHorizontalMoves>,
            common::Vec2::Hash
        > knownMoves;

        knownMoves[bots] = {};
        
        while (!q.empty()) {
            // std::println("{}/{}",  q.size(), knownMoves.size());
            auto curr = q.top();
            // auto curr = q.front();
            q.pop();
            // std::println("{}/{}/{}", curr.moves.size(), q.size(), knownMoves.size());

            for (const auto& dir : common::Constants::NonHorizontalMoveVec) {
                const auto& offset = common::Constants::NonHorizontal2DGridOffsets.at(static_cast<int>(dir));

                auto newMoves = knownMoves.at(curr.currRobotPositions);
                newMoves.push_back(dir);

                auto newRobots = curr.currRobotPositions;

                // std::println("{}", newRobots.size());

                for (auto& robot : newRobots) {
                    auto newPos = robot + offset;

                    if (map.at(newPos.y).at(newPos.x) == TileType::Wall) {
                        continue;
                    }
                    robot = newPos;
                }

                if (newRobots == shelters) {
                    sum += newMoves.size();
                    // std::println("PUSH {}", sum);
                    goto done;
                }
                auto it = knownMoves.find(newRobots);
                if (it != knownMoves.end()) {
                    const auto& dist = it->second;
                    if (newMoves.size() >= dist.size()) {
                        continue;
                    }
                }
                knownMoves[newRobots] = newMoves;

                q.push({
                    newRobots, newMoves
                });
            }
            continue;
        done:
            break;
        }
        // assert(sum > 0);
        out *= sum;
    }
    return out;
}

}
