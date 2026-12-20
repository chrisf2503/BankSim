#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "doctest.h"
#include "../src/functions.cpp"
#include <vector>

std::vector<int> listOfID = {324125325,324234554, 324958385, 324549394};

TEST_CASE("Test if an Account_ID already exist"){
    
    CHECK(!if_exist(324234554, listOfID));
    CHECK(if_exist(323432942, listOfID));

}

TEST_CASE("Testing if Generater works"){
    int i = 5, first2Digits, remaining; 
    bool between;
    while(i > 0){
        listOfID.push_back(genAccountID(listOfID));
        i--;
    }
    for(int i = listOfID.size()-1; i >= 0; i--){
        first2Digits = listOfID[i] / 10000000;
        remaining = listOfID[i] % 10000000;
        CHECK(first2Digits == 32);
        between = remaining >= 1111111 && remaining <= 9999999;
        CHECK(between);
    }
}

TEST_CASE("Generate ID"){
    listOfID.clear();
    int i = 5, first2Digits, remaining; 
    bool between;
    while(i > 0){
        listOfID.push_back(generateID(32,listOfID));
        i--;
    }
    while(i < 5){
        listOfID.push_back(generateID(14,listOfID));
        i++;
    }
    //just want to test the new entries, not exisiting one
    for(int i = 0; i < listOfID.size(); i++){
        if(i < 5){
            first2Digits = listOfID[i] / 10000000;
            remaining = listOfID[i] % 10000000;
            CHECK(first2Digits == 32);
            
        }else{
            first2Digits = listOfID[i] / 10000000;
            remaining = listOfID[i] % 10000000;
            CHECK(first2Digits == 14);
        }
        between = remaining >= 1111111 && remaining <= 9999999;
        CHECK(between);
    }
}
TEST_CASE("Encrypt password"){
    std::string samp1 = " aA ";
    std::string out = encryptPassword(samp1);
    CHECK(samp1 != out);
    CHECK(samp1.length() == out.length());
}

TEST_CASE("Valid Locals"){
    std::vector<std::string> validLocals = {
    "john",
    "john123",
    "john.doe",
    "john.doe.smith",
    "john+work",
    "john_doe",
    "john-doe",
    "123456",
    "!#$%&'*+-/=?^_",
    "j.o.h.n",
    "JOHN",
    "john~doe",
    "john{doe}",
    "john`doe",
    "john!doe"
    };
    std::vector<std::string> invalidLocals = {
    ".john",
    "john.",
    "john..doe",
    "john doe",
    "john@doe",
    "john(doe)",
    "john[doe]",
    "john\\doe",
    "john,doe",
    "",
    "john<doe>",
    "john:doe",
    "john;doe",
    "john\"doe",
    "john\t doe"
    };
    for (const auto& local : validLocals) {
        CAPTURE(local);
        CHECK(validLocal(local) == true);
    }

    for (const auto& local : invalidLocals) {
        CAPTURE(local);
        CHECK(validLocal(local) == false);
    }
}

TEST_CASE("Test Subdomain"){
    std::vector<std::string> subdomains = {
        "mail",                  // 1
        "Mail",                  // 2
        "mail123",               // 3
        "123",                   // 4
        "my-mail",               // 5
        "mail--server",          // 6
        "mail.support",          // 7
        "mail.support.us",       // 8
        "a",                     // 9
        "123-mail",              // 10
        "MAIL-SERVER",           // 11
        std::string(63, 'a'),    // 12
        "-mail",                 // 13
        "mail-",                 // 14
        ".mail",                 // 15
        "mail.",                 // 16
        "mail..server",          // 17
        "mail.-server",          // 18
        "mail-.server",          // 19
        "mail_server",           // 20
        "mail server",           // 21
        "mail@server",           // 22
        "mail/server",           // 23
        "",                      // 24
        std::string(64, 'a')     // 25
    };
    std::vector<bool> expected = {
        true,     // 1
        true,     // 2
        true,     // 3
        true,     // 4
        true,     // 5
        true,     // 6
        true,     // 7
        true,     // 8
        true,     // 9
        true,     // 10
        true,     // 11
        true,     // 12
        false,    // 13
        false,    // 14
        false,    // 15
        false,    // 16
        false,    // 17
        false,    // 18
        false,    // 19
        false,    // 20
        false,    // 21
        false,    // 22
        false,    // 23
        false,    // 24
        false     // 25
    };
    for(int i = 0; i < expected.size(); i++){
        CAPTURE(subdomains[i]);
        CHECK(validSubdomain(subdomains[i]) == expected[i]);
    }
}
