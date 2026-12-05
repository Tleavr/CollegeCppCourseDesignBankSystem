// money.h - Module 1: money handling.
// Balances are stored as whole cents (long long) so that there are no
// floating-point rounding errors (e.g. 0.1 + 0.2 != 0.3 with double).
#pragma once
#include <string>

namespace Money
{
    // Largest balance allowed: 1,000,000,000,000.00 (stored in cents).
    const long long MAX_CENTS = 100000000000000LL;

    // Converts cents to text with exactly 2 decimals. Example: 12345 ->
    // "123.45"
    std::string format(long long cents);

    // Strictly converts text such as "150", "150.7" or "150.75" to cents.
    // Returns false for signs, letters, exponents, more than 2 decimals,
    // or values above MAX_CENTS. On success the result is placed in 'cents'.
    bool parse(const std::string& text, long long& cents);
}