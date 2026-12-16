#include <algorithm>
#include <ncurses.h>
#include "Menu.h"
#include "functions.cpp"
int showStartingMenu()
{
    // Initialize ncurses
    initscr();

    // Enable keyboard input
    keypad(stdscr, TRUE);

    // Enable mouse events
    mousemask(
        ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION,
        nullptr
    );

    // Hide terminal cursor
    curs_set(0);

    int && selection = 0;
    int && choice = 0;

    MEVENT event;

    while (choice == 0)
    {
        clear();
      //mvprintw(x, y, "Some text"); Print "some text at the coordinate (x,y)"  
        mvprintw(2, 5, "BANKING SYSTEM");
        mvprintw(3, 5, "Select an option:");

        // Highlight currently selected option
        if (selection == 1)
            attron(A_REVERSE);

        mvprintw(5, 5, "1. New Account");

        if (selection == 1)
            attroff(A_REVERSE);

        if (selection == 2)
            attron(A_REVERSE);

        mvprintw(7, 5, "2. Existing Account");

        if (selection == 2)
            attroff(A_REVERSE);

        mvprintw(10, 5, "Press ESC to exit.");

        refresh();
        //end of the highlighted Section

        //Keyboard input sections
        // Capture user input
        int && input = getch();

        // Keyboard navigation
        if (input == KEY_UP)
        {
            selection = 1;
        }
        else if (input == KEY_DOWN)
        {
            selection = 2;
        }
        //Checks if user pressed Enter 
        else if (input == '\n' && selection != 0)
        {
            choice = selection;
        }
        //end of Keyboard Section

        // Mouse interaction
        else if (input == KEY_MOUSE)
        {
            if (getmouse(&event) == OK)
            {
                // Check if mouse is hovering over option 1
                if (event.y == 5 &&
                    event.x >= 5 && event.x <= 25)
                {
                    selection = 1;
                }

                // Check if mouse is hovering over option 2
                else if (event.y == 7 &&
                         event.x >= 5 && event.x <= 25)
                {
                    selection = 2;
                }

                // Check for mouse click
                if (event.bstate & BUTTON1_CLICKED)
                {
                    if (selection != 0)
                        choice = selection;
                }
            }
        }

        // Exit
        //When user inputs esc == 27
        else if (input == 27)
        {
            choice = -1;
        }
    }

    // Restore terminal
    endwin();

    return choice;
}
//ExistingAccount(const std::vector<string> & accounts)

int ExistingAccount() {
    initscr();
    keypad(stdscr, TRUE);
    noecho();
    curs_set(1);

    int && selection = 1;

    std::string account;
    std::string password;
    std::string censor;
    bool && ifexit = false;
    bool && esc = false;
    while (!ifexit) {

        clear();

        mvprintw(0, 0, "Press ESC to exit");
        mvprintw(5, 5, "LOGIN SCREEN");

        // Account field
        if (selection == 1)
            attron(A_REVERSE);

        mvprintw(7, 5, "Account ID: %-20s", account.c_str());

        if (selection == 1)
            attroff(A_REVERSE);

        // Password field
        if (selection == 2)
            attron(A_REVERSE);

        mvprintw(8, 5, "Password: %-20s", censor.c_str());

        if (selection == 2)
            attroff(A_REVERSE);

        mvprintw(10, 5, "Press ENTER to continue");

        refresh();

        int input = getch();

        switch (input) {

            case KEY_UP:
                if (selection > 1)
                    selection--;
                break;

            case KEY_DOWN:
                if (selection < 2)
                    selection++;
                break;

            case 10: // ENTER
            case KEY_ENTER:
                //check if Account exist
                if (selection == 1) {
                    if (account.length() != 11) {
                        mvprintw(2, 5, "Account ID must be 11 characters");
                        refresh();
                        getch();
                    }
                    else {
                        selection = 2;
                    }
                }
                //Check if password match
                else if (selection == 2) {
                    if (password.empty()) {
                        mvprintw(2, 5, "Password cannot be empty");
                        refresh();
                        getch();
                    }
                    else {
                        ifexit = true;
                    }
                }
                //Check if the user is valid here
                break;

            case 27: // ESC
                esc = true;
                ifexit = true;
                break;

            case KEY_BACKSPACE:
            case 127:
            case 8:

                if (selection == 1 && !account.empty())
                    account.pop_back();

                else if (selection == 2 && !password.empty()){
                    password.pop_back();
                    censor.pop_back();
                }
                break;

            default:

                if (input >= 32 && input <= 126) {

                    if (selection == 1 && account.length() < 11)
                        account += static_cast<char>(input);

                    else if (selection == 2 && password.length() < 29){
                        password += static_cast<char>(input);
                        censor += '*';
                    }
                }

                break;
        }
    }

    endwin();

    return esc;
}
int CreatingAccount()
{
    initscr();
    keypad(stdscr, TRUE);
    noecho();
    curs_set(1);

    int && selection = 1;

    std::string email, password, fullname, retyped;

    bool && ifexit = false;
    bool && esc = false;

    while(!ifexit){
        clear();
        mvprintw(0, 0, "Press ESC to exit");
        mvprintw(5, 5, "CREATE AN ACCOUNT SCREEN");
        mvprintw(7,5, "Full name: ", fullname.c_str());
        //email must have a @ and a . {net, com, gov, etc}
        mvprintw(9,5, "Email: ", email.c_str());
        //password has to be more than a length of 5 and must have the following:
        // at least one upper case, one lower case, one number and special character
        mvprintw(11,5, "Password: ", password.c_str());

        mvprintw(13,5, "Retype Password:", retyped.c_str() );
        
        refresh();

        int input = getch();
        
        switch (input)
        {
        case 27:
            ifexit = true;
            esc = true;
            break;
        
        default:
            break;
        }
        
    }

    endwin();

    return esc;
    
}
