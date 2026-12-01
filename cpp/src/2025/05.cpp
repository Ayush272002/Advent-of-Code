#include <algorithm>
#include <iostream>
#include <print>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "aoc/solution.hpp"

namespace aoc::y2025::d05 {

using Range = std::pair<long long, long long>;

std::pair<std::vector<Range>, std::vector<long long>> parseInput(
    std::string_view input) {
    std::istringstream ss((input.data()));
    std::string line;

    std::vector<Range> ranges;
    std::vector<long long> ids;

    while (std::getline(ss, line) && !line.empty()) {
        long long a, b;
        char dash;
        std::istringstream r(line);
        r >> a >> dash >> b;
        ranges.emplace_back(a, b);
    }

    while (std::getline(ss, line)) {
        if (!line.empty()) ids.emplace_back(std::stoll(line));
    }

    return {ranges, ids};
}

static std::vector<Range> mergeRanges(std::vector<Range>& ranges) {
    std::ranges::sort(ranges);

    std::vector<Range> merged;
    for (auto& r : ranges) {
        if (merged.empty() || r.first > merged.back().second + 1)
            merged.push_back(r);
        else
            merged.back().second = std::max(merged.back().second, r.second);
    }

    return merged;
}

static bool isFresh(long long id, const std::vector<Range>& merged) {
    int lo = 0, hi = static_cast<int>(merged.size()) - 1;

    while (lo <= hi) {
        const int mid = lo + (hi - lo) / 2;
        auto [l, r] = merged[mid];
        if (id < l)
            hi = mid - 1;
        else if (id > r)
            lo = mid + 1;
        else
            return true;
    }

    return false;
}

int part1(const std::pair<std::vector<Range>, std::vector<long long>>& input) {
    auto [ranges, ids] = input;

    const auto merged = mergeRanges(ranges);

    int count = 0;
    for (const auto& id : ids) {
        if (isFresh(id, merged)) ++count;
    }

    return count;
}

long long part2(
    const std::pair<std::vector<Range>, std::vector<long long>>& input) {
    auto [ranges, _] = input;
    auto merged = mergeRanges(ranges);
    long long total = 0;

    for (auto& [l, r] : merged) {
        total += (r - l + 1);
    }

    return total;
}

AOC_REGISTER(2025, 5, 1, [](const aoc::Input& in) { return part1(parseInput(in.raw)); })
AOC_REGISTER(2025, 5, 2, [](const aoc::Input& in) { return part2(parseInput(in.raw)); })

}  // namespace aoc::y2025::d05
