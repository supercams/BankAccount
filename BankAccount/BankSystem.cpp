#include "BankSystem.h"
#include <iostream>
#include <cstdint>
#include <fstream>
#include <limits>

using namespace std;

BankSystem::BankSystem(const string& filePath)
    : dataFilePath(filePath) {
    loadFromDisk();
}

void BankSystem::save() const {
    saveToDisk();
}

void BankSystem::clearAll() {
    users.clear();
    currentUserIndex = -1;
}

// File format (plain text):
// BANKSYS_V1
// <userCount>
// For each user:
// <username>
// <passwordHash>
// <balance>
// <historyCount>
// <history line 1>
// ...
// <history line N>
void BankSystem::saveToDisk() const {
    ofstream out(dataFilePath);
    if (!out.is_open()) {
        cerr << "Could not open data file for writing: " << dataFilePath << "\n";
        return;
    }

    out << "BANKSYS_V1\n";
    out << users.size() << "\n";

    for (const auto& u : users) {
        out << u.getUsername() << "\n";
        out << u.getPasswordHashForStorage() << "\n";
        out << u.getBalance() << "\n";

        const auto& hist = u.getHistory();
        out << hist.size() << "\n";
        for (const auto& line : hist) {
            out << line << "\n";
        }
    }
}

void BankSystem::loadFromDisk() {
    ifstream in(dataFilePath);
    if (!in.is_open()) {
        // First run: no file yet. That's OK.
        return;
    }

    string header;
    getline(in, header);
    if (header != "BANKSYS_V1") {
        // Unknown/old format; ignore.
        return;
    }

    size_t userCount = 0;
    in >> userCount;
    in.ignore(numeric_limits<streamsize>::max(), '\n');

    clearAll();
    users.reserve(userCount);

    for (size_t i = 0; i < userCount; i++) {
        string username;
        getline(in, username);

        uint64_t passHash = 0;
        in >> passHash;
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        double balance = 0.0;
        in >> balance;
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        size_t histCount = 0;
        in >> histCount;
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        users.emplace_back(username, passHash, balance);

        for (size_t h = 0; h < histCount; h++) {
            string line;
            getline(in, line);
            // Add history back onto the user
            users.back().appendHistoryFromDisk(line);
        }
    }

    currentUserIndex = -1;
}

uint64_t BankSystem::hashPassword(const string& password) {
    uint64_t h = 1469598103934665603ULL; // FNV offset basis
    for (unsigned char c : password) {
        h ^= c;
        h *= 1099511628211ULL; // FNV prime
    }
    return h;
}

int BankSystem::findUserIndex(const string& username) const {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i].getUsername() == username) return i;
    }
    return -1;
}

bool BankSystem::registerUser(const string& username, const string& password, double startingBalance) {
    if (username.empty()) return false;
    if (findUserIndex(username) != -1) return false; // already exists
    if (startingBalance < 0) return false;

    users.emplace_back(username, hashPassword(password), startingBalance);
    saveToDisk();
    return true;
}

bool BankSystem::login(const string& username, const string& password) {
    int idx = findUserIndex(username);
    if (idx == -1) return false;

    uint64_t inputHash = hashPassword(password);
    if (!users[idx].checkPassword(inputHash)) return false;

    currentUserIndex = idx;
    return true;
}

void BankSystem::logout() {
    currentUserIndex = -1;
}

bool BankSystem::isLoggedIn() const {
    return currentUserIndex >= 0 && currentUserIndex < (int)users.size();
}

const User *BankSystem::currentUser() const {
    if (!isLoggedIn()) return nullptr;
    return &users[currentUserIndex];
}

User *BankSystem::currentUser() {
    if (!isLoggedIn()) return nullptr;
    return &users[currentUserIndex];
}

void BankSystem::deposit(double amount) {
    if (!isLoggedIn() || amount <= 0) return;
    users[currentUserIndex].deposit(amount);
    saveToDisk();
}

bool BankSystem::withdraw(double amount) {
    if (!isLoggedIn() || amount <= 0) return false;
    bool ok = users[currentUserIndex].withdraw(amount);
    if (ok) saveToDisk();
    return ok;
}

void BankSystem::printHistory() const {
    if (!isLoggedIn()) return;
    const auto& hist = users[currentUserIndex].getHistory();
    if (hist.empty()) {
        cout << "No transactions yet.\n";
        return;
    }
    for (const auto& line : hist) cout << line << "\n";
}
