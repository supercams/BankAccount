//
//  BankSystem.h
//  BankAccount
//
//  Created by Parchment on 2/26/26.
//

#ifndef BANK_SYSTEM_H
#define BANK_SYSTEM_H

#include <vector>
#include <string>
#include <cstdint>
#include "User.h"

class BankSystem {
private:
    std::vector<User> users;
    int currentUserIndex = -1;

    std::string dataFilePath;

    void clearAll();
    void saveToDisk() const;
    void loadFromDisk();

    int findUserIndex(const std::string& username) const;

public:
    explicit BankSystem(const std::string& filePath = "bank_data.txt");
    void save() const;

    static std::uint64_t hashPassword(const std::string& password);

    bool registerUser(const std::string& username,
                      const std::string& password,
                      double startingBalance);

    bool login(const std::string& username,
               const std::string& password);

    void logout();

    bool isLoggedIn() const;

    const User* currentUser() const;
    User* currentUser();

    void deposit(double amount);
    bool withdraw(double amount);

    void printHistory() const;
};

#endif // BANK_SYSTEM_H
