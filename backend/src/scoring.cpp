// Convert the shared decision into a verdict and choose a message.
#include "scoring.h"
#include "lines.h"
#include "decision.h"
#include <array>
#include <cstdlib>

int calculateScore(const Situation& s) {
    return scoreSituation(s.attendance, s.importance, s.distanceKm,
                          s.sleepHours, s.strictness, s.weather);
}

Record decide(const Situation& s) {
    Record record;
    const Decision decision = classify(s.attendance, calculateScore(s));
    record.score = decision.score;
    const unsigned count = lines::count(decision.verdict);
    static std::array<int, 4> lastIndex = {-1, -1, -1, -1};
    int& previous = lastIndex[static_cast<unsigned>(decision.verdict)];
    const unsigned available = previous >= 0 && count > 1 ? count - 1 : count;
    unsigned index = std::rand() % available;
    if (available < count && index >= static_cast<unsigned>(previous)) ++index;
    record.reason = lines::pick(decision.verdict, index);
    previous = static_cast<int>(index);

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
