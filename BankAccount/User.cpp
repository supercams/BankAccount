//  User.cpp
//  BankAccount
//
//  Created by Parchment on 2/26/26.
//

#include "User.h"

User::User(const std::string& username, std::uint64_t passwordHash, double startingBalance)
    : username(username), passwordHash(passwordHash), balance(startingBalance) {}

const std::string& User::getUsername() const {
    return username;
}

bool User::checkPassword(std::uint64_t hash) const {
    return passwordHash == hash;
}

double User::getBalance() const {
    return balance;
}

void User::deposit(double amount) {
    balance += amount;
    addHistory("Deposited: " + std::to_string(amount));
}

bool User::withdraw(double amount) {
    if (amount > balance) {
        return false;
    }
    balance -= amount;
    addHistory("Withdrew: " + std::to_string(amount));
    return true;
}

void User::addHistory(const std::string& record) {
    history.push_back(record);
}

const std::vector<std::string>& User::getHistory() const {
    return history;
}

std::uint64_t User::getPasswordHashForStorage() const {
    return passwordHash;
}

void User::appendHistoryFromDisk(const std::string& record) {
    history.push_back(record);
}
