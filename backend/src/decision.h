#pragma once

// Shared scoring logic, extracted from the original C++ code with OpenAI Codex assistance.
enum class Verdict { go, maybe, skip, lowAttendance };

struct Decision {
    int score;
    Verdict verdict;
};

inline int scoreSituation(double attendance, int importance, double distance,
                          double sleep, int strictness, int weather) {
    double score = (100 - attendance) * 0.35 + importance * 4 + strictness * 1.5;

    if (sleep >= 7) score += 5;
    else if (sleep < 4) score -= 10;
    else if (sleep < 6) score -= 5;

    if (distance > 30) score -= 10;
    else if (distance > 15) score -= 6;
    else if (distance > 5) score -= 3;

    switch (weather) {
        case 2: score -= 1; break;
        case 3: score -= 4; break;
        case 4: score -= 7; break;
        case 5: score -= 10; break;
    }

    if (score < 0) return 0;
    if (score > 100) return 100;
    return static_cast<int>(score);
}

inline Decision classify(double attendance, int score) {
    if (attendance < 75) return {score < 60 ? 60 : score, Verdict::lowAttendance};
    if (score >= 50) return {score, Verdict::go};
    if (score >= 35) return {score, Verdict::maybe};
    return {score, Verdict::skip};
}
