Bank Account System (C++)

A console-based banking system built in C++ that supports user account management, secure login, transaction handling, and persistent data storage.

Features
- User registration and login system
- Password hashing for secure authentication
- Deposit and withdrawal functionality
- Transaction history tracking
- Persistent data storage using file I/O
- Multiple user support

Security
- Passwords are not stored in plain text
- Uses a hashing function (FNV-1a) to store passwords securely

Data Persistence
- User data is saved to a file and reloaded on program start
- Custom file format:
  BANKSYS_V1

Concepts Used
- Object-Oriented Programming (OOP)
- File I/O (`ifstream`, `ofstream`)
- Vectors and dynamic data structures
- Password hashing (FNV-1a algorithm)
- Input validation and error handling
- Modular design with multiple classes

Project Structure

BankAccount/
├── BankSystem.cpp
├── BankSystem.h
├── User.cpp
├── User.h
├── main.cpp

How to Run
1. Open the project in Xcode
2. Build and run
3. Register a new user or log in
4. Perform transactions (deposit/withdraw)
5. View transaction history

What I Learned
- Designing a multi-user system with persistent storage
- Implementing basic security practices (password hashing)
- Reading/writing structured data to files
- Managing application state (logged-in user)
- Debugging file handling and data parsing

Future Improvements
- Stronger password hashing (bcrypt or similar)
- Input validation improvements (edge cases)
- GUI version (Qt or SwiftUI)
- Account types (checking/savings)
- Transfer between users
- Encryption for stored data

Author
Cameron Ybarra
