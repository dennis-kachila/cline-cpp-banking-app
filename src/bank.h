#ifndef BANK_H
#define BANK_H

#include <vector>
#include <memory>
#include <string>
#include "account.h"

class Bank {
private:
    std::string bankName;
    std::vector<std::shared_ptr<Account>> accounts;
    int nextAccountNumber;

public:
    Bank(const std::string& name);
    
    // Account management
    std::shared_ptr<Account> createAccount(const std::string& ownerName, const std::string& password);
    std::shared_ptr<Account> login(int accountNumber, const std::string& password);
    
    // Bank information
    std::string getBankName() const;
    int getNumberOfAccounts() const;
    void displayAllAccounts() const;
    
    // Find account
    std::shared_ptr<Account> findAccount(int accountNumber);
};

#endif // BANK_H
