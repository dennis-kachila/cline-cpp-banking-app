#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

enum class TransactionType {
    DEPOSIT,
    WITHDRAWAL
};

struct Transaction {
    TransactionType type;
    double amount;
    std::time_t timestamp;
    std::string description;

    Transaction(TransactionType t, double amt, const std::string& desc = "") 
        : type(t), amount(amt), timestamp(std::time(nullptr)), description(desc) {}
    
    std::string getTypeString() const {
        return (type == TransactionType::DEPOSIT) ? "Deposit" : "Withdrawal";
    }
};

#endif // TRANSACTION_H
