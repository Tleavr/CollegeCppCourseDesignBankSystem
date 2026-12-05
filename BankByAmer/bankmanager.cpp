// bankmanager.cpp - implementation of the account manager.
#include "bankmanager.h"
#include "input.h"
#include "money.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <optional>
#include <unordered_set>

namespace fs = std::filesystem;

// Splits a line at every comma and keeps empty fields (so a missing field is
// detected).
static std::vector<std::string> splitCSV(const std::string& line)
{
    std::vector<std::string> fields;
    size_t start = 0;

    while (true)
    {
        size_t comma = line.find(',', start);
        if (comma == std::string::npos)
        {
            fields.push_back(line.substr(start));
            break;
        }
        fields.push_back(line.substr(start, comma - start));
        start = comma + 1;
    }
    return fields;
}

// ======================= constructor / helpers =======================

BankManager::BankManager(const std::string& filename)
    : dataFile(filename), backupNeeded(false), loadFailed(false)
{
    loadFromFile();     // accounts saved last time are loaded automatically
}

const std::string& BankManager::getDataFile() const
{
    return dataFile;
}

int BankManager::findIndexByID(int accountID) const
{
    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].getAccountID() == accountID)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ======================= menu 1: add =======================

void BankManager::addAccount()
{
    std::cout << "\n--- Add New Bank Account ---\n";
    int id = readPositiveID("Enter Account ID: ");

    if (findIndexByID(id) != -1)
    {
        std::cout << "Error: Account ID " << id
            << " already exists! Account ID must be unique.\n";
        return;
    }

    std::string bank = readName("Enter Bank Name: ");
    std::string name = readName("Enter Account Holder Name: ");
    long long balance = readMoney("Enter Initial Balance: ");

    accounts.emplace_back(bank, name, id, balance);

    if (saveToFile())
    {
        std::cout << "Account added and saved successfully!\n";
    }
    else
    {
        std::cout
            << "Warning: account added in memory but NOT saved "
            << "to disk!\n";
    }
}

// ======================= menu 2: browse =======================

void BankManager::displayAll() const
{
    std::cout << "\n--- All Bank Accounts ---\n";
    if (accounts.empty())
    {
        std::cout << "No accounts found.\n";
        return;
    }

    // Column widths grow with the data so the table is always aligned.
    size_t widthID = std::string("Account ID").size();
    size_t widthName = std::string("Account Name").size();
    size_t widthBank = std::string("Bank Name").size();
    size_t widthBalance = std::string("Balance").size();

    for (const auto& acc : accounts)
    {
        widthID = std::max(widthID, std::to_string(acc.getAccountID()).size());
        widthName = std::max(widthName, acc.getUserName().size());
        widthBank = std::max(widthBank, acc.getBankName().size());
        widthBalance = std::max(widthBalance, acc.getBalanceString().size());
    }
    widthID += 2;
    widthName += 2;
    widthBank += 2;
    widthBalance += 2;

    std::cout << std::left
        << std::setw(widthID) << "Account ID"
        << std::setw(widthName) << "Account Name"
        << std::setw(widthBank) << "Bank Name"
        << std::right << std::setw(widthBalance) << "Balance" << "\n";
    std::cout
        << std::string(widthID + widthName + widthBank + widthBalance,
            '-')
        << "\n";

    for (const auto& acc : accounts)
    {
        std::cout << std::left
            << std::setw(widthID) << acc.getAccountID()
            << std::setw(widthName) << acc.getUserName()
            << std::setw(widthBank) << acc.getBankName()
            << std::right << std::setw(widthBalance)
            << acc.getBalanceString() << "\n";
    }
    std::cout << "\nTotal accounts: " << accounts.size() << "\n";
}

// ======================= menu 3: query =======================

void BankManager::queryAccount() const
{
    std::cout << "\n--- Query Account ---\n";
    if (accounts.empty())
    {
        std::cout << "No accounts available to search.\n";
        return;
    }

    std::cout << "1. Search by Account ID\n";
    std::cout
        << "2. Search by Account Holder Name "
        << "(not case-sensitive, partial match)\n";
    int choice = -1;
    parseInt(trim(readLine("Choose search method (1-2): ")), choice);

    if (choice == 1)
    {
        int id = readPositiveID("Enter Account ID to search: ");
        int index = findIndexByID(id);

        if (index != -1)
        {
            std::cout << "\nAccount Found:\n";
            accounts[index].display();
        }
        else
        {
            std::cout << "No account found with ID " << id << ".\n";
        }
    }
    else if (choice == 2)
    {
        std::string name = readName("Enter Account Holder Name to search: ");
        std::string wanted = toLower(name);
        int count = 0;

        for (const auto& acc : accounts)
        {
            if (toLower(acc.getUserName()).find(wanted) != std::string::npos)
            {
                if (count == 0)
                {
                    std::cout << "\nMatching Account(s):\n";
                }
                acc.display();
                std::cout << "------------------------\n";
                count++;
            }
        }

        if (count == 0)
        {
            std::cout << "No account found for \"" << name << "\".\n";
        }
        else
        {
            std::cout << count << " account(s) found.\n";
        }
    }
    else
    {
        std::cout << "Invalid choice.\n";
    }
}

// ======================= menu 4: modify =======================

void BankManager::modifyAccount()
{
    std::cout << "\n--- Modify Account Information ---\n";
    int id = readPositiveID("Enter Account ID to modify: ");
    int index = findIndexByID(id);

    if (index == -1)
    {
        std::cout << "Account ID " << id << " not found.\n";
        return;
    }

    std::cout << "\nCurrent Information:\n";
    accounts[index].display();
    std::cout << "\n(Press Enter to keep the current value)\n";

    std::string newBank = readOptionalName("Enter New Bank Name: ");
    std::string newName = readOptionalName("Enter New Account Holder Name: ");
    std::optional<long long> newBalance =
        readOptionalMoney("Enter New Balance: ");

    if (newBank.empty() && newName.empty() && !newBalance)
    {
        std::cout << "Nothing changed.\n";
        return;
    }

    if (!newBank.empty())
    {
        accounts[index].setBankName(newBank);
    }
    if (!newName.empty())
    {
        accounts[index].setUserName(newName);
    }
    if (newBalance)
    {
        accounts[index].setBalanceCents(*newBalance);
    }

    if (saveToFile())
    {
        std::cout << "Account updated successfully!\n";
    }
    else
    {
        std::cout
            << "Warning: account updated in memory but NOT saved "
            << "to disk!\n";
    }
}

// ======================= menu 5: delete =======================

void BankManager::deleteAccount()
{
    std::cout << "\n--- Delete Account ---\n";
    int id = readPositiveID("Enter Account ID to delete: ");
    int index = findIndexByID(id);

    if (index == -1)
    {
        std::cout << "Account ID " << id << " not found.\n";
        return;
    }

    std::cout << "\nAccount to be deleted:\n";
    accounts[index].display();

    if (askYesNo("Are you sure you want to delete this account? (y/n): "))
    {
        accounts.erase(accounts.begin() + index);

        if (saveToFile())
        {
            std::cout << "Account deleted successfully!\n";
        }
        else
        {
            std::cout
                << "Warning: account deleted in memory but NOT saved "
                << "to disk!\n";
        }
    }
    else
    {
        std::cout << "Deletion cancelled.\n";
    }
}

// ======================= menu 6: withdraw =======================

void BankManager::withdrawMoney()
{
    std::cout << "\n--- Withdraw Money ---\n";
    int id = readPositiveID("Enter Account ID: ");
    int index = findIndexByID(id);

    if (index == -1)
    {
        std::cout << "Account ID " << id << " not found.\n";
        return;
    }

    std::cout << "Current Balance: " << accounts[index].getBalanceString()
        << "\n";
    long long amount = readMoney("Enter amount to withdraw: ");

    if (amount <= 0)
    {
        std::cout << "Withdrawal failed! Amount must be greater than zero.\n";
    }
    else if (amount > accounts[index].getBalanceCents())
    {
        std::cout << "Withdrawal failed! Insufficient funds.\n";
    }
    else
    {
        accounts[index].withdraw(amount);
        std::cout << "Withdrawal successful! New Balance: "
            << accounts[index].getBalanceString() << "\n";

        if (!saveToFile())
        {
            std::cout
                << "Warning: transaction done in memory but NOT saved "
                << "to disk!\n";
        }
    }
}

// ======================= menu 7: deposit =======================

void BankManager::depositMoney()
{
    std::cout << "\n--- Deposit Money ---\n";
    int id = readPositiveID("Enter Account ID: ");
    int index = findIndexByID(id);

    if (index == -1)
    {
        std::cout << "Account ID " << id << " not found.\n";
        return;
    }

    std::cout << "Current Balance: " << accounts[index].getBalanceString()
        << "\n";
    long long amount = readMoney("Enter amount to deposit: ");

    if (amount <= 0)
    {
        std::cout << "Deposit failed! Amount must be greater than zero.\n";
    }
    else if (accounts[index].deposit(amount))
    {
        std::cout << "Deposit successful! New Balance: "
            << accounts[index].getBalanceString() << "\n";

        if (!saveToFile())
        {
            std::cout
                << "Warning: transaction done in memory but NOT saved "
                << "to disk!\n";
        }
    }
    else
    {
        std::cout
            << "Deposit failed! The balance would exceed the maximum "
            << "allowed ("
            << Money::format(Money::MAX_CENTS) << ").\n";
    }
}

// ======================= file storage =======================

// Copies the original file to "<file>.bak" once, before the first save that
// follows a load which skipped bad lines. Returns false if the copy failed.
bool BankManager::createBackupIfNeeded() const
{
    if (!backupNeeded)
    {
        return true;
    }

    std::error_code ec;
    if (!fs::exists(dataFile, ec))
    {
        backupNeeded = false;
        return true;
    }

    std::string backupPath = dataFile + ".bak";
    fs::copy_file(dataFile, backupPath,
        fs::copy_options::overwrite_existing, ec);
    if (ec)
    {
        std::cerr << "Error: could not create backup \"" << backupPath
            << "\". Save aborted to protect the original file.\n";
        return false;
    }

    std::cout << "[Notice] Original file backed up to \"" << backupPath
        << "\" before saving.\n";
    backupNeeded = false;
    return true;
}

// Safe save: write everything to a temporary file first, check that the write
// worked, and only then replace the real file. A crash can never leave a
// half-written accounts.txt.
bool BankManager::saveToFile() const
{
    if (loadFailed)
    {
        std::cerr
            << "Error: the data file could not be read at startup, "
            << "so saving is "
            "disabled to avoid overwriting it.\n";
        return false;
    }
    if (!createBackupIfNeeded())
    {
        return false;
    }

    std::string tempPath = dataFile + ".tmp";
    {
        std::ofstream fout(tempPath, std::ios::trunc);
        if (!fout.is_open())
        {
            std::cerr << "Error: unable to open \"" << tempPath
                << "\" for writing.\n";
            return false;
        }

        for (const auto& acc : accounts)
        {
            fout << acc.toFileLine() << "\n";
        }
        fout.flush();

        if (!fout)
        {
            std::cerr << "Error: failed while writing \"" << tempPath
                << "\".\n";
            return false;
        }
    }   // the file is closed here

    std::error_code ec;
    fs::rename(tempPath, dataFile, ec);
    if (ec)
    {
        std::cerr << "Error: could not replace \"" << dataFile << "\": "
            << ec.message() << "\n";
        fs::remove(tempPath, ec);
        return false;
    }
    return true;
}

// Loads the file line by line. A line is accepted only if it has exactly four
// fields, non-empty names, a positive integer ID, a valid balance and an ID
// that was not used before. Bad lines are reported and skipped.
bool BankManager::loadFromFile()
{
    std::ifstream fin(dataFile);
    if (!fin.is_open())
    {
        std::error_code ec;
        if (fs::exists(dataFile, ec))
        {
            loadFailed = true;      // exists but unreadable: never overwrite it
            std::cerr << "[Error] Cannot read \"" << dataFile
                << "\". Saving is disabled to protect your data.\n";
        }
        return false;               // a missing file is normal on the first run
    }

    loadFailed = false;
    accounts.clear();
    backupNeeded = false;

    std::unordered_set<int> usedIDs;
    std::string line;
    int lineNumber = 0;

    while (std::getline(fin, line))
    {
        lineNumber++;

        // Remove the invisible UTF-8 marker that some editors put at the file
        // start.
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0)
        {
            line.erase(0, 3);
        }
        if (trim(line).empty())
        {
            continue;               // ignore blank lines
        }

        std::vector<std::string> fields = splitCSV(line);
        const char* problem = nullptr;
        int id = 0;
        long long cents = 0;

        if (fields.size() != 4)
        {
            problem = "is malformed";
        }
        else if (trim(fields[0]).empty() || trim(fields[1]).empty())
        {
            problem = "has an empty bank/user name";
        }
        else if (!parseInt(trim(fields[2]), id)
            || !Money::parse(trim(fields[3]), cents))
        {
            problem = "contains invalid numeric data";
        }
        else if (id <= 0)
        {
            problem = "has an invalid Account ID";
        }
        else if (!usedIDs.insert(id).second)
        {
            problem = "has a duplicate Account ID";
        }

        if (problem != nullptr)
        {
            std::cerr << "[Warning] Line " << lineNumber << " in \"" << dataFile
                << "\" "
                << problem << " and was skipped.\n";
            backupNeeded = true;
            continue;
        }

        accounts.emplace_back(trim(fields[0]), trim(fields[1]), id, cents);
    }
    return true;
}
