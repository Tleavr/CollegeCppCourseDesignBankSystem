#include "input.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>

using namespace std;

// Removes spaces and tabs at both ends.
string trim(const string& s)
{
    size_t first = s.find_first_not_of(" \t\r");
    if (first == string::npos)
    {
        return ""; // only spaces: becomes empty
    }
    size_t last = s.find_last_not_of(" \t\r");
    return s.substr(first, last - first + 1);
}

// Converts to lower case, so searches ignore letter case.
string lower(string s)
{
    for (char& c : s)
    {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

// Reads one line and shows the prompt. If the input is closed (Ctrl+Z / Ctrl+D),
// the program stops. Data is saved after every change, so nothing is lost.
static string readRaw(const string& prompt)
{
    cout << prompt << "\n";
    string line;
    if (!getline(cin, line))
    {
        exit(0);
    }
    return line;
}

// Returns an error message, or "" if the (already trimmed) text is acceptable.
static string checkText(const string& s)
{
    if (s.empty())
    {
        return "Input cannot be empty!\n";
    }
    if (s.find(',') != string::npos)
    {
        return "Commas (',') are not allowed.\n";
    }
    return "";
}

string readText(const string& prompt)
{
    while (true)
    {
        string s = trim(readRaw(prompt));
        string error = checkText(s);
        if (error.empty())
        {
            return s;
        }
        cout << error;
    }
}

// Enter (or only spaces) returns "" so the caller keeps the old value.
string readOptionalText(const string& prompt)
{
    while (true)
    {
        string s = trim(readRaw(prompt));
        if (s.empty())
        {
            return "";
        }
        string error = checkText(s);
        if (error.empty())
        {
            return s;
        }
        cout << error;
    }
}

int readInt(const string& prompt, int lo, int hi)
{
    while (true)
    {
        string s = trim(readRaw(prompt));
        // Only digits, at most 9 of them, so stoi can never overflow.
        bool digits = !s.empty() && s.size() <= 9 &&
            all_of(s.begin(), s.end(), [](unsigned char c) { return isdigit(c); });
        if (digits)
        {
            int v = stoi(s);
            if (v >= lo && v <= hi)
            {
                return v;
            }
        }
        cout << "Invalid! Enter a whole number from " << lo << " to " << hi << ".\n";
    }
}

// Accepts only plain digits with at most one dot and at most 2 decimals:
// "150", "150.5", "150.75". Rejects signs (+ -), spaces, letters, exponents (1e2).
static bool parseAmount(const string& s, double& value)
{
    int digits = 0, dots = 0, decimals = 0;
    for (char c : s)
    {
        if (isdigit(static_cast<unsigned char>(c)))
        {
            digits++;
            if (dots > 0)
            {
                decimals++;
            }
        }
        else if (c == '.')
        {
            dots++;
        }
        else
        {
            return false; // any other character is invalid
        }
    }
    if (digits == 0 || dots > 1 || decimals > 2)
    {
        return false;
    }

    try
    {
        value = stod(s); // safe: only digits and one dot
    }
    catch (...)
    {
        return false; // number too large
    }
    return isfinite(value);
}

double readAmount(const string& prompt, bool allowZero)
{
    while (true)
    {
        double v = 0;
        if (parseAmount(trim(readRaw(prompt)), v) && (allowZero || v > 0))
        {
            return v;
        }
        cout << "Invalid amount! Use a number with at most 2 decimals (e.g. 150 or 150.75).\n";
    }
}

// Enter returns -1, which means "keep the old value".
double readOptionalAmount(const string& prompt)
{
    while (true)
    {
        string s = trim(readRaw(prompt));
        if (s.empty())
        {
            return -1;
        }
        double v = 0;
        if (parseAmount(s, v))
        {
            return v;
        }
        cout << "Invalid amount! Use a number with at most 2 decimals (e.g. 150 or 150.75).\n";
    }
}

// Asks until the answer is y/yes or n/no. Returns true for yes.
bool askYesNo(const string& prompt)
{
    while (true)
    {
        string s = lower(trim(readRaw(prompt)));
        if (s == "y" || s == "yes")
        {
            return true;
        }
        if (s == "n" || s == "no")
        {
            return false;
        }
        cout << "Please answer y or n.\n";
    }
}