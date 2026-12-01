#include <chrono>
#include <fstream>
#include <iostream>
#include <print>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <CLI/CLI.hpp>

#include "aoc/client.hpp"
#include "aoc/solution.hpp"

namespace {
    constexpr int DEFAULT_YEAR = 2025;

    constexpr auto SUBMIT_DELAY = std::chrono::seconds(5);

    struct Options {
        int year = DEFAULT_YEAR;
        int day = 0;
        int part = 0;  // 0 = both
        std::string inputFile;
        bool submit = false;
        bool all = false;
        bool list = false;
    };

    struct SubmitState {
        bool submittedBefore = false;
        bool stop = false;
    };

    auto readFile(const std::string& path) -> std::string {
        std::ifstream file(path);
        std::ostringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    auto formatDuration(const std::chrono::nanoseconds ns) -> std::string {
        using namespace std::chrono;
        if (ns < 1ms) return std::format("{:.1f} us", ns.count() / 1e3);
        if (ns < 1s) return std::format("{:.2f} ms", ns.count() / 1e6);
        return std::format("{:.2f} s", ns.count() / 1e9);
    }

    void listSolutions() {
        int lastYear = 0;
        int lastDay = 0;
        for (const auto& [key, fn] : aoc::Registry::instance().parts()) {
            if (key.year != lastYear) {
                std::print("{}{}:", lastYear ? "\n" : "", key.year);
                lastYear = key.year;
                lastDay = 0;
            }
            if (key.day != lastDay) {
                std::print(" {:02}", key.day);
                lastDay = key.day;
            }
        }
        std::println("");
    }

    auto daysFor(const int year) -> std::vector<int> {
        std::set<int> days;
        for (const auto& [key, fn] : aoc::Registry::instance().parts()) {
            if (key.year == year) days.insert(key.day);
        }
        return {days.begin(), days.end()};
    }

    void submitPart(const Options& opts, const int day, const int part,
                    const std::string& answer,
                    const std::vector<std::string>& accepted,
                    SubmitState& state) {
        if (std::cmp_less_equal(part, accepted.size())) {
            const std::string& known = accepted[part - 1];
            if (answer == known) {
                std::println("  accepted ✓");
            } else {
                std::println("  ✗ differs from accepted answer {}", known);
            }
            return;
        }
        if (part == 2 && accepted.empty()) {
            std::println("  skipped: part 1 is not solved yet");
            return;
        }

        if (state.submittedBefore) std::this_thread::sleep_for(SUBMIT_DELAY);
        state.submittedBefore = true;

        const auto result = aoc::client::submit(opts.year, day, part, answer);
        std::println("  submitted: {}", aoc::client::toString(result));

        if (result == aoc::client::SubmitResult::TooRecent ||
            result == aoc::client::SubmitResult::TooEarly) {
            state.stop = true;
        }
    }

    auto runDay(const Options& opts, const int day, SubmitState& state)
        -> std::chrono::nanoseconds {
        const auto& registry = aoc::Registry::instance();

        std::vector<int> parts;
        for (const int p : {1, 2}) {
            if ((opts.part == 0 || opts.part == p) &&
                registry.find({opts.year, day, p})) {
                parts.push_back(p);
            }
        }
        if (parts.empty()) {
            throw std::runtime_error(std::format(
                "No solution for {} day {}{}", opts.year, day,
                opts.part ? std::format(" part {}", opts.part) : ""));
        }

        const aoc::Input input = aoc::Input::fromRaw(
            opts.inputFile.empty() ? aoc::client::fetchInput(opts.year, day)
                                   : readFile(opts.inputFile));
        const std::vector<std::string> accepted =
            opts.submit ? aoc::client::acceptedAnswers(opts.year, day)
                        : std::vector<std::string>{};

        std::println("--- {} day {:02} ---", opts.year, day);
        std::chrono::nanoseconds total{0};
        for (const int p : parts) {
            const auto start = std::chrono::steady_clock::now();
            const std::string answer =
                (*registry.find({opts.year, day, p}))(input);
            const auto elapsed = std::chrono::steady_clock::now() - start;
            total += elapsed;

            std::println("Part {}: {}  ({})", p, answer,
                         formatDuration(elapsed));

            if (opts.submit && !state.stop) {
                submitPart(opts, day, p, answer, accepted, state);
            }
        }
        return total;
    }
}  // namespace

int main(const int argc, char** argv) {
    CLI::App cli{"Run Advent of Code solutions.", "aoc"};
    Options opts;

    auto* dayOpt = cli.add_option("-d,--day", opts.day, "Day to run (1-25).")
                       ->check(CLI::Range(1, 25));
    auto* allFlag =
        cli.add_flag("-a,--all", opts.all, "Run every solved day of the year.");
    cli.add_option("-y,--year", opts.year, "Event year.")
        ->capture_default_str();
    cli.add_option("-p,--part", opts.part, "Only run this part (1 or 2).")
        ->check(CLI::IsMember({1, 2}));
    auto* inputOpt =
        cli.add_option("-i,--input", opts.inputFile,
                       "Use a local file instead of fetching the input,\n"
                       "e.g. the puzzle's example.")
            ->check(CLI::ExistingFile);
    auto* submitFlag = cli.add_flag(
        "-s,--submit", opts.submit,
        "Submit answers. Parts AoC already accepted are only\n"
        "compared with the accepted answer, not resubmitted.");
    cli.add_flag("-l,--list", opts.list, "List the available solutions.");

    dayOpt->excludes(allFlag);
    inputOpt->excludes(allFlag);
    submitFlag->excludes(inputOpt);

    CLI11_PARSE(cli, argc, argv);

    if (opts.list) {
        listSolutions();
        return 0;
    }
    if (!opts.all && opts.day == 0) {
        std::cerr << "Pass --day N or --all (see --help)\n";
        return 2;
    }

    const std::vector<int> days =
        opts.all ? daysFor(opts.year) : std::vector<int>{opts.day};
    if (days.empty()) {
        std::println(std::cerr, "No solutions for {}", opts.year);
        return 1;
    }

    SubmitState state;
    std::chrono::nanoseconds total{0};
    int failures = 0;

    for (const int day : days) {
        try {
            total += runDay(opts, day, state);
        } catch (const std::exception& e) {
            std::println(std::cerr, "Error (day {}): {}", day, e.what());
            ++failures;
        }
        if (state.stop) {
            std::println("Stopping: AoC is rate limiting submissions.");
            break;
        }
    }

    if (opts.all) {
        std::println("=== {} days, total solve time {} ===", days.size(),
                     formatDuration(total));
    }
    return failures == 0 ? 0 : 1;
}
