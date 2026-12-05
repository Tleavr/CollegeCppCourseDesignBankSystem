// input.cpp - implementation of the safe input module.
#include "input.h"
#include "money.h"
#include <cctype>
#include <iostream>

std::string trim(const std::string& text)
{
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
    {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string toLower(std::string text)
{
    for (char& c : text)
    {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
    {
        throw InputClosed();    // end of input: stop instead of looping forever
    }
    return line;
}

bool parseInt(const std::string& text, int& value)
{
    // Up to 9 digits always fits in an int, so overflow is impossible.
    if (text.empty() || text.size() > 9)
    {
        return false;
    }

    int result = 0;
    for (char c : text)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
        result = result * 10 + (c - '0');
    }
    value = result;
    return true;
}

int readMenuChoice(const std::string& prompt, int maxChoice)
{
    while (true)
    {
        int choice;
        if (parseInt(trim(readLine(prompt)), choice) && choice <= maxChoice)
        {
            return choice;
        }
        std::cout << "Invalid choice! Please enter a number from 0 to "
            << maxChoice << ".\n";
    }
}

int readPositiveID(const std::string& prompt)
{
    while (true)
    {
        int id;
        if (parseInt(trim(readLine(prompt)), id) && id > 0)
        {
            return id;
        }
        std::cout
            << "Invalid ID! Account ID must be a positive whole number "
            << "(max 9 digits).\n";
    }
}

static const char* MONEY_HELP =
"Invalid amount! Use digits with at most 2 decimals (e.g. 150 or 150.75),\n"
"no signs, maximum 1000000000000.00.\n";

long long readMoney(const std::string& prompt)
{
    while (true)
    {
        long long cents;
        if (Money::parse(trim(readLine(prompt)), cents))
        {
            return cents;
        }
        std::cout << MONEY_HELP;
    }
}

std::optional<long long> readOptionalMoney(const std::string& prompt)
{
    while (true)
    {
        std::string line = trim(readLine(prompt));
        if (line.empty())
        {
            return std::nullopt;    // user pressed Enter: keep the old value
        }

        long long cents;
        if (Money::parse(line, cents))
        {
            return cents;
        }
        std::cout << MONEY_HELP;
    }
}

// Returns an error message, or "" when the name is acceptable.
static std::string checkName(const std::string& name)
{
    if (name.empty())
    {
        return "Input cannot be empty! Please try again.\n";
    }
    if (name.size() > 40)
    {
        return "Name is too long (maximum 40 characters).\n";
    }
    if (name.find(',') != std::string::npos)
    {
        return "Commas (',') are not allowed because the file uses commas "
            "as separators.\n";
    }
    for (unsigned char c : name)
    {
        if (c < 32 || c > 126)      // only printable English characters
        {
            return "Only English letters, digits and basic symbols are "
                "allowed.\n";
        }
    }
    if (name[0] == '=' || name[0] == '+' || name[0] == '-' || name[0] == '@')
    {
        return "Names cannot start with '=', '+', '-' or '@' "
            "(Excel formula safety).\n";
    }
    return "";
}

std::string readName(const std::string& prompt)
{
    while (true)
    {
        std::string name = trim(readLine(prompt));
        std::string error = checkName(name);
        if (error.empty())
        {
            return name;
        }
        std::cout << error;
    }
}

std::string readOptionalName(const std::string& prompt)
{
    while (true)
    {
        std::string name = trim(readLine(prompt));
        if (name.empty())
        {
            return "";              // user pressed Enter: keep the old value
        }

        std::string error = checkName(name);
        if (error.empty())
        {
            return name;
        }
        std::cout << error;
    }
}

bool askYesNo(const std::string& prompt)
{
    std::string answer = toLower(trim(readLine(prompt)));
    return answer == "y" || answer == "yes";
}
