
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
    std::fstream fio;
    fio.open("./records/BankAccountRecords.txt", std::ios::in | std::ios::out);
    if(!fio.is_open()){
        std::cout << "file doesnt exist" << std::endl;
    }
    std::string account_num;
    getline(fio, account_num);
    getline(fio, account_num);

    int64_t balance;
    std::map<std::string, BankAccount> account_list;
    while(fio >> account_num >> balance){
        account_list.emplace(account_num,  BankAccount(account_num, balance));
    }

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
    

    //continue from trying to get valid user input 
    // for(auto record: account_list){
    //     std::cout << record.first << " " << "$" << record.second.getBalanceCents() / 100 << std::endl;
    // }

    // Initialize application
    // BankAccount account("100001");

    // std::cout << "================================\n";
    // std::cout << "       BANK SIMULATOR\n";
    // std::cout << "================================\n";

    // // Start application
    // handleMenu(account);

    // std::cout << "\nThank you for using Bank Simulator!\n";

    // return 0;
}

// Display banking menu
void displayMenu() {

    std::cout << "\n========== MAIN MENU ==========\n";
    std::cout << "1. View Account Balance\n";
    std::cout << "2. Deposit Funds\n";
    std::cout << "3. Withdraw Funds\n";
    std::cout << "4. Exit\n";
    std::cout << "===============================\n";

    std::cout << "Select an option: ";
}

// Handle menu selections
void handleMenu(BankAccount& account) {

    int choice = 0;
    bool running = true;

    while (running) {

        displayMenu();

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Enter a number.\n";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            continue;
        }

        switch (choice) {

            case 1:
                std::cout << "\nAccount Number: "
                          << account.getAccountNumber();

                std::cout << "\nCurrent Balance: $"
                          << account.getBalanceCents() / 100.0
                          << '\n';
                break;

            case 2: {
                std::int64_t amount;

                std::cout << "Enter deposit amount in cents: ";
                if (!(std::cin >> amount)) {
                    std::cout << "Invalid amount.\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),
                        '\n'
                    );
                    break;
                }

                if (account.deposit(amount)) {
                    std::cout << "Deposit successful!\n";
                } else {
                    std::cout << "Deposit declined.\n";
                }

                break;
            }

            case 3: {
                std::int64_t amount;

                std::cout << "Enter withdrawal amount in cents: ";
                if (!(std::cin >> amount)) {
                    std::cout << "Invalid amount.\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),
                        '\n'
                    );
                    break;
                }

                if (account.withdraw(amount)) {
                    std::cout << "Withdrawal successful!\n";
                } else {
                    std::cout << "Withdrawal declined.\n";
                }

                break;
            }

            case 4:
                running = false;
                break;

            default:
                std::cout << "Invalid menu selection.\n";
        }
    }
}
