// WebAssembly adapter added with OpenAI Codex assistance.
#include "../backend/src/decision.h"
#include "../backend/src/lines.h"

extern "C" int decide_for_browser(double attendance, int importance, double distance,
                                  double sleep, int strictness, int weather) {
    const auto result = classify(attendance, scoreSituation(
        attendance, importance, distance, sleep, strictness, weather));
    // Encode the verdict above the score so the browser needs only one WASM call.
    return static_cast<int>(result.verdict) * 101 + result.score;
}

extern "C" const char* message_for_browser(int verdict, unsigned index) {
    return lines::pick(static_cast<Verdict>(verdict), index);
}

extern "C" unsigned message_count_for_browser(int verdict) {
    return lines::count(static_cast<Verdict>(verdict));
}
