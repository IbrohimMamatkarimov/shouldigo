// Boundary cases added with OpenAI Codex assistance.
#include "scoring.h"
#include "decision.h"
#include <iostream>

struct TestCase {
    const char* name;
    Situation input;
    int expectedBaseScore;
    int expectedScore;
    const char* expectedType;
};

int main() {
    // Inputs: attendance %, importance, distance km, sleep hours, strictness, weather code.
    const TestCase cases[] = {
        {"attendance override", {40, 9, 28, 3, 8, 3}, 49, 60, "go"},
        {"attendance exactly 75%", {75, 1, 40, 3, 1, 5}, 0, 0, "skip"},
        {"score 50", {100, 10, 0, 7, 4, 2}, 50, 50, "go"},
        {"score 49", {100, 10, 0, 6, 6, 1}, 49, 49, "maybe"},
        {"score 35", {100, 8, 0, 6, 2, 1}, 35, 35, "maybe"},
        {"score 34", {100, 8, 0, 6, 2, 2}, 34, 34, "skip"},
    };

    int failures = 0;
    for (const auto& test : cases) {
        const int baseScore = calculateScore(test.input);
        const Record result = decide(test.input);
        if (baseScore != test.expectedBaseScore || result.score != test.expectedScore ||
            result.type != test.expectedType || result.reason.empty()) {
            std::cerr << "FAIL " << test.name << ": base score " << baseScore
                      << ", final score " << result.score << ", verdict " << result.type << '\n';
            ++failures;
        }
    }

    const auto rainy = scoreFactors(40, 9, 28, 3, 8, 3);
    if (rainy.attendance != 21 || rainy.importance != 36 || rainy.strictness != 12 ||
        rainy.sleep != -10 || rainy.distance != -6 || rainy.weather != -4 || rainy.total() != 49) {
        std::cerr << "FAIL Classroom Court evidence for the rainy-day example\n";
        ++failures;
    }

    // Repeated checks should keep the verdict and vary the message.
    for (const auto& test : cases) {
        Record previous = decide(test.input);
        for (int attempt = 0; attempt < 12; ++attempt) {
            const Record current = decide(test.input);
            if (current.score != previous.score || current.type != previous.type ||
                current.reason == previous.reason) {
                std::cerr << "FAIL message rotation for " << test.name << '\n';
                ++failures;
                break;
            }
            previous = current;
        }
    }

    if (failures) return 1;
    std::cout << "All six scoring cases and message rotation passed.\n";
}
