#include <iostream>
#include <print>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "aoc/solution.hpp"

namespace aoc::y2025::d11 {

class DeviceGraph {
public:
    explicit DeviceGraph(const std::vector<std::string>& input) {
        for (const auto& line : input) {
            std::istringstream iss(line);
            std::string device;
            iss >> device;
            if (!device.empty() && device.back() == ':') device.pop_back();

            std::vector<std::string> outputs;
            std::string target;
            while (iss >> target) outputs.push_back(target);

            connections_[device] = std::move(outputs);
        }
    }

    [[nodiscard]] auto countPaths(const std::string& start, int required)
        -> long long {
        memo_.clear();
        required_ = required;
        return followPath(start, 0);
    }

private:
    std::unordered_map<std::string, std::vector<std::string>> connections_;
    std::unordered_map<std::string, long long> memo_;
    int required_ = 0;

    auto followPath(const std::string& device, int visited) -> long long {
        if (device == "dac") visited |= 1;
        if (device == "fft") visited |= 2;

        if (device == "out") {
            return (visited & required_) == required_ ? 1 : 0;
        }

        const std::string key = device + "#" + std::to_string(visited);
        if (auto it = memo_.find(key); it != memo_.end()) return it->second;

        long long total = 0;
        if (auto it = connections_.find(device); it != connections_.end()) {
            for (const auto& next : it->second) {
                total += followPath(next, visited);
            }
        }

        memo_[key] = total;
        return total;
    }
};

[[nodiscard]] inline auto part1(const std::vector<std::string>& input)
    -> long long {
    return DeviceGraph(input).countPaths("you", 0);
}

[[nodiscard]] inline auto part2(const std::vector<std::string>& input)
    -> long long {
    return DeviceGraph(input).countPaths("svr", 1 | 2);
}

AOC_REGISTER(2025, 11, 1, [](const aoc::Input& in) { return part1(in.lines); })
AOC_REGISTER(2025, 11, 2, [](const aoc::Input& in) { return part2(in.lines); })

}  // namespace aoc::y2025::d11
