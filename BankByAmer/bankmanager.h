// bankmanager.h - Module 4: the list of accounts + all menu operations + file
// storage.
// Requires C++17 (std::filesystem is used for safe saving and backups).
#pragma once
#include <string>
#include <vector>
#include "user.h"

class BankManager
{
private:
    std::vector<User> accounts;     // all accounts kept in memory
    std::string dataFile;           // text file used for saving/loading
    // true if bad lines were skipped while loading
    mutable bool backupNeeded;
    // true if the file exists but cannot be read
    bool loadFailed;

    int  findIndexByID(int accountID) const;    // index in 'accounts' or -1
    // copies file to .bak when needed
    bool createBackupIfNeeded() const;

public:
    explicit BankManager(const std::string& filename = "accounts.txt");

    // ---- menu operations ----
    void addAccount();              // menu 1: Input / Insert
    void displayAll() const;        // menu 2: Output / Browse
    void queryAccount() const;      // menu 3: Query by ID or name
    void modifyAccount();           // menu 4: Modify
    void deleteAccount();           // menu 5: Delete / Remove
    void withdrawMoney();           // menu 6: Withdraw
    void depositMoney();            // menu 7: Deposit

    // ---- file storage ----
    // menu 8: Save (also called after every change)
    bool saveToFile() const;
    bool loadFromFile();            // called once by the constructor
    const std::string& getDataFile() const;
};
