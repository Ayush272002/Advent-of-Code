#pragma once

#include <string>
#include <string_view>
#include <vector>

// Talks to adventofcode.com using the session cookie from cpp/.env
// (AOC_SESSION). An AOC_SESSION environment variable takes precedence.
namespace aoc::client {
    enum class SubmitResult {
        Correct,
        Incorrect,
        TooRecent,
        AlreadySolved,
        TooEarly,
        Unknown,
    };

    [[nodiscard]] auto fetchInput(int year, int day) -> std::string;

    // Answers AoC has already accepted for this day, read from the puzzle
    // page: index 0 is part 1, index 1 is part 2. Empty if nothing solved.
    [[nodiscard]] auto acceptedAnswers(int year, int day)
        -> std::vector<std::string>;

    [[nodiscard]] auto submit(int year, int day, int part,
                              std::string_view answer) -> SubmitResult;

    [[nodiscard]] auto toString(SubmitResult result) -> std::string_view;
}  // namespace aoc::client
