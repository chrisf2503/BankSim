
#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>

class BankAccount {
protected:
    std::string accountNumber;
    std::int64_t balanceCents;

public:
    // Constructor
    explicit BankAccount(const std::string& accountNumber);

    // Banking operations
    bool deposit(std::int64_t amountCents);
    bool withdraw(std::int64_t amountCents);

    // Getters
    std::string getAccountNumber() const;
    std::int64_t getBalanceCents() const;
};

#endif
