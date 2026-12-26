# ATM Banking System

A console-based ATM Banking System developed using **C++** to simulate basic banking operations and manage client transactions.

## Features

- **Client Login:** Authenticate clients using account numbers and PIN codes.
- **Quick Withdraw:** Withdraw predefined amounts quickly.
- **Normal Withdraw:** Withdraw custom amounts with balance validation.
- **Deposit:** Add money to client accounts.
- **Check Balance:** View the current account balance.
- **Send Money:** Transfer money between clients using phone numbers.
- **Data Persistence:** Save updated client information to a text file.
- **Transaction Confirmation:** Confirm or cancel transactions before execution.

## Concepts & Data Structures

- Structures (`struct`)
- Enumerations (`enum`)
- Vectors (`vector`)
- File Handling (`fstream`)
- Functions & Modular Programming
- Searching & Data Validation
- String Manipulation
- Pass by Reference

## Technologies Used

- C++
- File Handling

## Getting Started

1. Clone the repository:

   ```bash
   git clone https://github.com/ayakhder77/ATM
   ```

2. Open the project in your preferred C++ IDE.

3. Make sure `clientsData.txt` exists and contains valid client records.

4. Build and run the program.

## Data Format

Client records are stored in `clientsData.txt` using the following format:

```text
AccountNumber*//*Pincode*//*Phone*//*Name*//*Balance
```

## How It Works

The system loads client records from a text file, authenticates users, and provides an interactive ATM menu. Clients can perform banking operations, while account balances are updated and saved to the file to maintain data persistence.
