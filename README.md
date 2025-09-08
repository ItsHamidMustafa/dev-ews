# Bank Al-Atta (C++ Console Banking System)

This is a simple C++ console program I wrote to simulate a basic banking system.  
It supports creating accounts, logging in, depositing, withdrawing, transferring funds, and changing some account settings.  
Most of the operations are text-based and everything happens in memory during a single run.

---

## Features

- Signup with username, password, account type, and initial balance
- Login with account ID and password
- Deposit and withdraw funds
- Transfer funds between accounts (only works while the program is running, nothing persists)
- Change account settings (username, password, type)
- Simple console "typing effect" for messages

---

## File Logging

Two text files are used:
- `userCredentials.txt` → stores basic details from signup
- `bankLogging.txt` → logs login/logout events, deposits, withdrawals, and transfers

These are just plain text files and not secure in any way.

---

## Limitations

- Accounts only exist while the program is running (no proper persistence or database)
- Account IDs are generated randomly; collisions are possible
- Passwords are stored in plain text
- Code is not optimized, just written to practice OOP in C++
- Uses `system("cls")` which only works on Windows

---

## How to Build

If you’re on Linux with g++:

```bash
g++ main.cpp -o bank
./bank
