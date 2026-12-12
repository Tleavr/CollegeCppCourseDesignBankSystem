#pragma once
#include <string>

class User
{
private:
    std::string bankName;       // name of the bank
    std::string userName;       // account holder name
    int accountID;              // unique positive ID
    long long balanceCents;     // balance in cents (never negative)

public:
    // The values must already be valid (checked by the input module).
    User(const std::string& bank, const std::string& name,
        int id, long long cents);

    // ---- getters ----
    const std::string& getBankName() const;
    const std::string& getUserName() const;
    int getAccountID() const;
    long long getBalanceCents() const;
    std::string getBalanceString() const;       // "123.45"

    // ---- setters ----
    void setBankName(const std::string& bank);
    void setUserName(const std::string& name);
    bool setBalanceCents(long long cents);      // false if out of range

    // ---- transactions ----
    bool deposit(long long cents);              // false if not allowed
    bool withdraw(long long cents);             // false if not allowed

    // ---- output ----
    void display() const;                       // prints the 4 fields
    std::string toFileLine() const;             // "bank,name,id,balance"
};