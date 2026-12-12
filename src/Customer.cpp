#include "Customer.h"
Customer::Customer(): 
    customer_id(0), account_id(0), fullName(""), password(""), email("")
{
}
Customer::Customer(const uint32_t &id): 
    customer_id(id), account_id(0), fullName(""), password(""), email("")
{
} 
Customer::Customer(
    const uint32_t &id, const uint32_t & account_id, 
    const std::string & fullname, const std::string & password,
    const std::string & email
): 
    customer_id(id), account_id(account_id), fullName(fullname), password(password), email(email)
{
}
uint32_t Customer::getCustomerId() const {
    return customer_id;
}
uint32_t Customer::getAccountId() const {
    return account_id;
}
std::string Customer::getFullname() const {
    return fullName;
}
std::string Customer::getPassword() const {
    return password;
}
std::string Customer::getEmail() const {
    return email;
}

void Customer::setCustomerId(const uint32_t &id) {
    this->customer_id = id;
}
void Customer::setAccountId(const uint32_t &account_id) {
    this->account_id = account_id;
}
void Customer::setFullName(const std::string &fullname) {
    this->fullName = fullname;
}
void Customer::setPassword(const std::string &password) {
    this->password = password;
}
void Customer::setEmail(const std::string &email) {
    this->email = email;
}   

bool Customer::operator== (const Customer &comp) const {
    return this->customer_id == comp.customer_id;
}
