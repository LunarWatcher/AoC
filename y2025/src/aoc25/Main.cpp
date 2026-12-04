#include "aoc25/days/Day1.hpp"
#include "aoc25/days/Day11.hpp"
#include "aoc25/days/Day12.hpp"
#include "aoc25/days/Day2.hpp"
#include "aoc25/days/Day3.hpp"
#include "aoc25/days/Day4.hpp"
#include "aoc25/days/Day5.hpp"
#include "aoc25/days/Day6.hpp"
#include "aoc25/days/Day7.hpp"
#include "aoc25/days/Day8.hpp"
#include "aoc25/days/Day9.hpp"
#include "aoc25/days/Day10.hpp"
#include <memory>
#include <common/Runner.hpp>

int main(int argc, const char* argv[]) {
    using namespace aoc2025;
    common::Runner::run(argc, argv, 2025, {
        std::make_shared<Day1>(),
        std::make_shared<Day2>(),
        std::make_shared<Day3>(),
        std::make_shared<Day4>(),
        std::make_shared<Day5>(),
        std::make_shared<Day6>(),
        std::make_shared<Day7>(),
        std::make_shared<Day8>(),
        std::make_shared<Day9>(),
        std::make_shared<Day10>(),
        std::make_shared<Day11>(),
        std::make_shared<Day12>(),
    });
}
