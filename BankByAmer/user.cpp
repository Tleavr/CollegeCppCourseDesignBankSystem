// user.cpp - implementation of the account class.
#include "user.h"
#include "money.h"
#include <iostream>

User::User(const std::string& bank, const std::string& name,
           int id, long long cents)
    : bankName(bank), userName(name), accountID(id), balanceCents(cents)
{
    // Keep the balance inside the legal range even if bad data is passed in.
    if (balanceCents < 0)
    {
        balanceCents = 0;
    }
    if (balanceCents > Money::MAX_CENTS)
    {
        balanceCents = Money::MAX_CENTS;
    }
}

const std::string& User::getBankName() const { return bankName; }
const std::string& User::getUserName() const { return userName; }
int User::getAccountID() const { return accountID; }
long long User::getBalanceCents() const { return balanceCents; }
std::string User::getBalanceString() const
{
    return Money::format(balanceCents);
}

void User::setBankName(const std::string& bank) { bankName = bank; }
void User::setUserName(const std::string& name) { userName = name; }

bool User::setBalanceCents(long long cents)
{
    if (cents < 0 || cents > Money::MAX_CENTS)
    {
        return false;
    }
    balanceCents = cents;
    return true;
}

bool User::deposit(long long cents)
{
    // "cents <= MAX - balance" avoids overflow (instead of balance + cents <=
    // MAX).
    if (cents > 0 && cents <= Money::MAX_CENTS - balanceCents)
    {
        balanceCents += cents;
        return true;
    }
    return false;
}

bool User::withdraw(long long cents)
{
    if (cents > 0 && cents <= balanceCents)
    {
        balanceCents -= cents;
        return true;
    }
    return false;
}

void User::display() const
{
    std::cout << "Bank Name  : " << bankName << "\n";
    std::cout << "User Name  : " << userName << "\n";
    std::cout << "Account ID : " << accountID << "\n";
    std::cout << "Balance    : " << getBalanceString() << "\n";
}

std::string User::toFileLine() const
{
    return bankName + "," + userName + "," + std::to_string(accountID) + ","
           + getBalanceString();
}
