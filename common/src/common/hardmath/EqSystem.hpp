#pragma once


#include <cassert>
#include <cmath>
#include <cstdint>
#include <functional>
#include <ostream>
#include <unordered_map>
#include <vector>


namespace common {

template <typename T>
using NaiveMatrix = std::vector<std::vector<T>>;


struct IntermediateEquation {
    size_t variable;
    int64_t pivotMult;
    std::unordered_map<size_t, int64_t> variables;
    int64_t integerPart;

    int64_t compute(
        const std::unordered_map<size_t, int64_t>& globalFreeVariables
    ) const {
        assert(pivotMult > 0);
        int64_t out = integerPart;
        for (auto& [k, v] : variables) {
            out += globalFreeVariables.at(k)
                * v;
        }
        return (int64_t) std::round(((double) out) / ((double) pivotMult));
    }
};

class EqSystem {
private:
    NaiveMatrix<int64_t> mat;
    // TODO: doesn't really make sense to keep this around if it's merged into the matrix anyway
    std::vector<int64_t> solutions;

    std::vector<size_t> pivots;
    std::vector<size_t> freeVariables;
    const size_t variables;
    size_t pivotVariables = 0;
    bool rawMode = false;

    void sub(
        std::vector<int64_t>& lhs,
        std::vector<int64_t>& rhs
    );
    void mult(
        std::vector<int64_t>& lhs,
        int64_t val
    );
    void div(
        std::vector<int64_t>& lhs,
        int64_t val
    );

    int64_t sum(
        const std::vector<IntermediateEquation>& eq,
        const std::unordered_map<size_t, int64_t>& freeVariables
    );
public:
    [[nodiscard("You did a dumdum")]]
    EqSystem(
        size_t variables,
        const std::vector<int64_t>& solutions
    );
    [[nodiscard("You did a dumdum")]]
    EqSystem(
        size_t rows,
        size_t cols,
        size_t variables
    );

    void gaussEliminate();

    [[nodiscard]]
    int64_t& operator()(size_t row, size_t col);

    std::vector<int64_t> solveForSmallestTotalWithMinConstraints(
        int64_t min,
        const std::vector<int64_t>& maxValues,
        std::function<bool(const std::vector<int64_t>& solutions)> validate
    );

    const NaiveMatrix<int64_t>& getMat() const {
        return mat;
    }

    size_t rows() const {
        return mat.size();
    }
    size_t cols() const {
        return mat.at(0).size();
    }

    const NaiveMatrix<int64_t>& getRaw() {
        return mat;
    }
};

extern std::ostream& operator<<(std::ostream& ss, const EqSystem& system);

}
