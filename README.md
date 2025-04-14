# C++ Banking App

A simple command-line banking application written in C++.

## Features

- Create and manage bank accounts
- Secure login with account number and password
- Deposit and withdraw funds
- View transaction history
- Check account balance
- Display all accounts in the bank

## Project Structure

```
cline-cpp-banking-app/
├── src/
│   ├── main.cpp           # Main program entry point
│   ├── account.h          # Account class declaration
│   ├── account.cpp        # Account class implementation
│   ├── bank.h             # Bank class declaration
│   ├── bank.cpp           # Bank class implementation
│   └── transaction.h      # Transaction struct definition
├── Makefile               # For building the project
└── README.md              # Project documentation
```

## Requirements

- C++17 compatible compiler (g++ or clang++)
- Make

## Building the Application

To build the application, run:

```bash
make
```

This will create the executable in the `bin` directory.

## Running the Application

After building, you can run the application with:

```bash
make run
```

Or directly:

```bash
./bin/banking_app
```

## Usage

1. **Main Menu**:
   - Create a new account
   - Login to an existing account
   - Display all accounts
   - Exit

2. **Account Menu** (after login):
   - Check balance
   - Deposit money
   - Withdraw money
   - View transaction history
   - Logout

## Cleaning Up

To clean up the build files:

```bash
make clean
```

## License

This project is open source and available for educational purposes.





