#include <algorithm>
#include <bit>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <numeric>
#include <print>
#include <sstream>
#include <string>
#include <vector>

#include "aoc/solution.hpp"

namespace aoc::y2025::d10 {

struct Machine {
    unsigned long long target = 0;            // [.##.] as a bitmask
    std::vector<std::vector<int>> buttons;    // (0,2) (1,3) ...
    std::vector<long long> joltages;          // {3,5,4,7}
};

[[nodiscard]] inline auto parseNumbers(const std::string& token)
    -> std::vector<int> {
    // Strip the surrounding brackets and split on commas
    std::vector<int> nums;
    std::istringstream iss(token.substr(1, token.size() - 2));
    std::string part;
    while (std::getline(iss, part, ',')) nums.push_back(std::stoi(part));
    return nums;
}

[[nodiscard]] inline auto parseMachines(const std::vector<std::string>& input)
    -> std::vector<Machine> {
    std::vector<Machine> machines;
    for (const auto& line : input) {
        std::istringstream iss(line);
        std::vector<std::string> tokens;
        std::string token;
        while (iss >> token) tokens.push_back(token);
        if (tokens.size() < 2) continue;

        Machine m;
        const std::string& lights = tokens.front();
        for (std::size_t i = 1; i + 1 < lights.size(); ++i) {
            if (lights[i] == '#') m.target |= 1ULL << (i - 1);
        }
        for (std::size_t i = 1; i + 1 < tokens.size(); ++i) {
            m.buttons.push_back(parseNumbers(tokens[i]));
        }
        for (const int j : parseNumbers(tokens.back())) m.joltages.push_back(j);

        machines.push_back(std::move(m));
    }
    return machines;
}

// Part 1: pressing a button twice cancels out, so each button is pressed 0 or
// 1 times. Try every subset and keep the smallest that produces the pattern.
[[nodiscard]] inline auto minLightPresses(const Machine& m) -> long long {
    std::vector<unsigned long long> masks;
    for (const auto& button : m.buttons) {
        unsigned long long mask = 0;
        for (const int idx : button) mask |= 1ULL << idx;
        masks.push_back(mask);
    }

    const std::size_t n = masks.size();
    int best = std::numeric_limits<int>::max();
    for (unsigned long long subset = 0; subset < (1ULL << n); ++subset) {
        const int presses = std::popcount(subset);
        if (presses >= best) continue;
        unsigned long long state = 0;
        for (std::size_t i = 0; i < n; ++i) {
            if (subset & (1ULL << i)) state ^= masks[i];
        }
        if (state == m.target) best = presses;
    }
    return best;
}

// Part 2: minimise sum(x) subject to A x = b, x >= 0 integer, where
// A[counter][button] = 1 if the button bumps that counter. This replaces the
// z3 Optimize call from the Python version with an exact solver:
//   1. Fraction-free Gaussian elimination to reduced row echelon form.
//   2. Brute-force the (few) free variables within their natural bounds,
//      deriving every pivot variable and checking integrality / sign.
class JoltageSolver {
public:
    explicit JoltageSolver(const Machine& m)
        : rows_(m.joltages.size()), cols_(m.buttons.size()) {
        matrix_.assign(rows_, std::vector<long long>(cols_ + 1, 0));
        upper_.assign(cols_, std::numeric_limits<long long>::max());

        for (std::size_t c = 0; c < cols_; ++c) {
            for (const int r : m.buttons[c]) {
                matrix_[r][c] = 1;
                // A button can't be pressed more times than any counter
                // it touches allows.
                upper_[c] = std::min(upper_[c], m.joltages[r]);
            }
        }
        for (std::size_t r = 0; r < rows_; ++r) {
            matrix_[r][cols_] = m.joltages[r];
        }
    }

    [[nodiscard]] auto solve() -> long long {
        eliminate();

        std::vector<bool> isPivot(cols_, false);
        for (const auto& [row, col] : pivots_) isPivot[col] = true;
        for (std::size_t c = 0; c < cols_; ++c) {
            if (!isPivot[c]) freeCols_.push_back(c);
        }

        values_.assign(cols_, 0);
        best_ = std::numeric_limits<long long>::max();
        search(0, 0);

        if (best_ == std::numeric_limits<long long>::max()) {
            throw std::runtime_error("No valid button combination found");
        }
        return best_;
    }

private:
    std::size_t rows_, cols_;
    std::vector<std::vector<long long>> matrix_;
    std::vector<long long> upper_;
    std::vector<std::pair<std::size_t, std::size_t>> pivots_;  // (row, col)
    std::vector<std::size_t> freeCols_;
    std::vector<long long> values_;
    long long best_ = 0;

    static void normalise(std::vector<long long>& row) {
        long long g = 0;
        for (const auto v : row) g = std::gcd(g, std::llabs(v));
        if (g > 1) {
            for (auto& v : row) v /= g;
        }
    }

    void eliminate() {
        std::size_t r = 0;
        for (std::size_t c = 0; c < cols_ && r < rows_; ++c) {
            std::size_t p = r;
            while (p < rows_ && matrix_[p][c] == 0) ++p;
            if (p == rows_) continue;
            std::swap(matrix_[r], matrix_[p]);
            if (matrix_[r][c] < 0) {
                for (auto& v : matrix_[r]) v = -v;
            }

            for (std::size_t k = 0; k < rows_; ++k) {
                if (k == r || matrix_[k][c] == 0) continue;
                const long long a = matrix_[r][c];
                const long long b = matrix_[k][c];
                for (std::size_t j = 0; j <= cols_; ++j) {
                    matrix_[k][j] = matrix_[k][j] * a - matrix_[r][j] * b;
                }
                normalise(matrix_[k]);
            }
            pivots_.emplace_back(r, c);
            ++r;
        }
    }

    // Given values for all free variables, derive the pivot variables.
    // Returns the total presses or -1 if the assignment is invalid.
    [[nodiscard]] auto evaluate() -> long long {
        long long total = 0;
        for (const auto c : freeCols_) total += values_[c];

        for (const auto& [row, col] : pivots_) {
            long long rhs = matrix_[row][cols_];
            for (const auto f : freeCols_) rhs -= matrix_[row][f] * values_[f];
            const long long coeff = matrix_[row][col];
            if (rhs % coeff != 0) return -1;
            const long long x = rhs / coeff;
            if (x < 0) return -1;
            total += x;
        }

        // Any rows below the pivots must be satisfied (0 == 0)
        for (std::size_t r = pivots_.size(); r < rows_; ++r) {
            if (matrix_[r][cols_] != 0) return -1;
        }
        return total;
    }

    void search(std::size_t idx, long long freeSum) {
        if (freeSum >= best_) return;  // pivot vars are >= 0, can't improve
        if (idx == freeCols_.size()) {
            const long long total = evaluate();
            if (total >= 0) best_ = std::min(best_, total);
            return;
        }
        const std::size_t c = freeCols_[idx];
        for (long long v = 0; v <= upper_[c]; ++v) {
            values_[c] = v;
            search(idx + 1, freeSum + v);
        }
        values_[c] = 0;
    }
};

[[nodiscard]] inline auto part1(const std::vector<std::string>& input)
    -> long long {
    long long total = 0;
    for (const auto& machine : parseMachines(input)) {
        total += minLightPresses(machine);
    }
    return total;
}

[[nodiscard]] inline auto part2(const std::vector<std::string>& input)
    -> long long {
    long long total = 0;
    for (const auto& machine : parseMachines(input)) {
        total += JoltageSolver(machine).solve();
    }
    return total;
}

AOC_REGISTER(2025, 10, 1, [](const aoc::Input& in) { return part1(in.lines); })
AOC_REGISTER(2025, 10, 2, [](const aoc::Input& in) { return part2(in.lines); })

}  // namespace aoc::y2025::d10
