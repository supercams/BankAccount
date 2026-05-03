//
//  main.cpp
//  BankAccount
//
//  Created by Parchment on 2/25/26.
//

#include <iostream>
#include <limits>
#include <string>
#include "BankSystem.h"

using namespace std;

static void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static double getPositiveDouble(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        cin >> x;

        if (cin.fail()) {
            cout << "Invalid number.\n";
            clearBadInput();
            continue;
        }
        clearBadInput();

        if (x > 0) return x;
        cout << "Must be > 0.\n";
    }
}

int main() {
    BankSystem bank("bank_data.txt");

    while (true) {
        if (!bank.isLoggedIn()) {
            cout << "\n=== Welcome ===\n";
            cout << "1) Register\n";
            cout << "2) Login\n";
            cout << "3) Quit\n";
            cout << "Choose: ";

            int choice;
            cin >> choice;

            if (cin.fail()) { clearBadInput(); continue; }
            clearBadInput();

            if (choice == 1) {
                string user, pass;
                cout << "Create username: ";
                getline(cin, user);
                cout << "Create password: ";
                getline(cin, pass);
                double start = getPositiveDouble("Starting balance: ");

                if (bank.registerUser(user, pass, start)) cout << "Account created!\n";
                else cout << "Registration failed (username taken / invalid input).\n";
            }
            else if (choice == 2) {
                string user, pass;
                cout << "Username: ";
                getline(cin, user);
                cout << "Password: ";
                getline(cin, pass);

                if (bank.login(user, pass)) cout << "Login successful.\n";
                else cout << "Login failed.\n";
            }
            else if (choice == 3) {
                bank.save();
                break;
            }
        } else {
            const User* u = bank.currentUser();
            cout << "\n=== Banking Menu (" << u->getUsername() << ") ===\n";
            cout << "Balance: $" << u->getBalance() << "\n";
            cout << "1) Deposit\n";
            cout << "2) Withdraw\n";
            cout << "3) History\n";
            cout << "4) Logout\n";
            cout << "Choose: ";

            int choice;
            cin >> choice;

            if (cin.fail()) { clearBadInput(); continue; }
            clearBadInput();

            if (choice == 1) {
                double amt = getPositiveDouble("Deposit amount: ");
                bank.deposit(amt);
            }
            else if (choice == 2) {
                double amt = getPositiveDouble("Withdraw amount: ");
                if (!bank.withdraw(amt)) cout << "Insufficient funds.\n";
            }
            else if (choice == 3) {
                bank.printHistory();
            }
            else if (choice == 4) {
                bank.logout();
                cout << "Logged out.\n";
            }
        }
    }

    bank.save();
    cout << "Goodbye!\n";
    return 0;
}
