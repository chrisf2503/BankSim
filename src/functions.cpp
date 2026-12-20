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
bool validLocal(const std::string& local) {
    std::regex pattern(R"([^a-zA-Z0-9!#$%&'*+/=?^_`{|}~.-])");
    return !(
        std::regex_search(local, pattern) ||
        local.length() < 1 ||
        local.length() > 64 ||
        std::regex_search(local, std::regex(R"(^\.|\.\.|\.$)"))
    );
}

bool validSubdomain(const std::string & subdomain){
    std::regex pattern(R"([^a-zA-Z0-9.-])");
    return !(
        std::regex_search(subdomain, pattern) ||
        subdomain.length() < 1 ||
        std::regex_search(subdomain, std::regex(R"([^.]{64,})")) ||
        std::regex_search(subdomain, std::regex(R"(^\-|\-$|^\.|\.\.|\.$|-\.|\.-)"))
    );
}

bool validTLD(const std::string & TLD){
    return std::regex_match(TLD, std::regex(R"([a-zA-Z]{3})"));
}

bool isEmailValid(const std::string & email){
    size_t at = email.find('@');
    size_t dot = email.rfind('.');
    if(
        at == std::string::npos ||
        email.find('@', at + 1) != std::string::npos ||
        dot == std::string::npos ||
        dot <= at ||
        email.length() > 254
    ){
        return false;
    }
    return (
        validLocal(email.substr(0, at)) &&
        validSubdomain(email.substr(at + 1, dot - at - 1)) &&
        validTLD(email.substr(dot + 1))
    );
}
bool isPasswordValid(const std::string & password){
    return password.length() >=9 &&
    std::regex_search(password, std::regex("[a-z]")) &&
    std::regex_search(password, std::regex("[A-Z]")) &&
    std::regex_search(password, std::regex("[0-9]")) &&
    std::regex_search(password, std::regex("[[:punct:]]"));
}