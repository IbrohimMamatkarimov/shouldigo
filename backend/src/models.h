// models.h — the data shapes shared by every part of the backend.
#pragma once
#include <string>

struct Situation {
    double attendance;   // 0-100 %
    int    importance;   // 1-10
    double distanceKm;   // 0-200
    double sleepHours;   // 0-24
    int    strictness;   // 1-10
    int    weather;      // 1 Sunny, 2 Cloudy, 3 Rainy, 4 Snowy, 5 Storm
};

struct Record {
    int         score;
    std::string type;     // "go", "maybe" or "skip" (used for colors on the page)
    std::string verdict;
    std::string reason;
};
