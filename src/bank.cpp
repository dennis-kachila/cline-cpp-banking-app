#include "bank.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

Bank::Bank(const std::string& name) : bankName(name), nextAccountNumber(1000) {}

std::shared_ptr<Account> Bank::createAccount(const std::string& ownerName, const std::string& password) {
    int accountNumber = nextAccountNumber++;
    auto account = std::make_shared<Account>(accountNumber, ownerName, password);
    accounts.push_back(account);
    
    std::cout << "Account created successfully!" << std::endl;
    std::cout << "Account Number: " << accountNumber << std::endl;
    std::cout << "Owner: " << ownerName << std::endl;
    
    return account;
}

std::shared_ptr<Account> Bank::login(int accountNumber, const std::string& password) {
    auto account = findAccount(accountNumber);
    
    if (!account) {
        std::cout << "Error: Account not found." << std::endl;
        return nullptr;
    }
    
    if (!account->authenticate(password)) {
        std::cout << "Error: Incorrect password." << std::endl;
        return nullptr;
    }
    
    std::cout << "Login successful. Welcome, " << account->getOwnerName() << "!" << std::endl;
    return account;
}

std::string Bank::getBankName() const {
    return bankName;
}

int Bank::getNumberOfAccounts() const {
    return accounts.size();
}

void Bank::displayAllAccounts() const {
    std::cout << "\n===== All Accounts =====" << std::endl;
    std::cout << std::left << std::setw(15) << "Account Number" 
              << std::setw(20) << "Owner Name" 
              << "Balance" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    
    for (const auto& account : accounts) {
        std::cout << std::left << std::setw(15) << account->getAccountNumber()
                  << std::setw(20) << account->getOwnerName()
                  << "$" << std::fixed << std::setprecision(2) << account->getBalance() << std::endl;
    }
    
    std::cout << std::string(50, '-') << std::endl;
    std::cout << "Total Accounts: " << accounts.size() << std::endl;
}

std::shared_ptr<Account> Bank::findAccount(int accountNumber) {
    auto it = std::find_if(accounts.begin(), accounts.end(),
                          [accountNumber](const std::shared_ptr<Account>& acc) {
                              return acc->getAccountNumber() == accountNumber;
                          });
    
    if (it != accounts.end()) {
        return *it;
    }
    
    return nullptr;
}
