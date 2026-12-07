#include "BankAccount.h"

BankAccount::BankAccount(const std::string & customerID): customerID(customerID){
    this->accountNumber = 0;//Generate a unique number
    this->date_opened = "YYYY/MM/DD";
}

BankAccount::BankAccount(
    const std::string & customerID,
    const uint32_t& accountNumber, 
    const std::string date_opened
): customerID(customerID), accountNumber(accountNumber), date_opened(date_opened)
{}

std::string BankAccount::get_customerID() const{
    return this->customerID;
}

uint32_t BankAccount::get_accountID() const{
    return this->accountNumber;
}

std::string BankAccount::get_openedDate() const {
    return this->date_opened;
}

bool BankAccount::operator==(const BankAccount & comp)const{
    return (this->accountNumber == comp.accountNumber);
}

bool BankAccount::operator<(const BankAccount & comp) const{
    return this->accountNumber < comp.accountNumber;
}
bool BankAccount::operator>(const BankAccount & comp) const{
    return this->accountNumber > comp.accountNumber;
}