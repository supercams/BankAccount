#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <string>

class BankAccount {
private:
    std::string owner;
    double balance;
    
public:
    BankAccount(std::string name, double startingBalance);
    
    void deposit(double amount);
    void withdraw(double amount);
    double getBalance() const;
    std::string getOwner() const;
};

#endif
