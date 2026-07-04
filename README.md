# Bank Management System with Users

A larger console-based banking system with login, client management, transactions, user management, and permissions.

## Background

This is one of my older handmade C++ console projects from my early coding days. I kept it close to its original style because it represents the phase where I was experimenting with menus, files, users, permissions, and larger console programs.

## Project Type

- **Language:** C++
- **Application type:** Console application
- **Build system:** CMake
- **Storage:** Text file storage

## Features

- Login system for bank employees
- Role-based permissions using bit flags
- Client list, add, delete, update, and find operations
- Deposit and withdraw operations with balance validation
- Total balances screen for all clients
- User management: list, add, delete, update, and find users
- Persistent file-based storage for clients and users

## Data Storage

Clients are stored in `Clients.txt`, and users are stored in `Users.txt`. Records are separated using `/##/`.

Typical client record format:

```text
AccountNumber/##/PINCode/##/Name/##/Phone/##/Balance
```

## Test Login

Default admin login:

```text
Username: Admin
Password: 1234
```

## Project Structure

```text
Bank-Management-System-With-Users/
├── CMakeLists.txt
├── main.cpp
├── Clients.txt
├── Users.txt
└── README.md
```

## How to Build and Run

### Using CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
./bank_management_with_users
```

### Using g++ directly

```bash
g++ -std=c++17 main.cpp -o bank_management_with_users
./bank_management_with_users
```

Keep the `.txt` data files in the same directory as the executable when running the program.
