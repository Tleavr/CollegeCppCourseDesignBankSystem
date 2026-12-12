#include "money.h"

namespace Money
{
    std::string format(long long cents)
    {
        std::string result = std::to_string(cents / 100) + ".";
        int fraction = static_cast<int>(cents % 100);

        result += static_cast<char>('0' + fraction / 10);   // tens of cents
        result += static_cast<char>('0' + fraction % 10);   // units of cents
        return result;
    }

    bool parse(const std::string& text, long long& cents)
    {
        size_t i = 0;
        const size_t n = text.size();
        long long whole = 0;
        int digitCount = 0;     // all digits before the decimal point
        int significant = 0;    // digits counted from the first non-zero one

        while (i < n && text[i] >= '0' && text[i] <= '9')
        {
            digitCount++;
            // Leading zeros are allowed and do not count toward the limit.
            if (significant > 0 || text[i] != '0')
            {
                significant++;
                if (significant > 13)
                {
                    return false;  // at most 13 digits: no overflow possible
                }
            }
            whole = whole * 10 + (text[i] - '0');
            i++;
        }
        if (digitCount == 0)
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