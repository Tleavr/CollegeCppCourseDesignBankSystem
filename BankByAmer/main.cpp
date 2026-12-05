// main.cpp - Module 5: program entry point and the main menu loop.
#include <iostream>
#include "bankmanager.h"
#include "input.h"

// Prints the main menu.
static void showMenu()
{
    std::cout << "\n============================================\n";
    std::cout << "     Bank Account Management System\n";
    std::cout << "============================================\n";
    std::cout << "  1. Add New Account\n";
    std::cout << "  2. Browse All Accounts\n";
    std::cout << "  3. Query Account (Search)\n";
    std::cout << "  4. Modify Account Information\n";
    std::cout << "  5. Delete Account\n";
    std::cout << "  6. Withdraw Money\n";
    std::cout << "  7. Deposit Money\n";
    std::cout << "  8. Save Accounts to File\n";
    std::cout << "  0. Exit\n";
    std::cout << "============================================\n";
}

int main()
{
    BankManager manager("accounts.txt");    // loads the saved accounts
    bool running = true;

    std::cout << "***** Welcome to the Bank Account Management System! *****\n";

    try
    {
        while (running)
        {
            showMenu();
            int choice = readMenuChoice("Please choose an option (0-8): ", 8);

            switch (choice)
            {
            case 1:
                manager.addAccount();
                break;
            case 2:
                manager.displayAll();
                break;
            case 3:
                manager.queryAccount();
                break;
            case 4:
                manager.modifyAccount();
                break;
            case 5:
                manager.deleteAccount();
                break;
            case 6:
                manager.withdrawMoney();
                break;
            case 7:
                manager.depositMoney();
                break;
            case 8:
                if (manager.saveToFile())
                {
                    std::cout << "All accounts saved to "
                        << manager.getDataFile() << " successfully!\n";
                }
                break;
            case 0:
                if (manager.saveToFile())
                {
                    std::cout
                        << "Data saved. Thank you for using the system. "
                        << "Goodbye!\n";
                    running = false;
                }
                else if (askYesNo("Saving FAILED. Exit anyway and lose "
                    "unsaved changes? (y/n): "))
                {
                    std::cout << "Goodbye!\n";
                    running = false;
                }
                break;
            }
        }
    }
    catch (const InputClosed&)
    {
        // Input stream ended (Ctrl+Z / Ctrl+D): save and leave cleanly.
        std::cout << "\nInput closed. Saving and exiting...\n";
        manager.saveToFile();
    }

    return 0;
}
