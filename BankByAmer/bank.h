#pragma once
#include <string>
#include <vector>

// One bank account. Saved to the file as one line: id,bank,name,balance
struct Account {
    int id;              // unique positive ID
    std::string bank;    // bank name
    std::string name;    // account holder name
    double balance;      // current balance (never negative)
};

// All accounts kept in memory while the program runs (defined in bank.cpp).
extern std::vector<Account> accounts;

// ---------- file storage (bank.cpp) ----------
void loadAccounts();            // reads accounts.txt once at start-up
bool saveAccounts();            // writes accounts.txt; false if the write failed

// ---------- features (bank.cpp) ----------
int  findAccount(int id);       // index in accounts, or -1 if not found
void addAccount();              // menu 1: add a new account
void browseAccounts();          // menu 2: show all accounts
void queryAccount();            // menu 3: search by ID or by name
void modifyAccount();           // menu 4: change bank / name / balance
void deleteAccount();           // menu 5: remove an account (after confirmation)
void withdrawMoney();           // menu 6: take money out
void depositMoney();            // menu 7: put money in
