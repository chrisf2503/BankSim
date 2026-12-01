#include "CheckingAccount.h"

CheckingAccount::CheckingAccount
(
    const std::string& accountNumber, 
    const std::int16_t monthlyFeeCents
)
    : BankAccount(accountNumber),
      monthlyFeeCents(monthlyFeeCents) {
}