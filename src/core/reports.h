#pragma once

#include <string>

#include "models/money.h"

struct DailyTotal {
    std::string date;
    Cents total;
};

struct BestSeller {
    std::string isbn;
    std::string title;
    int copies;
};
