#include <iostream>
#include <print>
#include <vector>

#include "aoc/solution.hpp"

namespace aoc::y2025::d04 {

const std::vector<std::vector<int>> dir = {{1, 0}, {-1, 0}, {0, 1},  {0, -1},
                                           {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

bool isValid(const int r, const int c, const std::vector<std::string>& input) {
    int count = 0;
    for (const auto& d : dir) {
        const int x = r + d[0];
        const int y = c + d[1];

        if (x < 0 || y < 0 || x >= input.size() || y >= input[0].size())
            continue;

        if (input[x][y] == '@') count++;
    }

    return count < 4;
}

int part1(const std::vector<std::string>& input) {
    int ans = 0;
    for (int i = 0; i < input.size(); i++) {
        for (int j = 0; j < input[0].size(); j++) {
            if (input[i][j] == '@' && isValid(i, j, input)) ans++;
        }
    }

    return ans;
}

int part2(std::vector<std::string>& input) {
    int ans = 0;

    while (true) {
        std::vector<std::pair<int, int>> toRemove;

        for (int i = 0; i < input.size(); i++) {
            for (int j = 0; j < input[0].size(); j++) {
                if (input[i][j] == '@' && isValid(i, j, input))
                    toRemove.emplace_back(i, j);
            }
        }

        if (toRemove.empty()) break;

        for (auto& [fst, snd] : toRemove) {
            input[fst][snd] = '.';
        }

        ans += static_cast<int>(toRemove.size());
    }

    return ans;
}

AOC_REGISTER(2025, 4, 1, [](const aoc::Input& in) { auto lines = in.lines; return part1(lines); })
AOC_REGISTER(2025, 4, 2, [](const aoc::Input& in) { auto lines = in.lines; return part2(lines); })

}  // namespace aoc::y2025::d04
