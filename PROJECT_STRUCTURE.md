# Project Structure and Technical Design

This document is the implementation reference for the C++ Banking
Simulator. It describes the intended files, classes, responsibilities,
public operations, data structures, and dependencies.

**Status convention** - **Initial:** part of the first working
prototype. - **Planned:** intended for a later development phase. -
**Future:** optional extension.

Do not mark a component complete until its implementation and tests
exist.

## 1. Top-Level Directory Responsibilities

  Path                     Responsibility
  ------------------------ -------------------------------------------------
  `include/`               Public class declarations and interfaces (`.h`)
  `src/`                   Function and class definitions (`.cpp`)
  `data/`                  Local synthetic CSV data
  `tests/`                 Unit and integration tests
  `CMakeLists.txt`         Build configuration
  `.gitignore`             Excludes build output and sensitive/local data
  `README.md`              Project overview and usage
  `PROJECT_STRUCTURE.md`   This technical design reference

## 2. File-by-File Design

### `src/main.cpp` --- Application entry point

**Responsibility:** Start the application, construct the required
objects, and launch the console interface.

**Planned functions:** - `int main()` --- initialize dependencies and
start the application. - A future `runApplication()` function may own
the main application loop.

**Should not:** - Implement deposit or withdrawal rules. - Parse CSV
files directly. - Contain the entire banking system in one function.

**Dependencies:** application/service layer and console interface.

### `include/BankAccount.h` and `src/BankAccount.cpp` --- Base account

**Responsibility:** Represent shared account state and enforce common
balance rules.

**Class:** `BankAccount`

**Private data:** - `std::string accountNumber` --- unique account
identifier. - `std::int64_t balanceCents` --- balance in cents.

**Initial public functions:** -
`explicit BankAccount(const std::string& accountNumber)` --- initialize
an account with a zero balance. -
`bool deposit(std::int64_t amountCents)` --- add a positive amount if
the operation is valid and safe. -
`bool withdraw(std::int64_t amountCents)` --- subtract a positive amount
if sufficient funds exist. - `std::string getAccountNumber() const` ---
return the account identifier. - `std::int64_t getBalanceCents() const`
--- return the balance in cents.

**Planned design improvements:** - Validate account-number format and
uniqueness in the service/repository layer. - Check addition overflow
before updating the balance. - Consider returning a structured result or
error type instead of a bare `bool`, so callers can distinguish invalid
amount, insufficient funds, and overflow. - Keep balance mutation
private to controlled operations.

**Data structures:** `std::string`, `std::int64_t`.

### `include/CheckingAccount.h` and `src/CheckingAccount.cpp` --- Checking account

**Status:** Inprogress.

**Class:** `CheckingAccount : public BankAccount`

**Responsibility:** Represent checking-specific rules.

**Potential data:** - Optional overdraft limit in cents
(`std::int64_t`), initially zero or disabled.

**Potential functions:** - Constructor accepting account number and
configured overdraft limit. - Override a withdrawal-eligibility or
account-policy operation if the base class is designed to support it.

**Design note:** Do not add overdraft behavior until the basic
no-overdraft rules and tests are stable.

### `include/SavingsAccount.h` and `src/SavingsAccount.cpp` --- Savings account

**Status:** Planned.

**Class:** `SavingsAccount : public BankAccount`

**Responsibility:** Represent savings-specific rules.

**Potential data:** - Interest rate represented with a documented
precision strategy (for example, basis points).

**Potential functions:** - Constructor accepting account number and
savings configuration. - `calculateInterest()` --- calculate interest
without silently changing the balance. - A separate service operation
can apply interest and record the resulting transaction.

**Design note:** Define rounding behavior explicitly. Avoid using binary
floating-point as the stored monetary value.

### `include/Customer.h` and `src/Customer.cpp` --- Customer profile

**Status:** Planned.

**Class:** `Customer`

**Private data:** - `std::string customerId` - `std::string fullName` -
`std::string email` - Account identifiers or account references,
according to the ownership model selected.

**Potential functions:** - Constructor with validated customer
information. - Getters for customer ID, name, and email. - Controlled
update functions for permitted profile fields.

**Data structures:** initially `std::vector<std::string>` for account
identifiers.

**Design note:** Keep authentication secrets out of the customer profile
and do not store plaintext passwords.

### `include/Transaction.h` and `src/Transaction.cpp` --- Transaction record

**Status:** Planned.

**Class:** `Transaction`

**Private data:** - `std::string transactionId` - Transaction type
(prefer an `enum class`, such as `Deposit`, `Withdrawal`, `Transfer`,
`Interest`). - `std::string sourceAccountId` (optional for deposits). -
`std::string destinationAccountId` (optional for withdrawals). -
`std::int64_t amountCents` - Timestamp representation, such as
`std::chrono::system_clock::time_point`. - Transaction status.

**Potential functions:** - Constructor with validated fields. - Getters
for transaction properties. - A formatting/serialization operation
should preferably live in a separate formatter or repository rather than
mixing persistence into the domain object.

**Data structures:** `enum class`, `std::string`, `std::int64_t`,
`<chrono>`.

**Important:** A transfer should be represented consistently so both
affected accounts can be reconciled. Define whether the system stores
one transfer record or linked debit/credit ledger entries.

### `include/Bank.h` and `src/Bank.cpp` --- Banking service/coordinator

**Status:** Planned.

**Class:** `Bank`

**Responsibility:** Coordinate customer, account, and transaction
operations. Enforce workflows that involve multiple objects.

**Potential data:** - Account repository dependency. - Customer
repository dependency. - Transaction repository dependency. - In-memory
indexes/caches where needed.

**Potential functions:** - `createCustomer(...)` -
`openCheckingAccount(...)` - `openSavingsAccount(...)` -
`findAccount(...)` - `deposit(...)` - `withdraw(...)` -
`transfer(...)` - `getTransactionHistory(...)`

Exact signatures should be finalized when the repository interfaces and
result/error model are designed.

**Design note:** The service should coordinate operations; it should not
own CSV parsing code.

### `include/Authentication.h` and `src/Authentication.cpp` --- Authentication service

**Status:** Planned.

**Class:** `Authentication`

**Responsibility:** Authenticate a user and establish an application
session.

**Potential functions:** - `registerCredential(...)` -
`authenticate(...)` - `logout(...)` - `verifyPassword(...)`

**Data structures:** - A credential record keyed by user ID. - Session
state or a session object. - Failed-attempt tracking with a clearly
defined reset/lockout policy.

**Security requirements:** - Use a reputable password-hashing library
and password-hashing algorithm. - Store only password hashes and
required algorithm parameters/salts. - Never implement a home-grown
hash. - Do not print or log passwords. - Separate authentication (who
the user is) from authorization (what the user may do).

### `include/AccountRepository.h` --- Persistence abstraction

**Status:** Planned.

**Responsibility:** Define the operations the business layer needs to
persist and retrieve accounts without knowing the storage format.

**Potential interface:** - `save(const BankAccount& account)` -
`findByAccountNumber(const std::string& accountNumber)` - `findAll()` -
`update(const BankAccount& account)` -
`remove(const std::string& accountNumber)`

The exact return types should account for missing records and I/O
errors. Consider `std::optional` for optional results and a structured
error/result type for failures.

### `src/CsvAccountRepository.cpp` --- CSV implementation

**Status:** Planned.

**Responsibility:** Implement account persistence using CSV.

**Potential operations:** - Load account records. - Validate headers and
fields. - Parse integer cents. - Save or update records safely. - Handle
malformed rows and I/O failures.

**CSV considerations:** - Define a stable header and schema version. -
Correctly handle quoted fields and escaped quotes if fields may contain
commas. - Write to a temporary file and replace the original after a
successful write where supported. - Never assume a row is valid because
it exists in the file. - Do not commit live or sensitive user data.

**Potential CSV schemas:**

`accounts.csv`

``` csv
account_id,customer_id,account_type,balance_cents,status
```

`customers.csv`

``` csv
customer_id,full_name,email,status
```

`transactions.csv`

``` csv
transaction_id,type,source_account_id,destination_account_id,amount_cents,timestamp,status
```

The schemas are proposed examples. Finalize them before implementing
persistence and keep the README and code in sync.

## 3. Console Interface

The console interface can initially live in `main.cpp`. As it grows,
move it into dedicated files such as:

-   `include/ConsoleUI.h`
-   `src/ConsoleUI.cpp`

**Potential menu functions:** - `displayMainMenu()` -
`displayCustomerMenu()` - `displayAdminMenu()` - `readMenuChoice()` -
`readPositiveAmount()` - `formatMoney()`

The UI should collect and validate basic input, call service methods,
and display results. It should not directly modify account balances.

## 4. Data Structures and Their Uses

  ---------------------------------------------------------------------------------------------
  Data structure / type                         Intended use            Reason
  --------------------------------------------- ----------------------- -----------------------
  `std::string`                                 IDs and customer text   Dynamic text storage

  `std::int64_t`                                Monetary values in      Exact integer
                                                cents                   representation for
                                                                        cents

  `std::vector<Transaction>`                    Ordered transaction     Preserves sequence and
                                                history                 supports iteration

  `std::unordered_map<std::string, Account>` or Account lookup by ID    Average constant-time
  smart-pointer equivalent                                              lookup

  `std::unordered_map<std::string, Customer>`   Customer lookup by ID   Efficient keyed access

  `std::optional<T>`                            A lookup that may find  Explicit absence
                                                no record               

  `enum class`                                  Account type,           Type-safe finite
                                                transaction type,       categories
                                                status, role            

  `std::chrono` types                           Transaction timestamps  Standard time
                                                                        representation

  `std::unique_ptr`                             Polymorphic account     Expresses exclusive
                                                ownership if needed     ownership

  `std::mutex`                                  Protect shared state if Synchronization
                                                concurrency is          
                                                introduced              
  ---------------------------------------------------------------------------------------------

Choose containers based on actual access patterns. Avoid storing
duplicate copies of the same authoritative balance in multiple places.

## 5. Core Relationships and Ownership

A proposed conceptual model:

``` text
Bank (service/coordinator)
  |
  +---- Customer records
  |
  +---- Account repository
  |       |
  |       +---- BankAccount
  |               +---- CheckingAccount
  |               +---- SavingsAccount
  |
  +---- Transaction repository
  |
  +---- Authentication service
```

A customer may own multiple accounts. Accounts reference a customer ID.
Transactions reference the account IDs involved. Repositories own
persistence responsibilities; services coordinate business operations.

Use smart pointers only where dynamic polymorphic ownership is actually
needed. Prefer straightforward value semantics where practical.

## 6. Error Handling Design

A bare `bool` is acceptable for the first teaching example, but it is
not expressive enough for the full application.

Planned domain errors may include:

-   `InvalidAmount`
-   `InsufficientFunds`
-   `AccountNotFound`
-   `AccountFrozen`
-   `Unauthorized`
-   `DuplicateAccount`
-   `PersistenceFailure`
-   `BalanceOverflow`

Use a consistent result strategy (for example, a result type with a
success value or domain error). Do not use exceptions as ordinary
control flow for expected business-rule failures.

## 7. Testing Plan

### `tests/BankAccountTests.cpp`

Test: - New account starts at zero. - Positive deposit increases
balance. - Zero deposit is rejected. - Negative deposit is rejected. -
Positive withdrawal decreases balance. - Zero and negative withdrawals
are rejected. - Withdrawal above balance is rejected. - Adding funds
near the integer limit does not overflow or corrupt state.

### `tests/TransactionTests.cpp`

Test: - Valid transaction construction. - Invalid amounts rejected. -
Required account references validated. - Timestamp and status handling.

### `tests/BankTests.cpp`

Test: - Account creation and uniqueness. - Deposits and withdrawals
through the service. - Transfers debit and credit the correct
accounts. - Failed transfers do not leave only one side applied. -
Account access respects authorization. - Repository errors are handled.

### Persistence integration tests

Test: - Save and reload records. - Missing files. - Empty files. -
Malformed rows. - Duplicate IDs. - Quoted CSV fields. - Failed writes
and recovery behavior.

## 8. Build Configuration

`CMakeLists.txt` should progressively add source files as they are
created. The first milestone only needs `main.cpp` and
`BankAccount.cpp`.

Initial configuration:

``` cmake
cmake_minimum_required(VERSION 3.20)

project(BankSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BankSimulator
    src/main.cpp
    src/BankAccount.cpp
)

target_include_directories(BankSimulator PRIVATE include)
```

When tests are added, use `enable_testing()`, add the GoogleTest
dependency, create a test executable, and register tests with CTest.

## 9. Implementation Order and Definition of Done

  -----------------------------------------------------------------------
  Step                    Component               Definition of done
  ----------------------- ----------------------- -----------------------
  1                       Project setup and       Builds with CMake and
                          `BankAccount`           basic operations work

  2                       Unit tests              Valid and invalid
                                                  account operations are
                                                  tested

  3                       Customer                Customer model and
                                                  validation tests exist

  4                       Account subclasses      Checking/savings
                                                  behavior is covered by
                                                  tests

  5                       Transaction             Records are created and
                                                  validated

  6                       Bank service            Workflows operate
                                                  through service methods

  7                       Console UI              Menus call services
                                                  rather than changing
                                                  state directly

  8                       CSV repositories        Data survives restart
                                                  and malformed input is
                                                  handled

  9                       Authentication          Password hashing and
                                                  access control are
                                                  tested

  10                      SQL repository          Same service behavior
                                                  works with SQL
                                                  persistence
  -----------------------------------------------------------------------

## 10. Design Decisions to Revisit

Record decisions here as the implementation evolves:

1.  Whether account objects are stored by value or through polymorphic
    smart pointers.
2.  The final domain-operation result/error type.
3.  The CSV parser strategy and schema versioning approach.
4.  Transfer consistency and transaction/ledger representation.
5.  Password-hashing library and configuration.
6.  Whether SQLite is sufficient or PostgreSQL is also needed.
7.  The concurrency model, if multi-user simulation is added.

Keep this file updated whenever class names, function signatures,
schemas, or responsibilities change.

BankSimulator/
│
├── include/
│   ├── BankAccount.h
│   ├── Customer.h
│   ├── CheckingAccount.h
│   ├── SavingsAccount.h
│   └── Transaction.h
│
├── src/
│   ├── main.cpp
│   ├── BankAccount.cpp
│   ├── Customer.cpp
│   ├── CheckingAccount.cpp
│   ├── SavingsAccount.cpp
│   └── Transaction.cpp
│
├── data/
│   ├── accounts.csv
│   ├── customers.csv
│   └── transactions.csv
│
├── tests/
│   └── BankAccountTests.cpp
│
├── CMakeLists.txt
├── .gitignore
└── README.md