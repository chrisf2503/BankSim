#include <random> 
#include <vector>
#include <cmath>
#include <string>
#include <regex>
#include <cstdint>
bool if_exist(const uint32_t &id, const std::vector<int> & accountIDList);

uint32_t genAccountID(const std::vector<int> & accountIDList){
    //Example ID 34-34234
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> suffix(1111111, 9999999);
    int id;
    while(true){
        id = 32 * pow(10,7) +suffix(rng);
        if(!if_exist(id,accountIDList)){
            continue; 
        }
        break;
    }
    return id;
}
//We want to use this in order to now generate specific ID 
//genAccountID(32,{AccountList}) -> ID for account
//genAccontID(14, {CustomerList}) -> ID for customer
//therefore we dont need to make a specifc function for evrything s
//Since we only need a finite amount of number to create specific ID
uint32_t generateID(const uint8_t header, const std::vector<int> & accountIDList){
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> suffix(1111111, 9999999);
    int id;
    while(true){
        id = header * pow(10,7) +suffix(rng);
        if(!if_exist(id,accountIDList)){
            continue; 
        }
        break;
    }
    return id;
}
bool if_exist(const uint32_t &id, const std::vector<int> & accountIDList){
    for(size_t i = 0; i < accountIDList.size(); i++){
        if(static_cast<uint32_t>(accountIDList[i]) == id){
            return false;
        }
    }
    return true;
    
}

//This is just for starter but think about a clever one later
std::string encryptPassword(const std::string &password)  {
    uint total = 0;
    for(char c : password){
        total += c;
    }
    int number = std::floor(128/password.length());
    uint n = total % number;
    std::string encrypted = "";
    for(char c : password){
        if( c * n > 127){
            encrypted += static_cast<char>(((c * n) + 32) % 128);        
        }else {
            encrypted += static_cast<char>(c * n );
        }

    }
       
    return encrypted;
}
//"local@subdomain.TLD"
//To be implemented 
bool validLocal(const std::string& local) {
    std::regex pattern(R"([()<>\[\]:;@\\,"\s])");
    return !(
        std::regex_search(local, pattern) || local.length() < 1 ||
        local.length() > 64 ||
        std::regex_search(local, std::regex(R"(^\.|\.\.|\.$)"))
    );
}
bool validSubdomain(const std::string & subdomain){
    std::regex pattern(R"([!@#$%^&*()+=_\s\/?<>:;])");
    return !(
        std::regex_search(subdomain, pattern) || subdomain.length() < 1 ||
        subdomain.length() > 63 ||
        std::regex_search(subdomain, std::regex(R"(^\-|\-$|^\.|\.\.|\.$|-\.|\.-)"))
    );
}
bool validTLD(const std::string & TLD);
//To be implemented
bool isEmailValid(const std::string & email){
    //Need to check valid local, subdomai, TLD
    return true;
}
bool isPasswordValid(const std::string & password){
    return password.length() >=9 &&
    std::regex_search(password, std::regex("[a-z]")) &&
    std::regex_search(password, std::regex("[A-Z]")) &&
    std::regex_search(password, std::regex("[0-9]")) &&
    std::regex_search(password, std::regex("[[:punct:]]"));
}