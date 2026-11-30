# C++ Banking Simulator

> An educational, console-based banking system built in modern C++ to
> demonstrate object-oriented programming, data structures, file
> persistence, authentication concepts, testing, and software
> engineering practices.

## 1. Project Overview

The C++ Banking Simulator is a command-line application that models
basic retail banking operations. Users will be able to create and manage
customer accounts, deposit and withdraw funds, transfer money, and
review transaction history.

The project will begin with CSV-based persistence so that file handling
and data serialization can be implemented and understood directly. The
data-access layer will be designed so that a SQL-backed implementation
(initially SQLite, with PostgreSQL as a possible later extension) can
replace CSV storage without requiring the banking rules to be rewritten.

**This is a simulation only. It must never connect to real bank
accounts, process real money, or store real customer credentials.**

## 2. Project Goals

The project is intended to demonstrate:

-   **C++ fundamentals:** types, functions, references,
    const-correctness, error handling, and resource management.
-   **Object-oriented programming:** encapsulation, abstraction,
    inheritance, and polymorphism where appropriate.
-   **Data structures and algorithms:** maps or hash maps for account
    lookup, vectors for ordered records, and efficient searching.
-   **Persistence:** reading, validating, writing, and safely updating
    CSV data.
-   **Security concepts:** password hashing, authorization, input
    validation, and audit logging.
-   **Software engineering:** modular design, CMake, Git, unit tests,
    documentation, and maintainable code.
-   **Database integration:** a future repository implementation backed
    by SQL.

## 3. Planned Features

### Customer and account management

-   Register a customer profile.
-   Create checking and savings accounts.
-   Generate unique account identifiers.
-   View account details and balances.
-   Search for accounts.
-   Update permitted customer details.
-   Close accounts only when business rules allow it.

### Transactions

-   Deposit funds.
-   Withdraw funds.
-   Transfer funds between eligible accounts.
-   Reject zero or negative transaction amounts.
-   Reject withdrawals that exceed available funds.
-   Record transaction identifiers, timestamps, amounts, types, and
    account references.
-   Display transaction history and account statements.

### Authentication and authorization

-   Customer sign-in and sign-out.
-   Store password hashes rather than plaintext passwords.
-   Limit repeated failed login attempts.
-   Restrict customers to their own accounts.
-   Provide a separate administrator role for approved administrative
    actions.
-   Record sensitive administrative actions in an audit log.

### Administrative capabilities

-   Search customers and accounts.
-   Review transaction records.
-   Freeze or deactivate accounts under defined rules.
-   View basic operational reports.

### Future enhancements

-   SQLite persistence, followed optionally by PostgreSQL.
-   Savings interest calculations.
-   Loan and amortization simulator.
-   Suspicious-activity rule simulation.
-   Concurrent access simulation with appropriate synchronization.
-   More extensive reporting.

## 4. Technology Stack

  Technology              Purpose
  ----------------------- ---------------------------------------
  C++20                   Primary programming language
  CMake                   Cross-platform build configuration
  GCC, Clang, or MSVC     C++ compiler
  CSV                     Initial data persistence
  GoogleTest              Unit testing
  Git and GitHub          Version control and portfolio hosting
  SQLite (planned)        First SQL persistence implementation
  PostgreSQL (optional)   Later database extension

The initial build should remain dependency-light. A password-hashing
library and database library will be selected and documented when those
phases begin; do not invent a custom cryptographic algorithm.

## 5. Architecture

The application will use a layered design.

``` text
+--------------------------------------+
|          Presentation Layer          |
|       Console menus and input        |
+-------------------+------------------+
                    |
+-------------------v------------------+
|          Business Logic Layer         |
| Bank, Customer, Accounts,             |
| Transactions, Authentication          |
+-------------------+------------------+
                    |
+-------------------v------------------+
|           Data Access Layer           |
| Repository interfaces and validation |
+-------------------+------------------+
                    |
          +---------+---------+
          |                   |
+---------v---------+ +-------v---------+
| CSV Repository    | | SQL Repository  |
| Initial version   | | Future version  |
+-------------------+ +-----------------+
```

The presentation layer gathers input and displays results. The business
layer enforces banking rules. The data-access layer handles persistence.
Business logic should not parse CSV files directly.

## 6. Money and Transaction Rules

-   Store monetary values as integer cents using a signed 64-bit integer
    (`std::int64_t`), not `float` or `double`.
-   Validate that amounts are positive before changing balances.
-   Check for integer overflow before adding funds.
-   Do not allow withdrawals beyond the available balance in the initial
    version.
-   A transfer must be atomic from the application's perspective: either
    both sides are recorded successfully or neither side is committed.
-   Assign each transaction a unique identifier.
-   Keep an auditable record of completed and rejected operations where
    appropriate.
-   Display amounts using a dedicated formatting function.

The first prototype may use simple in-memory objects. Persistence and
transaction consistency will be added in later phases.

## 7. Repository Layout

``` text
BankSimulator/
├── include/
│   ├── Bank.h
│   ├── Customer.h
│   ├── BankAccount.h
│   ├── CheckingAccount.h
│   ├── SavingsAccount.h
│   ├── Transaction.h
│   ├── Authentication.h
│   └── AccountRepository.h
├── src/
│   ├── main.cpp
│   ├── Bank.cpp
│   ├── Customer.cpp
│   ├── BankAccount.cpp
│   ├── CheckingAccount.cpp
│   ├── SavingsAccount.cpp
│   ├── Transaction.cpp
│   ├── Authentication.cpp
│   └── CsvAccountRepository.cpp
├── data/
│   ├── customers.csv
│   ├── accounts.csv
│   └── transactions.csv
├── tests/
│   ├── BankAccountTests.cpp
│   ├── TransactionTests.cpp
│   └── BankTests.cpp
├── CMakeLists.txt
├── .gitignore
├── README.md
└── PROJECT_STRUCTURE.md
```

This is the intended structure, not a claim that every file is already
implemented. Add files as their development phase begins.

## 8. Build and Run

### Prerequisites

Install:

-   A C++20-compatible compiler (GCC, Clang, or MSVC).
-   CMake 3.20 or later.
-   Git (recommended).

### Configure

For a GCC/MinGW Makefiles environment:

``` powershell
cmake -S . -B build -G "MinGW Makefiles"
```

For Visual Studio or another CMake-supported generator, omit the `-G`
option:

``` powershell
cmake -S . -B build
```

### Build

``` powershell
cmake --build build
```

### Run

On Windows, the executable will normally be:

``` powershell
.\build\BankSimulator.exe
```

On Linux or macOS, the executable will normally be:

``` bash
./build/BankSimulator
```

The exact output path can vary by generator and build configuration.

## 9. Development Roadmap

  Phase   Deliverable                                          Status
  ------- ---------------------------------------------------- -------------
  1       Repository structure, CMake, initial `BankAccount`   In progress
  2       Unit tests and validation edge cases                 Planned
  3       Customer model and account subclasses                Planned
  4       Transaction model and transfer rules                 Planned
  5       Bank service and console menus                       Planned
  6       CSV repositories and restart persistence             Planned
  7       Authentication, authorization, and audit logging     Planned
  8       SQL repository implementation                        Planned
  9       Integration tests, documentation, and release        Planned

Update this table as features are implemented and tested.

## 10. Testing Strategy

Testing will cover:

-   Valid deposits and withdrawals.
-   Zero and negative amounts.
-   Insufficient funds.
-   Balance overflow boundaries.
-   Unique account and transaction identifiers.
-   Transfers between accounts.
-   Persistence across application restarts.
-   Malformed or incomplete CSV records.
-   Authentication success and failure.
-   Authorization boundaries.
-   Repository behavior and error handling.

Unit tests should test business rules independently of console input and
file storage. Integration tests should verify interactions between
services and repositories.

## 11. Security and Data Handling

This project is educational and must use synthetic data only.

-   Never commit real passwords, tokens, or personal information.
-   Never store plaintext passwords.
-   Use a reputable password-hashing implementation with a suitable
    password-hashing algorithm and parameters.
-   Validate all external input, including data loaded from CSV files.
-   Restrict access to customer-owned accounts.
-   Avoid logging passwords or other secrets.
-   Treat CSV files as untrusted input.
-   Explain that CSV storage is not a production-grade banking database.

## 12. Portfolio Learning Outcomes

When complete, this project should provide concrete examples of:

-   Designing a multi-file C++ application.
-   Applying OOP principles to a domain model.
-   Selecting and using STL data structures.
-   Enforcing financial business rules safely.
-   Separating business logic from persistence.
-   Implementing file storage and later SQL storage.
-   Writing unit and integration tests.
-   Using Git, CMake, and technical documentation.

## 13. Project Status

**Current milestone:** Establish the project structure and implement the
first `BankAccount` class.

The initial implementation should be treated as a learning baseline.
Before expanding the system, add automated tests and strengthen
validation, including overflow checks and robust error reporting.
