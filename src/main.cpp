#include <iostream>
#include <limits>
#include <memory>
#include <iomanip>
#include "bank.h"
#include "account.h"

// Function prototypes
void displayMainMenu();
void displayAccountMenu();
void handleMainMenu(Bank& bank);
void handleAccountMenu(std::shared_ptr<Account> account);
void clearInputBuffer();

int main() {
    std::cout << "===== Welcome to C++ Banking App =====" << std::endl;
    
    // Create a bank
    Bank bank("C++ Bank");
    std::cout << "Welcome to " << bank.getBankName() << "!" << std::endl;
    
    // Main application loop
    handleMainMenu(bank);
    
    std::cout << "Thank you for using " << bank.getBankName() << "! Goodbye." << std::endl;
    return 0;
}

void displayMainMenu() {
    std::cout << "\n===== Main Menu =====" << std::endl;
    std::cout << "1. Create a new account" << std::endl;
    std::cout << "2. Login to existing account" << std::endl;
    std::cout << "3. Display all accounts" << std::endl;
    std::cout << "4. Exit" << std::endl;
    std::cout << "Enter your choice (1-4): ";
}

void displayAccountMenu() {
    std::cout << "\n===== Account Menu =====" << std::endl;
    std::cout << "1. Check balance" << std::endl;
    std::cout << "2. Deposit money" << std::endl;
    std::cout << "3. Withdraw money" << std::endl;
    std::cout << "4. View transaction history" << std::endl;
    std::cout << "5. Logout" << std::endl;
    std::cout << "Enter your choice (1-5): ";
}

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void handleMainMenu(Bank& bank) {
    int choice;
    bool running = true;
    
    while (running) {
        displayMainMenu();
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            clearInputBuffer();
            continue;
        }
        
        clearInputBuffer();
        
        switch (choice) {
            case 1: {
                // Create a new account
                std::string name, password;
                
                std::cout << "Enter your name: ";
                std::getline(std::cin, name);
                
                std::cout << "Create a password: ";
                std::getline(std::cin, password);
                
                bank.createAccount(name, password);
                break;
            }
            case 2: {
                // Login to existing account
                int accountNumber;
                std::string password;
                
                std::cout << "Enter account number: ";
                if (!(std::cin >> accountNumber)) {
                    std::cout << "Invalid account number." << std::endl;
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                
                std::cout << "Enter password: ";
                std::getline(std::cin, password);
                
                auto account = bank.login(accountNumber, password);
                if (account) {
                    handleAccountMenu(account);
                }
                break;
            }
            case 3:
                // Display all accounts
                bank.displayAllAccounts();
                break;
            case 4:
                // Exit
                running = false;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
}

void handleAccountMenu(std::shared_ptr<Account> account) {
    int choice;
    bool loggedIn = true;
    
    while (loggedIn) {
        displayAccountMenu();
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            clearInputBuffer();
            continue;
        }
        
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                // Check balance
                std::cout << "Current balance: $" << std::fixed << std::setprecision(2) 
                          << account->getBalance() << std::endl;
                break;
            case 2: {
                // Deposit money
                double amount;
                std::string description;
                
                std::cout << "Enter amount to deposit: $";
                if (!(std::cin >> amount)) {
                    std::cout << "Invalid amount." << std::endl;
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                
                std::cout << "Enter description (optional): ";
                std::getline(std::cin, description);
                
                account->deposit(amount, description);
                break;
            }
            case 3: {
                // Withdraw money
                double amount;
                std::string description;
                
                std::cout << "Enter amount to withdraw: $";
                if (!(std::cin >> amount)) {
                    std::cout << "Invalid amount." << std::endl;
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                
                std::cout << "Enter description (optional): ";
                std::getline(std::cin, description);
                
                account->withdraw(amount, description);
                break;
            }
            case 4:
                // View transaction history
                account->displayTransactionHistory();
                break;
            case 5:
                // Logout
                std::cout << "Logging out..." << std::endl;
                loggedIn = false;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
}
