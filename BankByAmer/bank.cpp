#include "bank.h"
#include "input.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

vector<Account> accounts;
static const string FILE_NAME = "accounts.txt";

// Formats a balance in cents with exactly 2 decimals, e.g. 15050 -> "150.50".
static string money(long long cents)
{
    ostringstream out;
    out << cents / 100 << '.' << setw(2) << setfill('0') << cents % 100;
    return out.str();
}

// Prints one account in one line.
static void showAccount(const Account& a)
{
    cout << "ID: " << a.id << " | Bank: " << a.bank << " | Name: " << a.name
        << " | Balance: " << money(a.balance) << "\n";
}

// ======================= file storage =======================

// Reads accounts.txt. Lines starting with '#' and blank lines are ignored.
// Bad lines, unusable balances and duplicate IDs are skipped, counted, and reported with a warning.
void loadAccounts()
{
    accounts.clear(); // start from an empty list
    ifstream in(FILE_NAME);
    string line;
    int rejected = 0; // number of invalid lines skipped
    while (getline(in, line))
    {
        if (trim(line).empty() || line[0] == '#')
        {
            continue; // comment or blank line: ignored silently
        }
        stringstream ss(line);
        string id, bal;
        Account a;
        a.balance = 0;
        bool valid = false;
        if (getline(ss, id, ',') && getline(ss, a.bank, ',') && getline(ss, a.name, ',') &&
            getline(ss, bal))
        {
            // The ID must be only digits (at most 9), so "12abc" is rejected instead of read as 12.
            string idText = trim(id);
            bool digitsOnly = !idText.empty() && idText.size() <= 9 &&
                all_of(idText.begin(), idText.end(), [](unsigned char c) { return isdigit(c); });
            if (digitsOnly)
            {
                a.id = stoi(idText); // at most 9 digits, so stoi cannot throw
                valid = a.id > 0 && !trim(a.bank).empty() && !trim(a.name).empty() &&
                    parseAmount(trim(bal), a.balance) && findAccount(a.id) == -1; // no duplicate IDs
            }
        }
        if (valid)
        {
            accounts.push_back(a);
        }
        else
        {
            rejected++;
        }
    }
    if (rejected > 0)
    {
        cout << "Warning: " << rejected << " invalid line(s) in " << FILE_NAME
            << " were skipped. They will be REMOVED the next time the file is saved.\n"
            << "Edit the file only through this program.\n";
    }
}

// Writes all accounts to the file, with a note at the top. Returns false if the write failed.
bool saveAccounts()
{
    ofstream out(FILE_NAME);
    if (!out)
    {
        return false;
    }
    out << "# Bank accounts file. Do not edit by hand: use the program menus.\n";
    out << "# Format per line: id,bank,name,balance. Invalid lines are skipped and removed on save.\n";
    for (const Account& a : accounts)
    {
        out << a.id << ',' << a.bank << ',' << a.name << ',' << money(a.balance) << '\n';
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
    long long balance = readAmount("Initial balance: ", true);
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
    long long balance = readOptionalAmount("New balance (" + money(a.balance) + "): ");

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
    long long amount = readAmount("Amount to withdraw: ", false);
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
    long long amount = readAmount("Amount to deposit: ", false);
    a.balance += amount;
    reportChange("Deposit successful! New balance: " + money(a.balance));
}