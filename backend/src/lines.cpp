// lines.cpp — the funny verdict messages (data only, no logic).
#include "lines.h"

namespace {

constexpr const char* ATTENDANCE[] = {
    "Your attendance is dangerously low, bro.",
    "Bestie, your attendance sheet is crying rn. Go.",
    "That attendance number is NOT it. Touch grass, then touch a desk.",
    "That attendance percentage needs a comeback arc. The classroom is episode one.",
    "Your attendance is in its flop era. Time for a plot twist."
};

constexpr const char* GO[] = {
    "Today's class is lowkey important and the vibes say show up.",
    "No cap, you will regret skipping this one. Pull up.",
    "The math is mathing: go. Main character energy only.",
    "Your teacher notices everything. Be seen. Be there.",
    "The lecture passed the vibe check. Grab the backpack.",
    "Leaving the house is the side quest. Class is the main mission.",
    "Your future self just sent a calendar invite. Accept it."
};

constexpr const char* MAYBE[] = {
    "It's giving 50/50. Flip a coin, but the coin is biased toward bed.",
    "Honestly? Mid. You could go, you could vibe at home. Choose violence (gently).",
    "The algorithm is confused. So are you. Drink water and decide.",
    "The Go-meter is sitting on the fence with an iced coffee.",
    "The vibes are split. Check what you’d miss before you pick a side."
};

constexpr const char* SKIP[] = {
    "Rest day unlocked. Your pillow says thank you.",
    "Skip it. Nothing important happens today, I checked.",
    "Sleeping in is self care. Go be a legend later.",
    "The weather and your sleep said nah, and I trust them.",
    "The Go-meter is in low-power mode. Check what you’d miss before you call it.",
    "The commute is giving boss fight. Make a catch-up plan if you stay in."
};

struct MessageBank {
    const char* const* messages;
    unsigned size;
};

template <unsigned size>
MessageBank bankOf(const char* const (&messages)[size]) {
    return {messages, size};
}

MessageBank bankFor(Verdict verdict) {
    switch (verdict) {
        case Verdict::go: return bankOf(GO);
        case Verdict::maybe: return bankOf(MAYBE);
        case Verdict::skip: return bankOf(SKIP);
        case Verdict::lowAttendance: return bankOf(ATTENDANCE);
    }
    return {nullptr, 0};
}

}

unsigned lines::count(Verdict verdict) {
    return bankFor(verdict).size;
}

const char* lines::pick(Verdict verdict, unsigned index) {
    const MessageBank bank = bankFor(verdict);
    return bank.size ? bank.messages[index % bank.size] : "";
}
