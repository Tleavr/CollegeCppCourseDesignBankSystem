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

// Number of characters shown on screen. UTF-8 continuation bytes (10xxxxxx)
// are not counted, so Arabic and other multi-byte names align correctly.
static size_t displayWidth(const std::string& text)
{
    size_t width = 0;
    for (unsigned char c : text)
    {
        if ((c & 0xC0) != 0x80)
        {
            width++;
        }
    }
    return width;
}

// Pads text with spaces on the right (left-aligned column).
static std::string padRight(const std::string& text, size_t width)
{
    size_t w = displayWidth(text);
    return w >= width ? text : text + std::string(width - w, ' ');
}

// Pads text with spaces on the left (right-aligned column).
static std::string padLeft(const std::string& text, size_t width)
{
    size_t w = displayWidth(text);
    return w >= width ? text : std::string(width - w, ' ') + text;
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

// Saves the data, then prints the success message or a warning.
void BankManager::reportChange(const std::string& successMessage)
{
    if (saveToFile())
    {
        std::cout << successMessage << "\n";
    }
    else
    {
        std::cout << "Warning: change made in memory but NOT saved to disk!\n";
    }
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
    reportChange("Account added and saved successfully!");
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
        widthName = std::max(widthName, displayWidth(acc.getUserName()));
        widthBank = std::max(widthBank, displayWidth(acc.getBankName()));
        widthBalance = std::max(widthBalance, acc.getBalanceString().size());
    }
    widthID += 2;
    widthName += 2;
    widthBank += 2;
    widthBalance += 2;

    std::cout
        << padRight("Account ID", widthID)
        << padRight("Account Name", widthName)
        << padRight("Bank Name", widthBank)
        << padLeft("Balance", widthBalance) << "\n";
    std::cout
        << std::string(widthID + widthName + widthBank + widthBalance, '-')
        << "\n";

    for (const auto& acc : accounts)
    {
        std::cout
            << padRight(std::to_string(acc.getAccountID()), widthID)
            << padRight(acc.getUserName(), widthName)
            << padRight(acc.getBankName(), widthBank)
            << padLeft(acc.getBalanceString(), widthBalance) << "\n";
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
    std::cout << "2. Search by Account Holder Name "
        << "(not case-sensitive, partial match)\n";
    int choice = readMenuChoice("Choose search method (1-2, 0 to cancel): ", 2);

    if (choice == 0)
    {
        std::cout << "Search cancelled.\n";
    }
    else if (choice == 1)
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
    else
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

    User& acc = accounts[index];
    std::cout << "\nCurrent Information:\n";
    acc.display();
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
        acc.setBankName(newBank);
    }
    if (!newName.empty())
    {
        acc.setUserName(newName);
    }
    if (newBalance)
    {
        acc.setBalanceCents(*newBalance);   // value was already validated
    }

    reportChange("Account updated successfully!");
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
        reportChange("Account deleted successfully!");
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

    User& acc = accounts[index];
    std::cout << "Current Balance: " << acc.getBalanceString() << "\n";
    long long amount = readMoney("Enter amount to withdraw: ");

    if (amount == 0)    // readMoney never returns a negative value
    {
        std::cout << "Withdrawal failed! Amount must be greater than zero.\n";
    }
    else if (!acc.withdraw(amount))
    {
        std::cout << "Withdrawal failed! Insufficient funds.\n";
    }
    else
    {
        reportChange("Withdrawal successful! New Balance: "
            + acc.getBalanceString());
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

    User& acc = accounts[index];
    std::cout << "Current Balance: " << acc.getBalanceString() << "\n";
    long long amount = readMoney("Enter amount to deposit: ");

    if (amount == 0)    // readMoney never returns a negative value
    {
        std::cout << "Deposit failed! Amount must be greater than zero.\n";
    }
    else if (!acc.deposit(amount))
    {
        std::cout << "Deposit failed! The balance would exceed the maximum "
            << "allowed (" << Money::format(Money::MAX_CENTS) << ").\n";
    }
    else
    {
        reportChange("Deposit successful! New Balance: "
            + acc.getBalanceString());
    }
}

// ======================= file storage =======================

// Copies the original file to "<file>.bak" once, before the first save that
// follows a load which skipped bad lines. Returns false if the copy failed.
bool BankManager::createBackupIfNeeded()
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
// half-written accounts file.
bool BankManager::saveToFile()
{
    if (loadFailed)
    {
        std::cerr << "Error: the data file could not be read at startup, "
            << "so saving is disabled to avoid overwriting it.\n";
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
            std::cerr << "Error: failed while writing \"" << tempPath << "\".\n";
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
void BankManager::loadFromFile()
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
        return;                     // a missing file is normal on the first run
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
        else if (trim(fields[0]).size() > 40 || trim(fields[1]).size() > 40)
        {
            problem = "has a bank/user name longer than 40 characters";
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
                << "\" " << problem << " and was skipped.\n";
            backupNeeded = true;
            continue;
        }

        accounts.emplace_back(trim(fields[0]), trim(fields[1]), id, cents);
    }
}