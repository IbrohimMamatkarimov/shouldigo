// history.h — past verdicts, kept in memory and saved to a text file.
#pragma once
#include "models.h"
#include <vector>

namespace history {
    void load();                          // read verdict_history.txt at startup
    void add(const Record& r);            // add one and save (keeps the last 100)
    void clear();                         // wipe everything
    const std::vector<Record>& all();
}
