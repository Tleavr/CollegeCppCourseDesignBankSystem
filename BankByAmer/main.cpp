#include "bank.h"
#include "input.h"
#include <iostream>

using namespace std;

// Shows the menu, reads the choice, and calls the matching function.
int main()
{
    loadAccounts(); // load the saved accounts first
    cout << "*** Bank Account Management System ***\n";

    while (true)
    {
        cout << "1.Add" << endl;
        cout << "2.Browse" << endl;
        cout << "3.Query" << endl;
        cout << "4.Modify" << endl;
        cout << "5.Delete" << endl;
        cout << "6.Withdraw" << endl;
        cout << "7.Deposit" << endl;
        cout << "0.Exit" << endl;

        switch (readInt("Choose: ", 0, 7))
        {
        case 1:
            addAccount();
            break;
        case 2:
            browseAccounts();
            break;
        case 3:
            queryAccount();
            break;
        case 4:
            modifyAccount();
            break;
        case 5:
            deleteAccount();
            break;
        case 6:
            withdrawMoney();
            break;
        case 7:
            depositMoney();
            break;
        case 0:
            cout << "Goodbye!\n";
            return 0;
        }
    }
}
