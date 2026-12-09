// scoring.cpp — same rules as the original should_i_go.cpp.
#include "scoring.h"
#include "lines.h"
#include "decision.h"
#include <cstdlib>

int calculateScore(const Situation& s) {
    return scoreSituation(s.attendance, s.importance, s.distanceKm,
                          s.sleepHours, s.strictness, s.weather);
}

static std::string pick(const std::vector<std::string>& list) {
    return list[rand() % list.size()];
}

Record decide(const Situation& s) {
    Record r;
    const Decision decision = classify(s.attendance, calculateScore(s));
    r.score = decision.score;

    switch (decision.verdict) {
        case Verdict::lowAttendance:
            r.type = "go"; r.verdict = "GO TO CLASS."; r.reason = pick(lines::ATTENDANCE);
            break;
        case Verdict::go:
            r.type = "go"; r.verdict = "GO TO CLASS."; r.reason = pick(lines::GO);
            break;
        case Verdict::maybe:
            r.type = "maybe"; r.verdict = "...MAYBE?"; r.reason = pick(lines::MAYBE);
            break;
        case Verdict::skip:
            r.type = "skip"; r.verdict = "SKIP IT."; r.reason = pick(lines::SKIP);
            break;
    }
    return r;
}
