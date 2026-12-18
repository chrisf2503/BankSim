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

TEST_CASE("Valid Emails"){
    std::vector<std::string> emails = {
    "john.doe@example.com",
    "john123@example.org",
    "john_doe@example.net",
    "john+work@example.com",
    "john@sub.example.com",
    "johndoe.example.com",
    "john@@example.com",
    "@example.com",
    "john doe@example.com",
    "john..doe@example.com"};
    std::vector<bool> expected = {
    true,
    true,
    true,
    true,
    true,
    false,
    false,
    false,
    false,
    false};
}

