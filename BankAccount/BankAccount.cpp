//
//  Untitled.h
//  BankAccount
//
//  Created by Parchment on 2/25/26.
//
#include "BankAccount.h"
#include <iostream>

using namespace std;

BankAccount::BankAccount(string name, double startingBalance):
     owner(name), balance(startingBalance) {}

void BankAccount::deposit(double amount) {
    balance += amount;
}

void BankAccount::withdraw(double amount){
    if (amount <= balance) {
        balance -= amount;
    } else {
        cout << "insufficient funds\n";
    }
}

double BankAccount::getBalance() const {
    return balance;
}

string BankAccount::getOwner() const {
    return owner;
}
