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

extern "C" const double* case_for_browser(double attendance, int importance, double distance,
                                          double sleep, int strictness, int weather) {
    const auto factors = scoreFactors(attendance, importance, distance, sleep, strictness, weather);
    const double total = factors.total();
    const int base = clampScore(total);
    const auto ruling = classify(attendance, base);
    // Keep these slots in the same order as the court evidence in api.js.
    static double evidence[9];
    evidence[0] = factors.attendance;
    evidence[1] = factors.importance;
    evidence[2] = factors.strictness;
    evidence[3] = factors.sleep;
    evidence[4] = factors.distance;
    evidence[5] = factors.weather;
    evidence[6] = total;
    evidence[7] = base;
    evidence[8] = ruling.verdict == Verdict::lowAttendance;
    return evidence;
}
