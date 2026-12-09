// Convert the shared decision into a verdict and choose a message.
#include "scoring.h"
#include "lines.h"
#include "decision.h"
#include <cstdlib>

int calculateScore(const Situation& s) {
    return scoreSituation(s.attendance, s.importance, s.distanceKm,
                          s.sleepHours, s.strictness, s.weather);
}

Record decide(const Situation& s) {
    Record record;
    const Decision decision = classify(s.attendance, calculateScore(s));
    record.score = decision.score;
    record.reason = lines::pick(decision.verdict, std::rand());

    switch (decision.verdict) {
        case Verdict::lowAttendance:
            record.type = "go";
            record.verdict = "GO TO CLASS.";
            break;
        case Verdict::go:
            record.type = "go";
            record.verdict = "GO TO CLASS.";
            break;
        case Verdict::maybe:
            record.type = "maybe";
            record.verdict = "...MAYBE?";
            break;
        case Verdict::skip:
            record.type = "skip";
            record.verdict = "SKIP IT.";
            break;
    }
    return record;
}
