// lines.cpp — the funny verdict messages (data only, no logic).
#include "lines.h"

namespace {

constexpr const char* ATTENDANCE[] = {
    "Your attendance is dangerously low, bro.",
    "Bestie, your attendance sheet is crying rn. Go.",
    "That attendance number is NOT it. Touch grass, then touch a desk."
};

constexpr const char* GO[] = {
    "Today's class is lowkey important and the vibes say show up.",
    "No cap, you will regret skipping this one. Pull up.",
    "The math is mathing: go. Main character energy only.",
    "Your teacher notices everything. Be seen. Be there."
};

constexpr const char* MAYBE[] = {
    "It's giving 50/50. Flip a coin, but the coin is biased toward bed.",
    "Honestly? Mid. You could go, you could vibe at home. Choose violence (gently).",
    "The algorithm is confused. So are you. Drink water and decide."
};

constexpr const char* SKIP[] = {
    "Rest day unlocked. Your pillow says thank you.",
    "Skip it. Nothing important happens today, I checked.",
    "Sleeping in is self care. Go be a legend later.",
    "The weather and your sleep said nah, and I trust them."
};

template <unsigned size>
const char* pickFrom(const char* const (&messages)[size], unsigned index) {
    return messages[index % size];
}

}

const char* lines::pick(Verdict verdict, unsigned index) {
    switch (verdict) {
        case Verdict::go: return pickFrom(GO, index);
        case Verdict::maybe: return pickFrom(MAYBE, index);
        case Verdict::skip: return pickFrom(SKIP, index);
        case Verdict::lowAttendance: return pickFrom(ATTENDANCE, index);
    }
    return "";
}
