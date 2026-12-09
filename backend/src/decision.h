#pragma once

// Shared scoring logic, extracted from the original C++ code with OpenAI Codex assistance.
enum class Verdict { go, maybe, skip, lowAttendance };

struct Decision {
    int score;
    Verdict verdict;
};

struct ScoreFactors {
    double attendance;
    double importance;
    double strictness;
    double sleep;
    double distance;
    double weather;

    double total() const {
        return attendance + importance + strictness + sleep + distance + weather;
    }
};

inline ScoreFactors scoreFactors(double attendance, int importance, double distance,
                                 double sleep, int strictness, int weather) {
    ScoreFactors result{(100 - attendance) * 0.35, importance * 4.0, strictness * 1.5, 0, 0, 0};

    if (sleep >= 7) result.sleep = 5;
    else if (sleep < 4) result.sleep = -10;
    else if (sleep < 6) result.sleep = -5;

    if (distance > 30) result.distance = -10;
    else if (distance > 15) result.distance = -6;
    else if (distance > 5) result.distance = -3;

    switch (weather) {
        case 2: result.weather = -1; break;
        case 3: result.weather = -4; break;
        case 4: result.weather = -7; break;
        case 5: result.weather = -10; break;
    }
    return result;
}

inline int clampScore(double score) {
    if (score < 0) return 0;
    if (score > 100) return 100;
    return static_cast<int>(score);
}

inline int scoreSituation(double attendance, int importance, double distance,
                          double sleep, int strictness, int weather) {
    return clampScore(scoreFactors(attendance, importance, distance, sleep, strictness, weather).total());
}

inline Decision classify(double attendance, int score) {
    if (attendance < 75) return {score < 60 ? 60 : score, Verdict::lowAttendance};
    if (score >= 50) return {score, Verdict::go};
    if (score >= 35) return {score, Verdict::maybe};
    return {score, Verdict::skip};
}
