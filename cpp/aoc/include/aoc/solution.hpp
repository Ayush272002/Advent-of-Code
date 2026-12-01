#pragma once

#include <format>
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace aoc {
    // Puzzle input in the two shapes solutions usually want.
    struct Input {
        std::string raw;                 // exactly as downloaded
        std::vector<std::string> lines;  // non-empty lines only

        [[nodiscard]] static auto fromRaw(std::string raw) -> Input;
    };

    using PartFn = std::function<std::string(const Input&)>;

    struct PartKey {
        int year;
        int day;
        int part;

        auto operator<=>(const PartKey&) const = default;
    };

    class Registry {
    public:
        [[nodiscard]] static auto instance() -> Registry&;

        void add(PartKey key, PartFn fn);

        [[nodiscard]] auto find(PartKey key) const -> const PartFn*;

        [[nodiscard]] auto parts() const -> const std::map<PartKey, PartFn>& {
            return parts_;
        }

    private:
        std::map<PartKey, PartFn> parts_;
    };

    // Wraps any callable `Input -> T` (T formattable) into a PartFn and
    // registers it during static initialisation.
    template <typename F>
    struct Registrar {
        Registrar(int year, int day, int part, F fn) {
            Registry::instance().add(
                {year, day, part},
                [fn = std::move(fn)](const Input& input) -> std::string {
                    return std::format("{}", fn(input));
                });
        }
    };
}  // namespace aoc

#define AOC_CONCAT_IMPL(a, b) a##b
#define AOC_CONCAT(a, b) AOC_CONCAT_IMPL(a, b)

// AOC_REGISTER(2025, 11, 1, [](const aoc::Input& in) { return part1(in.lines); });
#define AOC_REGISTER(year, day, part, ...)                                  \
    namespace {                                                             \
        const ::aoc::Registrar AOC_CONCAT(aoc_registrar_, __COUNTER__){     \
            year, day, part, __VA_ARGS__};                                  \
    }
