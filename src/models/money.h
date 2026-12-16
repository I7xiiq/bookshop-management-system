#pragma once

#include <cmath>

using Cents = long long;

inline Cents toCents(double amount) { return std::llround(amount * 100); }

inline double fromCents(Cents cents) { return cents / 100.0; }
