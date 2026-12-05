
#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <cstdint>
#include <string>

class BankAccount {
protected:
    const int accountNumber;
    const std::string customerID;
    const std::string date_opened;

public:
    // Constructor
    explicit BankAccount(const std::string & customerID);
    BankAccount(const std::string & customerID, const int& accountNumber, const std::string date_opened);
    
    //Mutator
    virtual bool deposite();
    virtual bool withdraw();
    
    //Accessor
    std::string get_customerID() const;
    int get_accountID() const;
    std::string get_openedDate() const;

};

#endif
