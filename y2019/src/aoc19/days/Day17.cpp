#include "Day17.hpp"
#include "common/loader/Loader.hpp"

namespace aoc2019 {

void Day17::parse() {
    this->prog = {
        common::Loader::loadSingleLineIntVector<int64_t>(
            this->path
        )
    };
}

common::Output Day17::part1() {
    IntCode computer(this->prog);

    computer.runUntilHalted();
    std::cout << computer.output << std::endl;
    computer.output.clear();

    return "";
}

common::Output Day17::part2() {
    // Observations from printing in p1:
    // * The map is very much finite
    // * It has ~37 operations required to make it to the end
    //
    // We have 3 functions and 1 main function that can call those functions. Each function has less space than it
    // appears to have, because of the heavy use of ascii (ugh).
    //
    // The main function may have up to 10 function calls, because each call (except the last one obviously) must have
    // an associated comma
    // There are at least a couple loops that are identical, or at least eerily similar.
    // immediate idea: find a way to determine every required move, find recurring sequences, and shove those into the
    // functions. If my math isn't wrong, each function should only be allowed to have 5 instructions for a total of up
    // to 15 unique instructions, so it should be fairly easy to identify the right solution.
    // From what I've re-read on part 1 so far, I feel like the corner identification is a hint somehow, but this is far
    // too underbaked to take anywhere right now
    return 0;
}

}
