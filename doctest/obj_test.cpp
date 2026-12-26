#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "doctest.h"
#include "Customer.h"
#include "functions.cpp"
TEST_CASE("Creating User Account"){
    Customer c1 {}; 
    uint32_t cid = generateID(14,{});
    uint32_t accId = generateID(34,{});
    std::string name = "Jane Doe";
    std::string password = "random";
    std::string password2 = "R32@vmei3";
    std::string email = "Jan32doe@gmail.com";
    std::string encrypt = encryptPassword(password2);
    CHECK(isPasswordValid(password) != true);
    CHECK(isPasswordValid(password2));
    CHECK(isEmailValid(email));
    CHECK(encrypt != password2);
    Customer c = {cid, accId, name, encrypt ,email};
    CHECK(c == Customer{cid});
}
