#pragma once
#include <string>
#include <vector>
#include "user.h"

class BankManager
{
private:
    std::vector<User> accounts;     // all accounts kept in memory
    std::string dataFile;           // text file used for saving/loading
    bool backupNeeded;              // true if bad lines were skipped while loading
    bool loadFailed;                // true if the file exists but cannot be read

    int  findIndexByID(int accountID) const;    // index in 'accounts' or -1
    bool createBackupIfNeeded();                // copies file to .bak when needed
    void reportChange(const std::string& successMessage);  // save, then report
    void loadFromFile();                        // called once by the constructor

public:
    explicit BankManager(const std::string& filename = "accounts.txt");

    // ---- menu operations ----
    void addAccount();              // menu 1: Insert
    void displayAll() const;        // menu 2: Browse
    void queryAccount() const;      // menu 3: Query by ID or name
    void modifyAccount();           // menu 4: Modify
    void deleteAccount();           // menu 5: Remove
    void withdrawMoney();           // menu 6: Withdraw
    void depositMoney();            // menu 7: Deposit

    // ---- file storage ----
    bool saveToFile();              // menu 8 (also used after every change)
    const std::string& getDataFile() const;
};