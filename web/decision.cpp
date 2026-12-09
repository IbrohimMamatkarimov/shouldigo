// WebAssembly adapter added with OpenAI Codex assistance.
#include "../backend/src/decision.h"

extern "C" int decide_for_browser(double attendance, int importance, double distance,
                                  double sleep, int strictness, int weather) {
    const auto result = classify(attendance, scoreSituation(
        attendance, importance, distance, sleep, strictness, weather));
    // Encode the verdict above the score so the browser needs only one WASM call.
    return static_cast<int>(result.verdict) * 101 + result.score;
}
