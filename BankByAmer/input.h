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
std::string readLine(const std::string& prompt);             // raw line
bool        parseInt(const std::string& text, int& value);   // digits only
int         readMenuChoice(const std::string& prompt, int maxChoice); // 0..max
int         readPositiveID(const std::string& prompt);       // integer > 0
long long   readMoney(const std::string& prompt);            // cents, >= 0
std::optional<long long> readOptionalMoney(const std::string& prompt); // Enter = keep
std::string readName(const std::string& prompt);             // valid, non-empty
std::string readOptionalName(const std::string& prompt);     // Enter = keep ("")
bool        askYesNo(const std::string& prompt);             // y / yes