
#include <iostream>
#include <limits>

#include "BankAccount.h"

// Function declarations
void displayMenu();
void handleMenu(BankAccount& account);

int main() {
    
    // Initialize application
    BankAccount account("100001");

    std::cout << "================================\n";
    std::cout << "       BANK SIMULATOR\n";
    std::cout << "================================\n";

    // Start application
    handleMenu(account);

    std::cout << "\nThank you for using Bank Simulator!\n";

    return 0;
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
