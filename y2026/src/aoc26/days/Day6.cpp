#include "Day6.hpp"
#include "common/loader/Loader.hpp"
#include "common/math/Vec.hpp"
#include <cassert>
#include <stdexcept>
#include <queue>
#include <print>

namespace aoc2026 {

void Day6::parse() {

    auto lines = common::Loader::getRawLinesForProcessing(path);

    for (auto& line : lines) {
        std::stringstream ss;
        ss << line;
        size_t id;
        ss >> id;
        assert(ss.peek() == '-');
        ss.ignore();

        std::unordered_set<size_t> connections;
        size_t next;
        while (ss && ss.peek() != '\n') {
            ss >> next;
            connections.insert(next);
            if (ss.peek() == ',') {
                ss.ignore();
            }
        }

        nodes[id] = {
            std::move(connections)
        };
    }

    // Make the links bidirectional
    for (auto& [id, node] : nodes) {
        for (auto conn : node.connections) {
            auto& targetNode = nodes[conn];
            targetNode.connections.insert(id);
        }
    }
}

common::Output Day6::part1() {
    std::unordered_set<size_t> corners;
    // Identify the corners of the grid
    for (auto& [id, conns] : nodes) {
        if (conns.connections.size() == 2) {
            corners.insert(id);
        }
    }

    std::unordered_map<size_t, size_t> distances;

    std::queue<std::pair<size_t, size_t>> next;

    for (auto corner : corners) {
        next.push({ corner, 0 });
    }

    while (next.size()) {
        auto [id, currDist] = next.front();
        next.pop();
        auto& node = nodes.at(id);

        ++currDist;
        for (auto conn : node.connections) {
            auto it = distances.find(conn);

            if (it == distances.end() || it->second > currDist) {
                next.push({ conn, currDist });
                distances[conn] = currDist;
            }
        }
    }

    auto [node, manhattenDistanceToCenter] = *std::max_element(
        distances.begin(),
        distances.end(),
        [](const auto& a, const auto& b) -> bool {
            return a.second < b.second;
        }
    );

    return node;
}

common::Output Day6::part2() {
    std::unordered_map<size_t, common::Vec2> knownPoints = {
        {1, { 47, 30 }},
        {2, { 29, 59 }},
        {3, { 56, 35 }},
    };

    std::queue<size_t> search;

    for (const auto& [node, _] : this->nodes) {
        if (node != 1 && node != 2 && node != 3) {
            search.push(node);
        }
        // Always push 2026 so 2026 is always checked
        search.push(2026);
    }

    // I don't think we need to do all of this, pretty sure 4 points is enough to resolev it, but whatever
    do {
        auto findNode = search.front();
        search.pop();

        std::unordered_map<size_t, int64_t> distanceFromKnownPoint;

        for (const auto& [start, _] : knownPoints) {
            std::unordered_map<size_t, size_t> distances;

            std::queue<std::pair<size_t, size_t>> next;
            next.push({start, 0});

            while (next.size()) {
                auto [id, currDist] = next.front();
                next.pop();
                auto& node = nodes.at(id);

                ++currDist;
                for (auto conn : node.connections) {
                    auto it = distances.find(conn);

                    if (it == distances.end() || it->second > currDist) {
                        next.push({ conn, currDist });
                        distances[conn] = currDist;
                    }
                }
            }
            distanceFromKnownPoint[start] = distances.at(findNode);
            // std::println("{} = {}", start, distances.at(findNode));
        }

        std::unordered_map<size_t, std::unordered_set<common::Vec2, common::Vec2::Hash>> vecs;

        for (const auto& [i, ref] : knownPoints) {
            auto r = distanceFromKnownPoint.at(i);

            auto& vec = vecs[i];

            for (int64_t x = -r; x <= r; ++x) { // NOLINT
                for (int64_t y = -r; y <= r; ++y) { // NOLINT
                    common::Vec2 point {
                        ref.x + x,
                        ref.y + y
                    };

                    if (point.manhatten(ref) == r) {
                        vec.insert(point);
                    }
                }
            }
        }

        std::vector<size_t> otherKeys;
        for (const auto& [k, _] : knownPoints) {
            if (k == 1) {
                continue;
            }
            otherKeys.push_back(k);
        }
        size_t count = 0;
        common::Vec2 possible;
        for (auto& it : vecs.at(1)) {

            for (size_t i : otherKeys) {
                if (!vecs.at(i).contains(it)) {
                    goto fail;
                }
            }
            ++count;
            possible = it;
            if (count == 2) {
                break;
            }
        fail:
        }

        if (count == 1) {
            knownPoints[findNode] = possible;
        } else {
            // Re-search the node again Later:tm:
            search.push(findNode);
        }
    } while (!knownPoints.contains(2026));
    auto point = knownPoints.at(2026);
    return std::format(
        "{},{}",
        point.x,
        point.y
    );
}

}
