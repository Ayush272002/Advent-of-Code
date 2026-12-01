#include <iostream>
#include <string>
#include <vector>

#include "aoc/solution.hpp"

namespace aoc::y2025::d01 {

int part1(std::vector<std::string>& combinations) {
    int zeroCount = 0;

    int curr = 50;

    for (std::string& s : combinations) {
        const char dir = s[0];
        const int num = std::stoi(s.substr(1));

        const int mag = (dir == 'L') ? -num : num;

        curr = (curr + mag) % 100;
        if (curr < 0) curr += 100;

        if (curr == 0) zeroCount++;
    }

    return zeroCount;
}

int part2(std::vector<std::string>& combinations) {
    int zeroCount = 0;

    int curr = 50;

    for (std::string& s : combinations) {
        const char dir = s[0];
        const int mag = std::stoi(s.substr(1));
        const int steps = (dir == 'R') ? 1 : -1;

        int k0;

        if (dir == 'R')
            k0 = (100 - curr) % 100;
        else
            k0 = curr % 100;

        int hits = 0;
        if (k0 == 0)
            hits = mag / 100;
        else if (k0 <= mag)
            hits = 1 + (mag - k0) / 100;

        zeroCount += hits;
        curr = (curr + steps * mag) % 100;
        if (curr < 0) curr += 100;
    }

    return zeroCount;
}

AOC_REGISTER(2025, 1, 1, [](const aoc::Input& in) { auto lines = in.lines; return part1(lines); })
AOC_REGISTER(2025, 1, 2, [](const aoc::Input& in) { auto lines = in.lines; return part2(lines); })

}  // namespace aoc::y2025::d01
