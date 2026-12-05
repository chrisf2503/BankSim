
#include <iostream>
#include <limits>
#include <fstream>
#include <map>

#include "BankAccount.h"
#include "Menu.h"

// Function declarations
void displayMenu();
void handleMenu(BankAccount& account);

int main() {    
    // std::fstream fio;
    // fio.open("./records/BankAccountRecords.txt", std::ios::in | std::ios::out);
    // if(!fio.is_open()){
    //     std::cout << "file doesnt exist" << std::endl;
    // }
    // std::string account_num;
    // getline(fio, account_num);
    // getline(fio, account_num);

    // int64_t balance;
    // std::map<std::string, BankAccount> account_list;
    // while(fio >> account_num >> balance){
    //     account_list.emplace(account_num,  BankAccount(account_num, balance));
    // }

    int selection;
    int term = 0;
    while(term != -1){
        selection = showStartingMenu();
        switch (selection)
        {
            case 1:
                std::cout << "Creating new account...\n";
                //Here we want to make a new Account with a unique acount number(non-exisiting account ID) and with a balance of $0.00
                break;

            case 2:
                std::cout << "Accessing existing account...\n";
                if(ExistingAccount()){
                    continue;
                }
                term = -1;
                //We want user to input there account number to see if it exisit or not, if it does then we will retrieve it
                //not until user input a valid account number
                break;

            case -1:
                std::cout << "Exiting application...\n";
                term = -1;
        }
    }
    
}
