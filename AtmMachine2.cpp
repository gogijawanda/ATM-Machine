#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Account {
    int pin;
    string name;
    float balance;
    vector<string> history;
};

class ATM {
private:
    vector<Account> accounts;
    Account* currentUser = nullptr;

public:
    ATM() {
        loadAccounts();

        cout << "=============================" << endl;
        cout << "         ATM SYSTEM          " << endl;
        cout << "=============================" << endl;

        int attempts = 0;
        int enteredPin;
        bool loggedIn = false;

        while (attempts < 3 && !loggedIn) {
            cout << "Enter your PIN: ";
            cin >> enteredPin;

            for (auto &acc : accounts) {
                if (acc.pin == enteredPin) {
                    currentUser = &acc;
                    loggedIn = true;
                    break;
                }
            }

            if (!loggedIn) {
                attempts++;
                cout << "Invalid PIN! (" << 3 - attempts << " attempts left)" << endl;
            }
        }

        if (!loggedIn) {
            cout << "Too many failed attempts. Exiting for security reasons." << endl;
            return;
        }

        cout << "\nWelcome, " << currentUser->name << "!" << endl;
        menu();
    }

    void menu() {
        int choice;
        do {
            cout << "\n=============================" << endl;
            cout << "1. Check Balance" << endl;
            cout << "2. Withdraw Money" << endl;
            cout << "3. Deposit Money" << endl;
            cout << "4. View Transaction History" << endl;
            cout << "5. View Account Details" << endl;
            cout << "6. Change PIN" << endl;
            cout << "7. Exit" << endl;
            cout << "=============================" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            cout << endl;

            switch (choice) {
                case 1:
                    checkBalance();
                    break;
                case 2:
                    withdrawMoney();
                    break;
                case 3:
                    depositMoney();
                    break;
                case 4:
                    viewHistory();
                    break;
                case 5:
                    viewAccountDetails();
                    break;
                case 6:
                    changePin();
                    break;
                case 7:
                    saveAccounts();
                    cout << "Thank you for using the ATM!" << endl;
                    break;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        } while (choice != 7);
    }

    void checkBalance() {
        cout << fixed << setprecision(2);
        cout << "Your current balance is: Rs. " << currentUser->balance << endl;
    }

    void withdrawMoney() {
        float amount;
        cout << "Enter amount to withdraw: Rs. ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid amount!" << endl;
        } else if (amount > currentUser->balance) {
            cout << "Insufficient balance!" << endl;
        } else {
            currentUser->balance -= amount;
            cout << "Withdrawal successful!" << endl;
            currentUser->history.push_back("Withdrawn Rs. " + to_string((int)amount));
        }
    }

    void depositMoney() {
        float amount;
        cout << "Enter amount to deposit: Rs. ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid amount!" << endl;
        } else {
            currentUser->balance += amount;
            cout << "Deposit successful!" << endl;
            currentUser->history.push_back("Deposited Rs. " + to_string((int)amount));
        }
    }

    void viewHistory() {
        cout << "---- Transaction History ----" << endl;
        if (currentUser->history.empty()) {
            cout << "No transactions yet." << endl;
        } else {
            for (auto &t : currentUser->history) {
                cout << t << endl;
            }
        }
    }

    void viewAccountDetails() {
        cout << "---- Account Details ----" << endl;
        cout << "Account Holder: " << currentUser->name << endl;
        cout << "PIN: " << currentUser->pin << endl;
        cout << fixed << setprecision(2);
        cout << "Balance: Rs. " << currentUser->balance << endl;
    }

    // New Feature: Change PIN
    void changePin() {
        int oldPin, newPin, confirmPin;

        cout << "Enter your current PIN: ";
        cin >> oldPin;

        if (oldPin != currentUser->pin) {
            cout << "Incorrect current PIN!" << endl;
            return;
        }

        cout << "Enter new PIN: ";
        cin >> newPin;
        cout << "Confirm new PIN: ";
        cin >> confirmPin;

        if (newPin != confirmPin) {
            cout << "PINs do not match! Try again." << endl;
            return;
        }

        currentUser->pin = newPin;
        saveAccounts();
        cout << "PIN changed successfully!" << endl;
    }

    // Save account balances & PINs to file
    void saveAccounts() {
        ofstream file("accounts.txt");
        for (auto &acc : accounts) {
            file << acc.pin << " " << acc.name << " " << acc.balance << endl;
        }
        file.close();
    }

    // Load accounts from file or create defaults
    void loadAccounts() {
        ifstream file("accounts.txt");
        if (!file) {
            accounts.push_back({1256, "Gurwinder", 5000.0});
            accounts.push_back({1111, "Suman", 2500.0});
            accounts.push_back({2222, "Gautami", 1000.0});
            saveAccounts();
        } else {
            Account acc;
            while (file >> acc.pin >> acc.name >> acc.balance) {
                accounts.push_back(acc);
            }
        }
        file.close();
    }
};

// Main Function
int main() {
    ATM atm;
    return 0;
}
