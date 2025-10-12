# Banking System

This is a console-based Banking Management System built in C++.
It allows users to create accounts, log in, deposit, withdraw, transfer funds, and view transaction history.
The system also includes an admin section for managing users and viewing account details.

## Features

## User Features
- Create New Account: Register with name, age, and initial balance.
- Login / Logout System: Secure login using user ID and PIN.
- Deposit & Withdraw Money: Update balance after successful transactions.
- Transfer Funds: Send money to another account using account number.
- Check Balance: View available balance securely after PIN validation.
- Transaction History: Track all deposits, withdrawals, and transfers.
- PIN Protection: Each user has a unique PIN for transaction verification.

## Admin Features
- Login / Logout System: Secure login using admin name and password (only one admin).
- View All Accounts: Display list of all user accounts and balances.
- Delete an Account: Remove a user’s account from the system.
- Search Account: Find account details by ID or account number.
- Total amount in the bank : Display total money in the bank

## Project Structure
Banking system/
│
├── bankProject.cpp        # Main source code (contains all logic)
├── data.txt        # Stores account and transaction data
└── README.md       # Project documentation


## Core Concepts Used

* Object-Oriented Programming (OOP):
- Classes and Objects
- Encapsulation
- Function Overloading

* STL Containers:
- vector<float> for transaction history
- unordered_map<int,User> for storing user accounts        
- unordered_map<string,int> for login an account        
- unordered_map<int,bool> session of loggedin users;    

* File Handling:
- stores data persistently

* Modular Design:
- Separate functions for each operation

## Classes Overview
* User
   
| Attribute	         |         Description     |
|--------------------|-------------------------|
| `int bankId`         |       `A Unique id to every user`     |
| `string name`	       |       `Name of the user`              | 
| `string password`      |     password saves in encrypted way    | 
| `int AccountNo`	       |   Unique account number                |
| `float balance`	       |   Current account balance              | 
| `int pin`	             |     4-digit security PIN               |  
| `vector<float> history`|     `Stores transaction history`       |   

## BankSystem

| Function	                      |                                  Description |
|---------------------------------|----------------------------------------------|
|`accountCreation()`	            |       `Registers a new user`                  |
|`login()/logout`	                |       `Authenticates a user`                  |       
|`changePin()`                    |       `Security`                              |     
|`adminLogin()/adminLogout()`     |       `Authenticates a admin (one admin)`     | 
|`depositAmount()`	              |       `Deposits money into the account`       | 
|`withdrawAmount()`	              |       `Withdraws money`                       | 
|`transferAmount()`	              |       `Transfers money between accounts`      | 
|`checkBalance()`	                |       `Displays balance`                      |   
|`displayUserInfo()`              |       `See own info of a user`                | 
|`viewHistory()`	                |       `Shows transaction history`             |   
|`totalAmmount()`                 |       `Total amount in the bank (admin only)` | 
|`viewAllUsers()`                 |       `View all users (admin only)`           | 
|`searchAccount()`                |       `Search specific account (admin only)`  | 
|`saveData()`                     |       `store data persistently`               | 
|`loadData()`                     |       `load data`                             | 


## How to Run

- Open terminal and navigate to the project folder:
  cd Banking system

- Compile the program:
  g++ bankProject.cpp -o bank

- Run the executable:
./bankProject

## Data Storage
-All user information (account number, balance, history, etc.) is stored in banks.txt.

## License
- This project is open-source and free to use for learning or development purposes.
