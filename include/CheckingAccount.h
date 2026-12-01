#include "BankAccount.h"
#include <cstdint>
#include <string>

class CheckingAccount : public BankAccount {
private:
    std::int64_t monthlyFeeCents;

public:
    explicit CheckingAccount
    (
        const std::string& accountNumber, 
        const std::int64_t monthlyFeeCents
    );
    explicit CheckingAccount(
        const std::string& accountNumber,
        const std::int64_t balanceCents,
        const std::int64_t monthlyFeeCents
    );
    void applyMonthlyFee();
};