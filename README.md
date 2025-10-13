# 🏦 Bank System OOP

A fully object-oriented **Bank Management System** written in **C++**, designed to demonstrate clean architecture, encapsulation, and modular design.  
This project simulates a real-world bank system that handles **clients, users, transactions, and logs**, using **file-based storage**.

---

##  Features

### 👥 Clients Management
- Add, update, delete, and list clients  
- Search for clients by account number  
- View total balances  
- Deposit, withdraw, and transfer money between clients  

### 🔐 User Management
- Create, update, delete, and find users  
- Assign permissions to each user  
- Manage user login and access control  

### 💸 Transactions
- Deposit and withdraw system  
- Transfer between accounts  
- Transaction history logs  

### 📜 System Logs
- Record every login session  
- Track all money transfers and system actions  

---

## 🧱 Project Architecture

The project follows a **3-Layer OOP Architecture**:

```
BankSystemOOP/
│
├── src/
│   ├── main.cpp                      # Entry point of the program
│   │
│   ├── include/
│   │   ├── ui/                       # User interface screens
│   │   │   ├── clients/              # Client-related screens
│   │   │   ├── manageIUsers/         # User management screens
│   │   │   ├── transactios/          # Transaction screens
│   │   │   ├── systemInfo/           # System logs and info screens
│   │   │   └── main/                 # Main and login screens
│   │   │
│   │   ├── data/                     # File-based database (text files)
│   │   │   ├── Clients.txt
│   │   │   ├── Users.txt
│   │   │   ├── TransferLog.txt
│   │   │   └── LoginRegister.txt
│   │   │
│   │   ├── logic/                    # Business logic and utilities
│   │   │   ├── utilsLib/             # Helper libraries (string, date, validation...)
│   │   │   └── mainClasses/          # Core classes (User, Client, Bank, etc.)
│   │
│   └── bin/                          # Output and runtime files
│       └── test_read_clients
```

---

## 🎬 Demo

Here are some screenshots that showcase the main features of the project 👇

| 🔐 Login | 🏠 Main Menu | 👥 Client List |
|:---------:|:-------------:|:---------------:|
| ![Login](Demo/Login.png) | ![Main Menu](Demo/MainMenu.png) | ![Client List](Demo/ClientsList.png) |

| 💰 Transaction Menu | 👨‍💼 Manage Users | 🧾 Register Log |
|:--------------------:|:----------------:|:----------------:|
| ![Transaction Menu](Demo/TransactionMenu.png) | ![Manage Users](Demo/ManageUsersMenu.png) | ![Register Log](Demo/RegisterMenu.png) |

---
## ⚙️ Technologies Used

| Component | Technology |
|------------|-------------|
| Language | C++17 |
| Paradigm | Object-Oriented Programming (OOP) |
| Data Storage | Local `.txt` files |
| Build | g++ / make (manual compile) |
| OS Compatibility | Linux, Windows, macOS |

---

## 🧩 Core Classes

| Class | Responsibility |
|--------|----------------|
| `clsUser` | Manages user data, login, permissions |
| `clsBankClient` | Represents a client with account info |
| `clsPerson` | Base class for shared attributes |
| `clsScreen` | Abstract base for all screen UIs |
| `clsInputValidate` | Validation utilities |
| `clsDate`, `clsPeriod` | Date and time management |
| `clsString` | String manipulation utilities |
| `clsUtil` | General helper functions |

---

## 🧠 Concepts Demonstrated

- Encapsulation & Data Hiding  
- Inheritance & Polymorphism  
- Composition over Inheritance  
- Clean and Modular OOP Design  
- Text-based Data Persistence  
- Menu-Driven Console Interface  
