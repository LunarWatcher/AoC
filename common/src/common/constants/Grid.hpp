#pragma once

#include "common/math/Vec.hpp"
#include <vector>

namespace common::Constants {
/**
 * This enum has values corresponding to the constants in NonHorizontal2DGridOffsets  
 */
enum class NonHorizontalMoves {
    Down = 0,
    Right = 1,
    Left = 2,
    Up = 3,
};

const inline static std::vector<NonHorizontalMoves> NonHorizontalMoveVec {
    NonHorizontalMoves::Down,
    NonHorizontalMoves::Right,
    NonHorizontalMoves::Left,
    NonHorizontalMoves::Up,
};

const inline static std::vector<common::Vec2> NonHorizontal2DGridOffsets {
    { 0, 1 },
    { 1, 0 },
    { -1, 0 },
    { 0, -1 }
};
const inline static std::vector<common::Vec2> Horizontal2DGridOffsets {
    { 0, 1 },
    { 1, 0 },
    { -1, 0 },
    { 0, -1 },
    { 1, 1 },
    { 1, -1 },
    { -1, 1 },
    { -1, -1 }
};
}
