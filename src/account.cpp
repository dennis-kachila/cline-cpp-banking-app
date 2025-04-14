#include "account.h"
#include <iostream>
#include <iomanip>

Account::Account(int accNum, const std::string& name, const std::string& pass)
    : accountNumber(accNum), ownerName(name), password(pass), balance(0.0) {}

int Account::getAccountNumber() const {
    return accountNumber;
}

std::string Account::getOwnerName() const {
    return ownerName;
}

double Account::getBalance() const {
    return balance;
}

const std::vector<Transaction>& Account::getTransactions() const {
    return transactions;
}

bool Account::authenticate(const std::string& pass) const {
    return password == pass;
}

bool Account::deposit(double amount, const std::string& description) {
    if (amount <= 0) {
        std::cout << "Error: Deposit amount must be positive." << std::endl;
        return false;
    }
    
    balance += amount;
    transactions.emplace_back(TransactionType::DEPOSIT, amount, description);
    std::cout << "Successfully deposited $" << std::fixed << std::setprecision(2) << amount << std::endl;
    return true;
}

bool Account::withdraw(double amount, const std::string& description) {
    if (amount <= 0) {
        std::cout << "Error: Withdrawal amount must be positive." << std::endl;
        return false;
    }
    
    if (amount > balance) {
        std::cout << "Error: Insufficient funds." << std::endl;
        return false;
    }
    
    balance -= amount;
    transactions.emplace_back(TransactionType::WITHDRAWAL, amount, description);
    std::cout << "Successfully withdrew $" << std::fixed << std::setprecision(2) << amount << std::endl;
    return true;
}

void Account::displayTransactionHistory() const {
    std::cout << "\n===== Transaction History =====" << std::endl;
    std::cout << std::left << std::setw(10) << "Type" 
              << std::setw(15) << "Amount" 
              << std::setw(30) << "Date/Time" 
              << "Description" << std::endl;
    std::cout << std::string(70, '-') << std::endl;
    
    for (const auto& transaction : transactions) {
        char timeBuffer[26];
        ctime_r(&transaction.timestamp, timeBuffer);
        std::string timeStr(timeBuffer);
        if (!timeStr.empty() && timeStr[timeStr.length() - 1] == '\n') {
            timeStr.erase(timeStr.length() - 1);
        }
        
        std::cout << std::left << std::setw(10) << transaction.getTypeString()
                  << "$" << std::fixed << std::setprecision(2) << std::setw(14) << transaction.amount
                  << std::setw(30) << timeStr
                  << transaction.description << std::endl;
    }
    
    std::cout << std::string(70, '-') << std::endl;
    std::cout << "Current Balance: $" << std::fixed << std::setprecision(2) << balance << std::endl;
}
