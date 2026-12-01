#include <iostream>
#include <print>
#include <sstream>
#include <string>
#include <vector>

#include "aoc/solution.hpp"

namespace aoc::y2025::d12 {

struct Region {
    long long width = 0;
    long long height = 0;
    std::vector<long long> counts;

    [[nodiscard]] auto area() const -> long long { return width * height; }

    [[nodiscard]] auto fitsHeuristic() const -> bool {
        long long needed = 0;
        for (const auto c : counts) needed += c * 9;
        return area() >= needed;
    }
};

[[nodiscard]] inline auto parseRegions(const std::vector<std::string>& input)
    -> std::vector<Region> {
    std::vector<Region> regions;
    for (const auto& line : input) {
        if (!line.contains('x')) continue;

        std::istringstream iss(line);
        std::string dims;
        iss >> dims;
        if (!dims.empty() && dims.back() == ':') dims.pop_back();

        Region r;
        const auto xPos = dims.find('x');
        r.width = std::stoll(dims.substr(0, xPos));
        r.height = std::stoll(dims.substr(xPos + 1));

        long long count;
        while (iss >> count) r.counts.push_back(count);
        regions.push_back(std::move(r));
    }
    return regions;
}

[[nodiscard]] inline auto part1(const std::vector<std::string>& input)
    -> long long {
    long long valid = 0;
    for (const auto& region : parseRegions(input)) {
        if (region.fitsHeuristic()) ++valid;
    }
    return valid;
}

AOC_REGISTER(2025, 12, 1, [](const aoc::Input& in) { return part1(in.lines); })

}  // namespace aoc::y2025::d12
