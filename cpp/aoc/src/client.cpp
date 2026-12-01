#include "aoc/client.hpp"

#include <curl/curl.h>

#include <algorithm>
#include <cstdlib>
#include <dotenv/dotenv.hpp>
#include <format>
#include <memory>
#include <regex>
#include <stdexcept>
#include <string>

#ifndef AOC_ENV_FILE
#define AOC_ENV_FILE ".env"
#endif

namespace aoc::client {
    namespace {
        constexpr auto USER_AGENT =
            "C++/curl AdventOfCodeClient (github.com/Ayush272002)";

        auto session() -> std::string {
            if (const char* env = std::getenv("AOC_SESSION"); env && *env) {
                return env;
            }
            dotenv::load(AOC_ENV_FILE);
            const auto value = dotenv::get<std::string>("AOC_SESSION");
            if (!value || value->empty()) {
                throw std::runtime_error(
                    std::format("AOC_SESSION not set (looked in {})",
                                AOC_ENV_FILE));
            }
            return *value;
        }

        auto writeCallback(void* contents, const size_t size,
                           const size_t nmemb, void* userp) -> size_t {
            static_cast<std::string*>(userp)->append(
                static_cast<char*>(contents), size * nmemb);
            return size * nmemb;
        }

        // GET when postFields is empty, POST otherwise.
        auto request(const std::string& url, const std::string& postFields = {})
            -> std::string {
            const std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> curl(
                curl_easy_init(), curl_easy_cleanup);
            if (!curl) throw std::runtime_error("Failed to initialise curl");

            const std::string cookie = "session=" + session();
            std::string response;
            long status = 0;

            curl_easy_setopt(curl.get(), CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl.get(), CURLOPT_COOKIE, cookie.c_str());
            curl_easy_setopt(curl.get(), CURLOPT_USERAGENT, USER_AGENT);
            curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, writeCallback);
            curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &response);
            if (!postFields.empty()) {
                curl_easy_setopt(curl.get(), CURLOPT_POST, 1L);
                curl_easy_setopt(curl.get(), CURLOPT_POSTFIELDS,
                                 postFields.c_str());
            }

            if (const CURLcode res = curl_easy_perform(curl.get());
                res != CURLE_OK) {
                throw std::runtime_error(std::format(
                    "Request to {} failed: {}", url, curl_easy_strerror(res)));
            }

            curl_easy_getinfo(curl.get(), CURLINFO_RESPONSE_CODE, &status);
            if (status != 200) {
                throw std::runtime_error(
                    std::format("{} returned HTTP {}", url, status));
            }
            return response;
        }
    }  // namespace

    auto fetchInput(const int year, const int day) -> std::string {
        return request(
            std::format("https://adventofcode.com/{}/day/{}/input", year, day));
    }

    auto acceptedAnswers(const int year, const int day)
        -> std::vector<std::string> {
        const std::string page = request(
            std::format("https://adventofcode.com/{}/day/{}", year, day));

        static const std::regex answer(
            R"(Your puzzle answer was <code>([^<]*)</code>)");
        std::vector<std::string> answers;
        for (std::sregex_iterator it(page.begin(), page.end(), answer), end;
             it != end; ++it) {
            answers.push_back((*it)[1].str());
        }
        return answers;
    }

    auto submit(const int year, const int day, const int part,
                const std::string_view answer) -> SubmitResult {
        std::string response = request(
            std::format("https://adventofcode.com/{}/day/{}/answer", year, day),
            std::format("level={}&answer={}", part, answer));

        std::ranges::transform(response, response.begin(), ::tolower);

        if (response.contains("that's the right answer"))
            return SubmitResult::Correct;
        if (response.contains("that's not the right answer"))
            return SubmitResult::Incorrect;
        if (response.contains("you gave an answer too recently"))
            return SubmitResult::TooRecent;
        if (response.contains("don't seem to be solving the right level"))
            return SubmitResult::AlreadySolved;
        if (response.contains("please don't repeatedly request this endpoint"))
            return SubmitResult::TooEarly;
        return SubmitResult::Unknown;
    }

    auto toString(const SubmitResult result) -> std::string_view {
        switch (result) {
            case SubmitResult::Correct:
                return "correct";
            case SubmitResult::Incorrect:
                return "incorrect";
            case SubmitResult::TooRecent:
                return "answered too recently, wait and retry";
            case SubmitResult::AlreadySolved:
                return "wrong level (already solved, or part 1 not solved yet)";
            case SubmitResult::TooEarly:
                return "puzzle not unlocked yet";
            case SubmitResult::Unknown:
                return "unknown response";
        }
        return "unknown response";
    }
}  // namespace aoc::client
