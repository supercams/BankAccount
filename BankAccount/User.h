//
//  BankAccount
//
//  Created by Parchment on 2/26/26.
//
#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <cstdint>


class User {
private:
    std::string username;
    std::uint64_t passwordHash;
    double balance;
    std::vector<std::string> history;
    
    void addHistory(const std::string& record);

public:
    User(const std::string& uname, std::uint64_t passHash, double startingBalance);

    const std::string& getUsername() const;
    double getBalance() const;

    bool checkPassword(std::uint64_t passHash) const;
    void deposit(double amount);
    bool withdraw(double amount);

    std::uint64_t getPasswordHashForStorage() const;
    void appendHistoryFromDisk(const std::string& record);

    const std::vector<std::string>& getHistory() const;
};

#endif // USER_H
