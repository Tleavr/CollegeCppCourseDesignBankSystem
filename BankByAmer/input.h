#pragma once
#include <string>

// ---------- text utilities ----------
std::string trim(const std::string& s); // removes spaces and tabs at both ends
std::string lower(std::string s);       // converts to lower case

// ---------- amounts ----------
// Amounts are handled in whole cents, so 0.70 is exactly 70 and no rounding error can occur.
bool parseAmount(const std::string& s, long long& cents); // "150", "150.5", "150.75" -> cents

// ---------- validated input ----------
// Each function shows the prompt and asks again until the value is valid.
std::string readText(const std::string& prompt);              // not empty, no commas
std::string readOptionalText(const std::string& prompt);      // "" = Enter (keep old)
int readInt(const std::string& prompt, int lo, int hi);       // whole number in [lo, hi]
long long readAmount(const std::string& prompt, bool allowZero); // amount in cents
long long readOptionalAmount(const std::string& prompt);      // cents, -1 = Enter (keep old)
bool askYesNo(const std::string& prompt);                     // asks until y/yes or n/no
