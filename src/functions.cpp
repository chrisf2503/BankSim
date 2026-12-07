#include "functions.h"
#include <random> 
#include <vector>

uint32_t genAccountID(const std::vector<int> & accountIDList){
    //Example ID 34-34234
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> suffix(11111, 99999);
    int id, i;
    bool is_valid = 0;
    while(!is_valid){
        id = 3200000+suffix(rng);
        for( i = 0; i < accountIDList.size(); i++){
            if(accountIDList[i] == id){
                break;
            }
        }
        if(accountIDList[i]== id){
            continue;
        }
        break;
    }
    return id;
}