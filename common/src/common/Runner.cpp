#include "Runner.hpp"
#include <chrono>
#include <iostream>
#include <random>
#include <stc/Colour.hpp>

namespace common {

namespace {

std::string getCensorString() {
    static std::vector<std::string> censorStrings = {
        "mrrp",
        "meow :3",
        "owo",
        "uwu",
        "mrrrrrrrrrrrrrrrrp",
        "nyaa~",
        "woof woof :3",
        "*fox noises*",
        "awooooo",
        "rawwrr >:3",
    };
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<uint64_t> dist(0, censorStrings.size() - 1);

    return censorStrings.at(dist(gen));
}

}

double Runner::runPart(
    int day,
    bool partB,
    double parseTime,
    bool borked,
    bool censor,
    const std::function<common::Output()>& runner
) {
    auto start = Clock::now();
    auto result = runner();
    auto end = Clock::now();

    auto partTime = std::chrono::duration<double, std::milli>(end - start)
        .count();


    std::visit(
        [&](const auto& val) {
            std::cerr
                << "Day " << std::format("{:>2}", day) << ", part " << (partB ? "B" : "A")
                << " ("
                << GetColourFor{parseTime}
                << std::format(
                    "{:<17}",
                    std::format("{:.15}ms", parseTime)
                )
                << stc::colour::reset
                << " + "
                << GetColourFor{partTime}
                << stc::colour::use<stc::colour::Typography::BOLD>
                << std::format(
                    "{:<17}",
                    std::format("{:.15}ms", partTime)
                )
                << stc::colour::reset
                << "): ";

            if (borked) {
                std::cerr << stc::colour::use<stc::colour::Typography::BOLD>
                          << stc::colour::fg<stc::colour::FourBitColour::RED>
                          << "[!!BORKED!!] "
                          << stc::colour::reset;
            }

            if (censor) {
                std::cerr << getCensorString()
                          << std::endl;
            } else {
                std::cerr << val
                          << std::endl;
            }
        }, result);

    return partTime;
}

std::ostream& Runner::operator<<(std::ostream& ss, const CombinedPartTimes& v) {
    return ss
        << "       Total "
        << v.identifier << ": "
        << std::format(
            "{:<17}",
            std::format("{:.15}ms", v.parseTimes)
        )
        << " + "
        << std::format(
            "{:<17}",
            std::format("{:.15}ms", v.partTimes)
        )
        << " = "
        << std::format(
            "{:<17}",
            std::format("{:.15}ms", v.total())
        )
        << std::endl;
}

void Runner::run(
    int argc,
    const char* argv[],
    int year,
    const DayList& implementedDays
) {
    std::vector<std::string> args {
        argv + 1, argv + argc
    };

    std::cerr
        << stc::colour::use<stc::colour::Typography::BOLD>
        // Total width: 16 (up to first paren) + 17 (first col) + 3 (" + ")
        // + 17 (second col) + 3 ("): ") + 17 (reserved by the totals col; agian 15 + 2)
        // = 73
        << std::format("{:^73}", "Advent of Code - " + std::to_string(year))
        << "\n"
        << std::format("{:=^73}", "")
        << "\n\n"
        // 16: the length of the "Day xx, part A ("
        << std::format("{:>16}", "")
        // 17: 15 (max num width) + 2 ("ms")
        << std::format("{:<17}", "Parse") << " + "
        << std::format("{:<17}", "Part")
        << stc::colour::reset
        << std::endl;

    CombinedPartTimes partA { 'A', 0, 0 }, partB { 'B', 0, 0 };

    bool censor = false;
    if (std::find(args.begin(), args.end(), std::string("--censor")) != args.end()) {
        censor = true;
    }

    for (auto& day : implementedDays) {
        
        auto start = Clock::now();
        day->parse();
        auto end = Clock::now();
        auto parseTime = std::chrono::duration<double, std::milli>(
            end - start
        )
            .count();

        partA.parseTimes += parseTime;
        partB.parseTimes += parseTime;
        partA.partTimes += runPart(day->day(), false, parseTime, day->p1borked(), censor, [&]() {
            return day->part1();
        });

        partB.partTimes += runPart(day->day(), true, parseTime, day->p2borked(), censor, [&]() {
            return day->part2();
        });
    }

    std::cerr
        << "\n"
        << partA
        << partB;
}

}
