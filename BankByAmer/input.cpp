#include "input.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>

using namespace std;

// Message shown when an amount is not acceptable.
static const string AMOUNT_ERROR =
"Invalid amount! Use a number up to 999999999.99 with at most 2 decimals (e.g. 150 or 150.75).\n";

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

// Converts text to cents with integer arithmetic only (no floating point):
// "150" -> 15000, "150.5" -> 15050, "150.75" -> 15075.
// Accepts only digits and at most one dot, with at most 2 decimals and at most 9 whole digits
// (so the largest amount is 999999999.99). Rejects signs (+ -), spaces, letters, exponents (1e2).
bool parseAmount(const string& s, long long& cents)
{
    size_t dot = s.find('.');
    string whole = (dot == string::npos) ? s : s.substr(0, dot);
    string frac = (dot == string::npos) ? "" : s.substr(dot + 1);
    if (whole.empty() && frac.empty())
    {
        return false; // no digits at all, e.g. "" or "."
    }
    if (whole.size() > 9 || frac.size() > 2)
    {
        return false; // too large, or more than 2 decimals
    }
    for (char c : whole + frac)
    {
        if (!isdigit(static_cast<unsigned char>(c)))
        {
            return false; // letters, signs, spaces, or a second dot
        }
    }
    while (frac.size() < 2)
    {
        frac += '0'; // "150.5" -> 50 cents
    }
    long long wholePart = whole.empty() ? 0 : stoll(whole);
    cents = wholePart * 100 + stoll(frac);
    return true;
}

long long readAmount(const string& prompt, bool allowZero)
{
    while (true)
    {
        long long cents = 0;
        if (parseAmount(trim(readRaw(prompt)), cents) && (allowZero || cents > 0))
        {
            return cents;
        }
        cout << AMOUNT_ERROR;
    }
}

// Enter returns -1, which means "keep the old value".
long long readOptionalAmount(const string& prompt)
{
    while (true)
    {
        string s = trim(readRaw(prompt));
        if (s.empty())
        {
            return -1;
        }
        long long cents = 0;
        if (parseAmount(s, cents))
        {
            return cents;
        }
        cout << AMOUNT_ERROR;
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