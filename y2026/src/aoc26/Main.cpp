#include "aoc26/days/Day1.hpp"
#include "aoc26/days/Day2.hpp"
#include "aoc26/days/Day3.hpp"

#include <memory>
#include <common/Runner.hpp>

int main(int argc, const char* argv[]) {
    using namespace aoc2026;
    common::Runner::run(argc, argv, 2026, {
        std::make_shared<Day1>(),
        std::make_shared<Day2>(),
        std::make_shared<Day3>(),
    });
}
