#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>

namespace common {

template <std::integral T>
struct IntRange {
    T left;
    T right;

    IntRange() : left(0), right(0) {}
    IntRange(
        T left, T right
    ) : left(left), right(right) {}

    // bool operator<(const IntRange<T>& other) const {
    //     return left < other.left && right < other.right;
    // }

    bool includes(T value) const {
        return left <= value && value <= right;
    }

    void forceIncrease() {
        if (left > right) {
            std::swap(left, right);
        }
    }

    bool operator==(const IntRange<T>& other) const {
        return left == other.left && right == other.right;
    }

    struct hash {
        size_t operator()(const IntRange& range) const {
            return (size_t(range.left) << 32) + size_t(range.right);
        }
    };
};

using Int64Range = IntRange<int64_t>;

}
