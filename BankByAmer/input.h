#pragma once
#include <string>

// ---------- text utilities ----------
std::string trim(const std::string& s);     // removes spaces and tabs at both ends
std::string lower(std::string s);           // converts to lower case

// ---------- validated input ----------
// Each function shows the prompt and asks again until the value is valid.
std::string readText(const std::string& prompt);                      // not empty, no commas
std::string readOptionalText(const std::string& prompt);              // "" = Enter (keep old)
int         readInt(const std::string& prompt, int lo, int hi);       // whole number in [lo, hi]
double      readAmount(const std::string& prompt, bool allowZero);    // up to 2 decimals
double      readOptionalAmount(const std::string& prompt);            // -1 = Enter (keep old)
bool        askYesNo(const std::string& prompt);                      // asks until y/yes or n/no