// input.h - Module 2: safe keyboard input.
// Every function keeps asking until the user types a valid value, so the rest
// of the program never has to deal with bad input.
#pragma once
#include <optional>
#include <stdexcept>
#include <string>

// Thrown when the input stream is closed (Ctrl+Z / Ctrl+D) so that the
// program can exit cleanly instead of looping forever.
class InputClosed : public std::runtime_error
{
public:
    InputClosed() : std::runtime_error("input closed") {}
};

// ---- small text utilities ----
std::string trim(const std::string& text);        // removes spaces at both ends
std::string toLower(std::string text);            // converts to lower case

// ---- validated input ----
std::string readLine(const std::string& prompt);                 // raw line
bool        parseInt(const std::string& text, int& value);       // digits only
// 0..maxChoice
int         readMenuChoice(const std::string& prompt, int maxChoice);
int         readPositiveID(const std::string& prompt);           // integer > 0
long long   readMoney(const std::string& prompt);                // cents
// Enter = keep
std::optional<long long> readOptionalMoney(const std::string& prompt);
// valid, non-empty
std::string readName(const std::string& prompt);
// Enter = keep the old name (returns "")
std::string readOptionalName(const std::string& prompt);
bool        askYesNo(const std::string& prompt);                 // y / yes
#pragma once
