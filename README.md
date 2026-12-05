# Bank Account Management System

A console-based bank account management system written in C++. Built as a university course project (Topic 10) to practice object-oriented programming, file organization, and input validation.

## Features

- **Menu-driven interface** for managing bank accounts from the terminal
- **Display all accounts** in a formatted table (Account ID, Holder Name, Bank Name, Balance)
- **Query accounts** by:
  - Account ID
  - Account holder name (case-insensitive, partial match)
- **Input validation** for user entries, including positive ID checks and menu choice parsing
- **Total account count** shown after listing accounts

## Project Structure

| File | Purpose |
|------|---------|
| `user.h` / `user.cpp` | Account holder data and related functions |
| `money.h` / `money.cpp` | Balance handling |
| `input.h` / `input.cpp` | Helper functions for reading and validating user input |
| `bankmanager.h` / `bankmanager.cpp` | Core logic for managing the accounts |
| `main.cpp` | Program entry point and main menu |

## Requirements

- Windows
- Visual Studio 2022 (or newer) with the **Desktop development with C++** workload

## How to Run

1. Clone the repository:
   ```bash
   git clone https://github.com/Tleavr/CollegeCppCourseDesignBankSystem.git
   ```
2. Open the `.sln` file in Visual Studio.
3. Set the build configuration to **Debug** and platform to **x64**.
4. Press **Ctrl + F5** to build and run.

## Notes

This project was made for learning purposes as part of a C++ programming course. Feedback and suggestions are welcome.
