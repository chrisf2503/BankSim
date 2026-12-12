
#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>

class BankAccount {
private:
    uint32_t accountNumber;
    const uint32_t customerID;
    std::string date_opened;

public:
    // Constructor
    explicit BankAccount(const uint32_t & customerID);
    BankAccount(const uint32_t & customerID, const uint32_t& accountNumber, const std::string date_opened);
    
    
    //Accessor
    uint32_t get_customerID() const;
    uint32_t get_accountID() const;
    std::string get_openedDate() const;

    //Overrider
    bool operator== (const BankAccount &comp) const;
    bool operator<(const BankAccount &comp)const;
    bool operator>(const BankAccount &comp) const;
};

#endif
