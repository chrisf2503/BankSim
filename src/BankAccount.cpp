
#include "BankAccount.h"
//Baisc Constructor 
BankAccount::BankAccount(const std::string& accountNumber)
    : accountNumber(accountNumber), balanceCents(0) {
}

BankAccount::BankAccount(const std::string& accountNumber, int64_t balanceCents):
accountNumber(accountNumber), balanceCents(balanceCents){}

bool BankAccount::deposit(std::int64_t amountCents) {

    if (amountCents <= 0) {
        return false;
    }

    balanceCents += amountCents;
    return true;
}

bool BankAccount::withdraw(std::int64_t amountCents) {

    if (amountCents <= 0 || amountCents > balanceCents) {
        return false;
    }

    balanceCents -= amountCents;
    return true;
}

std::string BankAccount::getAccountNumber() const {
    return accountNumber;
}

std::int64_t BankAccount::getBalanceCents() const {
    return balanceCents;
}
