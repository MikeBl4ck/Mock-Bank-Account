/******************************************************************************
Michael Black
Project : Mock Bank Account (OOP + Safe Input)
CMPS - Fall Data Structures
*******************************************************************************/

#include <iostream>
#include <string>
#include <limits>
#include <cmath>
using namespace std;

/*==========================================================
   INPUT VALIDATION HELPERS
===========================================================*/
double getSafeDouble(string prompt) {
    double x;

    while (true) {
        cout << prompt;

        if (cin >> x) {
            return x;
        }

        // Bad input -> clear & ignore
        cout << "Invalid input — please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int getSafeInt(string prompt) {
    int x;

    while (true) {
        cout << prompt;

        if (cin >> x) {
            return x;
        }

        cout << "Invalid input — please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getSafeString(string prompt) {
    string s;
    cout << prompt;
    cin >> s;
    return s;
}

/*==========================================================
   CLASS: Account
===========================================================*/
class Account {
private:
    string owner;
    double balance;
    int transactions;

public:
    Account(string name) {
        owner = name;
        balance = 0.0;
        transactions = 0;
    }

    string getOwner() const { return owner; }
    double getBalance() const { return balance; }
    int getTransactions() const { return transactions; }

    void deposit(double amount) {
        balance += amount;
        transactions++;
    }

    bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        transactions++;
        return true;
    }

    double calculateInterest(double rate, double years) const {
        return balance * pow(1 + rate, years);
    }
};


/*==========================================================
   CLASS: Menu
===========================================================*/
class Menu {
public:
    void welcomeScreen() {
        cout << "\n\n=====================================================\n";
        cout << "       Welcome to the Mock Banking System!\n";
        cout << "=====================================================\n\n";
    }

    void mainMenu(const Account &acc) {
        cout << "----------------------------------------\n";
        cout << acc.getOwner() << "'s Bank Account\n";
        cout << "----------------------------------------\n";
        cout << "Current Balance: $" << acc.getBalance() << "\n";
        cout << "Transactions: " << acc.getTransactions() << "\n";
        cout << "----------------------------------------\n";
        cout << "What would you like to do?\n";
        cout << " 1) Make a Deposit\n";
        cout << " 2) Make a Withdrawal\n";
        cout << " 3) View Balance with Interest\n";
        cout << " 4) Close Account\n";
    }
};


/*==========================================================
   CLASS: UI (runs everything)
===========================================================*/
class UI {
private:
    Account *account;
    Menu menu;

public:
    UI(Account *acc) {
        account = acc;
    }

    void run() {
        menu.welcomeScreen();

        while (true) {
            menu.mainMenu(*account);

            int choice = getSafeInt("Enter your choice (1–4): ");

            switch (choice) {
                case 1: promptDeposit(); break;
                case 2: promptWithdrawal(); break;
                case 3: promptInterest(); break;
                case 4: if (promptCloseAccount()) return; break;
                default:
                    cout << "Invalid choice — please choose 1, 2, 3, or 4.\n\n";
                    break;
            }
        }
    }

private:

    /*-----------------------------------------
        Deposit Process (SAFE)
    -----------------------------------------*/
    void promptDeposit() {
        double amount = getSafeDouble("\nEnter deposit amount: $");

        if (amount <= 0) {
            cout << "Deposit must be greater than $0.\n\n";
            return;
        }

        account->deposit(amount);
        cout << "Deposited $" << amount << ".\n";
        cout << "New Balance: $" << account->getBalance() << "\n\n";
    }

    /*-----------------------------------------
        Withdrawal Process (SAFE)
    -----------------------------------------*/
    void promptWithdrawal() {
        if (account->getBalance() <= 0) {
            cout << "\nYou cannot withdraw — your balance is $0.\n\n";
            return;
        }

        double amount = getSafeDouble("\nEnter withdrawal amount: $");

        if (amount <= 0) {
            cout << "Withdrawal must be greater than $0.\n\n";
            return;
        }

        if (!account->withdraw(amount)) {
            cout << "Error: Withdrawal exceeds balance.\n";
            cout << "Your balance: $" << account->getBalance() << "\n\n";
            return;
        }

        cout << "Withdrew $" << amount << ".\n";
        cout << "New Balance: $" << account->getBalance() << "\n\n";
    }

    /*-----------------------------------------
        Interest Calculation (SAFE)
    -----------------------------------------*/
    void promptInterest() {
        cout << "\n=== Interest Calculator ===\n";

        double rate = getSafeDouble("Enter interest rate (%): ");
        double years = getSafeDouble("Enter number of years: ");

        double result = account->calculateInterest(rate / 100.0, years);

        cout << "\nAfter " << years << " years at " << rate
             << "%, your balance will be: $" << result << "\n\n";
    }

    /*-----------------------------------------
        Close Account (SAFE)
    -----------------------------------------*/
    bool promptCloseAccount() {
        string answer = getSafeString("\nAre you sure you want to close your account? (yes/no): ");

        if (answer == "yes" || answer == "Yes") {
            cout << "\n============================================\n";
            cout << " Your account has been successfully closed.\n";
            cout << " Michael Black wishes you a great day!\n";
            cout << "============================================\n\n";
            return true;
        }

        cout << "Account not closed.\n\n";
        return false;
    }
};


/*==========================================================
   MAIN
===========================================================*/
int main() {
    string name = getSafeString("Enter the account holder’s name: ");

    Account acc(name);
    UI ui(&acc);
    ui.run();

    return 0;
}