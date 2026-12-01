#include <sstream>
#include <string>
#include <utility>

#include "aoc/solution.hpp"

namespace aoc {
    auto Input::fromRaw(std::string raw) -> Input {
        Input input;
        std::istringstream iss(raw);
        std::string line;
        while (std::getline(iss, line)) {
            if (!line.empty()) input.lines.push_back(std::move(line));
        }
        input.raw = std::move(raw);
        return input;
    }

    auto Registry::instance() -> Registry& {
        static Registry registry;
        return registry;
    }

    void Registry::add(const PartKey key, PartFn fn) {
        parts_.insert_or_assign(key, std::move(fn));
    }

    auto Registry::find(const PartKey key) const -> const PartFn* {
        const auto it = parts_.find(key);
        return it == parts_.end() ? nullptr : &it->second;
    }
}  // namespace aoc
