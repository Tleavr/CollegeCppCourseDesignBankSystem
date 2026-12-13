#include "bank.h"
#include "input.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

vector<Account> accounts;
static const string FILE_NAME = "accounts.txt";

// Formats a balance with exactly 2 decimals, e.g. 150.5 -> "150.50".
static string money(double v)
{
    ostringstream out;
    out << fixed << setprecision(2) << v;
    return out.str();
}

// Prints one account in one line.
static void showAccount(const Account& a)
{
    cout << "ID: " << a.id << " | Bank: " << a.bank << " | Name: " << a.name
        << " | Balance: " << money(a.balance) << "\n";
}

// ======================= file storage =======================

// Reads accounts.txt. Bad lines, unusable balances and duplicate IDs are skipped.
void loadAccounts()
{
    accounts.clear(); // start from an empty list
    ifstream in(FILE_NAME);
    string line;
    while (getline(in, line))
    {
        stringstream ss(line);
        string id, bal;
        Account a;
        if (getline(ss, id, ',') && getline(ss, a.bank, ',') && getline(ss, a.name, ',') &&
            getline(ss, bal))
        {
            try
            {
                a.id = stoi(id);
                a.balance = stod(bal);
            }
            catch (...)
            {
                continue; // not a number: skip this line
            }
            bool valid = a.id > 0 && !trim(a.bank).empty() && !trim(a.name).empty() &&
                isfinite(a.balance) && a.balance >= 0;
            if (valid && findAccount(a.id) == -1) // skip duplicate IDs
            {
                accounts.push_back(a);
            }
        }
    }
}

// Writes all accounts to the file. Returns false if the file could not be written.
bool saveAccounts()
{
    ofstream out(FILE_NAME);
    if (!out)
    {
        return false;
    }
    out << fixed << setprecision(2);
    for (const Account& a : accounts)
    {
        out << a.id << ',' << a.bank << ',' << a.name << ',' << a.balance << '\n';
    }
    out.flush();
    return static_cast<bool>(out);
}

// Prints the success message, or a warning if the file could not be saved.
static void reportChange(const string& successMessage)
{
    if (saveAccounts())
    {
        cout << successMessage << "\n";
    }
    else
    {
        cout << "Warning: change made in memory but NOT saved to the file!\n";
    }
}

// ======================= features =======================

// Linear search by ID. Returns the position in the vector, or -1.
int findAccount(int id)
{
    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].id == id)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Menu 1: asks for the data of a new account. The ID must be unique.
void addAccount()
{
    int id = readInt("Account ID (1-999999999): ", 1, 999999999);
    if (findAccount(id) != -1)
    {
        cout << "Error: ID " << id << " already exists!\n";
        return;
    }
    string bank = readText("Bank name: ");
    string name = readText("Account name: ");
    double balance = readAmount("Initial balance: ", true);
    accounts.push_back({ id, bank, name, balance });
    reportChange("Account added and saved successfully!");
}

// Menu 2: prints every account.
void browseAccounts()
{
    if (accounts.empty())
    {
        cout << "No accounts found.\n";
        return;
    }
    for (const Account& a : accounts)
    {
        showAccount(a);
    }
}

// Menu 3: searches by ID (exact) or by name (part of the name, ignoring letter case).
void queryAccount()
{
    int how = readInt("Search by 1) ID or 2) Name: ", 1, 2);
    bool found = false;
    if (how == 1)
    {
        int i = findAccount(readInt("Account ID: ", 1, 999999999));
        if (i != -1)
        {
            showAccount(accounts[i]);
            found = true;
        }
    }
    else
    {
        string key = lower(readText("Account name (or part of it): "));
        for (const Account& a : accounts)
        {
            if (lower(a.name).find(key) != string::npos)
            {
                showAccount(a);
                found = true;
            }
        }
    }
    if (!found)
    {
        cout << "No account found.\n";
    }
}

// Menu 4: changes bank name, account name, and/or balance. Enter keeps the old value.
// The ID cannot be changed.
void modifyAccount()
{
    int i = findAccount(readInt("Account ID to modify: ", 1, 999999999));
    if (i == -1)
    {
        cout << "Account not found.\n";
        return;
    }
    Account& a = accounts[i];
    cout << "Press Enter to keep the current value.\n";

    string bank = readOptionalText("New bank name (" + a.bank + "): ");
    string name = readOptionalText("New account name (" + a.name + "): ");
    double balance = readOptionalAmount("New balance (" + money(a.balance) + "): ");

    if (bank.empty() && name.empty() && balance < 0)
    {
        cout << "Nothing changed.\n";
        return;
    }
    if (!bank.empty())
    {
        a.bank = bank;
    }
    if (!name.empty())
    {
        a.name = name;
    }
    if (balance >= 0)
    {
        a.balance = balance;
    }
    reportChange("Account updated and saved successfully!");
}

// Menu 5: deletes one account after the user confirms.
void deleteAccount()
{
    int i = findAccount(readInt("Account ID to delete: ", 1, 999999999));
    if (i == -1)
    {
        cout << "Account not found.\n";
        return;
    }
    showAccount(accounts[i]);
    if (!askYesNo("Are you sure you want to delete this account? (y/n): "))
    {
        cout << "Deletion cancelled.\n";
        return;
    }
    accounts.erase(accounts.begin() + i);
    reportChange("Account deleted successfully!");
}

// Menu 6: takes money out. The amount must not be more than the balance.
void withdrawMoney()
{
    int i = findAccount(readInt("Account ID: ", 1, 999999999));
    if (i == -1)
    {
        cout << "Account not found.\n";
        return;
    }
    Account& a = accounts[i];
    double amount = readAmount("Amount to withdraw: ", false);
    if (amount > a.balance)
    {
        cout << "Withdrawal failed! Insufficient funds.\n";
        return;
    }
    a.balance -= amount;
    reportChange("Withdrawal successful! New balance: " + money(a.balance));
}

// Menu 7: puts money in.
void depositMoney()
{
    int i = findAccount(readInt("Account ID: ", 1, 999999999));
    if (i == -1)
    {
        cout << "Account not found.\n";
        return;
    }
    Account& a = accounts[i];
    double amount = readAmount("Amount to deposit: ", false);
    a.balance += amount;
    reportChange("Deposit successful! New balance: " + money(a.balance));
}
