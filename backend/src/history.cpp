// history.cpp — file format, one verdict per line:  score|type|verdict|reason
#include "history.h"
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>

namespace {
    const size_t MAX_HISTORY = 100;
    const char*  HISTORY_FILE = "verdict_history.txt";
    std::vector<Record> records;

    void save() {
        std::ofstream out(HISTORY_FILE);
        for (const Record& r : records)
            out << r.score << "|" << r.type << "|" << r.verdict << "|" << r.reason << "\n";
    }
}

namespace history {

void load() {
    std::ifstream in(HISTORY_FILE);
    std::string line;
    while (records.size() < MAX_HISTORY && std::getline(in, line)) {
        std::stringstream ss(line);
        std::string score, type, verdict, reason;
        if (!std::getline(ss, score, '|') || !std::getline(ss, type, '|') ||
            !std::getline(ss, verdict, '|') || !std::getline(ss, reason)) continue;
        records.push_back({ std::atoi(score.c_str()), type, verdict, reason });
    }
}

void add(const Record& r) {
    if (records.size() == MAX_HISTORY) records.erase(records.begin());  // drop oldest
    records.push_back(r);
    save();
}

void clear() {
    records.clear();
    save();
}

const std::vector<Record>& all() { return records; }

}
