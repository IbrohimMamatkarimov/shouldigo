// scoring.cpp — same rules as the original should_i_go.cpp.
#include "scoring.h"
#include "lines.h"
#include <cstdlib>

int calculateScore(const Situation& s) {
    double score = 0;
    score += (100 - s.attendance) * 0.35;
    score += s.importance * 4;
    score += s.strictness * 1.5;

    if (s.sleepHours >= 7)     score += 5;
    else if (s.sleepHours < 4) score -= 10;
    else if (s.sleepHours < 6) score -= 5;

    if (s.distanceKm > 30)      score -= 10;
    else if (s.distanceKm > 15) score -= 6;
    else if (s.distanceKm > 5)  score -= 3;

    switch (s.weather) {
        case 2: score -= 1;  break;   // cloudy
        case 3: score -= 4;  break;   // rainy
        case 4: score -= 7;  break;   // snowy
        case 5: score -= 10; break;   // storm
    }

    if (score < 0)   score = 0;
    if (score > 100) score = 100;
    return (int)score;
}

static std::string pick(const std::vector<std::string>& list) {
    return list[rand() % list.size()];
}

Record decide(const Situation& s) {
    Record r;
    r.score = calculateScore(s);

    if (s.attendance < 75) {
        if (r.score < 60) r.score = 60;
        r.type = "go";    r.verdict = "GO TO CLASS."; r.reason = pick(lines::ATTENDANCE);
    } else if (r.score >= 50) {
        r.type = "go";    r.verdict = "GO TO CLASS."; r.reason = pick(lines::GO);
    } else if (r.score >= 35) {
        r.type = "maybe"; r.verdict = "...MAYBE?";    r.reason = pick(lines::MAYBE);
    } else {
        r.type = "skip";  r.verdict = "SKIP IT.";     r.reason = pick(lines::SKIP);
    }
    return r;
}
