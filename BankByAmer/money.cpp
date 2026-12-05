// money.cpp - implementation of the money module.
#include "money.h"

namespace Money
{
    std::string format(long long cents)
    {
        std::string result = std::to_string(cents / 100) + ".";
        int fraction = static_cast<int>(cents % 100);

        // tens digit of cents
        result += static_cast<char>('0' + fraction / 10);
        // units digit of cents
        result += static_cast<char>('0' + fraction % 10);
        return result;
    }

    bool parse(const std::string& text, long long& cents)
    {
        size_t i = 0;
        const size_t n = text.size();
        long long whole = 0;
        int wholeDigits = 0;

        // Part before the decimal point (at most 13 digits, so no overflow).
        while (i < n && text[i] >= '0' && text[i] <= '9')
        {
            wholeDigits++;
            if (wholeDigits > 13)
            {
                return false;
            }
            whole = whole * 10 + (text[i] - '0');
            i++;
        }
        if (wholeDigits == 0)
        {
            return false;   // empty text, sign, or letter at the start
        }

        // Optional part after the decimal point (1 or 2 digits only).
        long long fraction = 0;
        if (i < n && text[i] == '.')
        {
            i++;
            int fractionDigits = 0;
            while (i < n && text[i] >= '0' && text[i] <= '9')
            {
                fractionDigits++;
                if (fractionDigits > 2)
                {
                    return false;   // 0.001 is not a valid money amount
                }
                fraction = fraction * 10 + (text[i] - '0');
                i++;
            }
            if (fractionDigits == 0)
            {
                return false;       // "5." is not valid
            }
            if (fractionDigits == 1)
            {
                fraction *= 10;     // "5.7" means 5.70
            }
        }

        if (i != n)
        {
            return false;           // extra characters such as "12abc"
        }

        long long total = whole * 100 + fraction;
        if (total > MAX_CENTS)
        {
            return false;
        }
        cents = total;
        return true;
    }
}
