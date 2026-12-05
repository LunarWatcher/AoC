#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>
#include <stdexcept>
#include <ostream>

namespace aoc2019 {

struct Opcode4 {
    int64_t val1, val2;
    int64_t destAddr;
};


struct Program {
    std::vector<int64_t> ram;
    int64_t relativeBase = 0;

    int64_t resolveReference(
        size_t addr
    ) {
        return at(at(addr));
    }

    int64_t resolveImmediateMode(
        size_t addr
    ) {
        return ram.at(addr);
    }

    int64_t resolveRelativeMode(
        size_t addr
    ) {
        auto target = relativeBase + resolveImmediateMode(addr);
        ensureSpace(target);
        return resolveImmediateMode(
            target
        );
    }

    int64_t resolveImmRelMode(
        int64_t mode,
        size_t addr
    ) {
        if (mode == 0) {
            return resolveImmediateMode(addr);
        } else if (mode == 2) {
            return relativeBase + resolveImmediateMode(addr);
        } else {
            throw std::runtime_error("Bad girl");
        }
    }

    void ensureSpace(size_t addr) {
        if (ram.size() <= addr) {
            this->ram.resize(addr + 1);
        }
    }

    int64_t resolve(
        int64_t mode,
        size_t addr
    ) {
        if (mode == 0) {
            return resolveReference(addr);
        } else if (mode == 1) {
            return resolveImmediateMode(addr);
        } else if (mode == 2) {
            return resolveRelativeMode(addr);
        } else {
            [[unlikely]]
            throw std::runtime_error("Unrecognised mode: " + std::to_string(addr));
        }
    }

    int64_t& at(size_t addr) {
        ensureSpace(addr);
        return ram.at(addr);
    }
};

struct StdStream {
    std::vector<int64_t> data;
    std::optional<int64_t> onOverflow;
    /**
     * Read location; only used by input streams
     */
    size_t head = 0;

    int64_t next() {
        if (head >= data.size() && onOverflow.has_value()) {
            return onOverflow.value();
        }
        return data.at(head++);
    }
    void push(int64_t value) { data.push_back(value); }
    void clear() { data = {}; }
};
inline std::ostream& operator<<(std::ostream& stream, StdStream& ref) {
    for (char ch : ref.data) {
        stream << ch;
    }
    return stream;
}

class IntCode {
private:
    Opcode4 resolveOp4(
        Program& ram,
        size_t opcodeAddr
    );

    bool halted = false;

    size_t ptr = 0;
public:
    StdStream input, output;

    Program ram;

    IntCode() = default;
    IntCode(const Program& prog);

    int64_t resolveMode(int64_t rawOp, short parameterIdx);

    /**
     * Used to recode the working set. Pass an empty vector to reset workingSet to source.
     */
    void recode(
        const std::vector<std::pair<size_t, int64_t>>& modifications
    );

    int64_t run();

    int64_t runUntilHalted();

    int64_t diagnostic() {
        if (output.data.empty()) {
            throw std::runtime_error("Diagnostics requested when nothing has been output");
        }
        return output.data.back();
    }

    bool hasHalted() { return halted; }
};

}
