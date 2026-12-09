#include <random> 
#include <vector>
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
uint32_t genAccountID(const uint8_t header, const std::vector<int> & accountIDList){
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
    for(int i = 0; i < accountIDList.size(); i++){
        if(accountIDList[i] == id){
            return false;
        }
    }
    return true;
    
}