
#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>

class BankAccount {
private:
    uint32_t accountNumber;
    const std::string customerID;
    std::string date_opened;

public:
    // Constructor
    explicit BankAccount(const std::string & customerID);
    BankAccount(const std::string & customerID, const uint32_t& accountNumber, const std::string date_opened);
    
    
    //Accessor
    std::string get_customerID() const;
    uint32_t get_accountID() const;
    std::string get_openedDate() const;

    //Overrider
    bool operator== (const BankAccount &comp) const;
    bool operator<(const BankAccount &comp)const;
    bool operator>(const BankAccount &comp) const;
};

#endif
