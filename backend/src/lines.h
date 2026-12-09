#pragma once
#include "decision.h"

namespace lines {
    unsigned count(Verdict verdict);
    const char* pick(Verdict verdict, unsigned index);
}
