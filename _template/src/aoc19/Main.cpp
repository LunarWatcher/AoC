#include "aoc19/days/Day1.hpp"
// ADD_INCLUDE

#include <memory>
#include <common/Runner.hpp>

int main(int argc, const char* argv[]) {
    using namespace aoc2019;
    common::Runner::run(argc, argv, 2019, {
        std::make_shared<Day1>(),
        // ADD_PTR
    });
}
