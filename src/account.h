#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include "transaction.h"

class Account {
private:
    int accountNumber;
    std::string ownerName;
    std::string password;
    double balance;
    std::vector<Transaction> transactions;

public:
    Account(int accNum, const std::string& name, const std::string& pass);
    
    // Getters
    int getAccountNumber() const;
    std::string getOwnerName() const;
    double getBalance() const;
    const std::vector<Transaction>& getTransactions() const;
    
    // Account operations
    bool authenticate(const std::string& pass) const;
    bool deposit(double amount, const std::string& description = "");
    bool withdraw(double amount, const std::string& description = "");
    void displayTransactionHistory() const;
};

#endif // ACCOUNT_H
