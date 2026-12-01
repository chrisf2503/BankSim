#include "CheckingAccount.h"

CheckingAccount::CheckingAccount
(
    const std::string& accountNumber, 
    const std::int64_t monthlyFeeCents
)
    : BankAccount(accountNumber),
      monthlyFeeCents(monthlyFeeCents) {
}

CheckingAccount::CheckingAccount
(
    const std::string& accountNumber, 
    const std::int64_t balanceCents,
    const std::int64_t monthlyFeeCents
)
    : BankAccount(accountNumber, balanceCents),
      monthlyFeeCents(monthlyFeeCents) {
}

void CheckingAccount::applyMonthlyFee(){
    BankAccount::balanceCents -= monthlyFeeCents;
}