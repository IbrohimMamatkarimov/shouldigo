// Convert the shared decision into a verdict and choose a message.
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
    Record record;
    const Decision decision = classify(s.attendance, calculateScore(s));
    record.score = decision.score;

    switch (decision.verdict) {
        case Verdict::lowAttendance:
            record.type = "go";
            record.verdict = "GO TO CLASS.";
            record.reason = pick(lines::ATTENDANCE);
            break;
        case Verdict::go:
            record.type = "go";
            record.verdict = "GO TO CLASS.";
            record.reason = pick(lines::GO);
            break;
        case Verdict::maybe:
            record.type = "maybe";
            record.verdict = "...MAYBE?";
            record.reason = pick(lines::MAYBE);
            break;
        case Verdict::skip:
            record.type = "skip";
            record.verdict = "SKIP IT.";
            record.reason = pick(lines::SKIP);
            break;
    }
    return record;
}
