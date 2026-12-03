#include <ncurses.h>
#include "Menu.h"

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

    int selection = 0;
    int choice = 0;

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
        int input = getch();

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
int ExistingAccount(){
    initscr();
    //make account and password into pairs
    char account[12] = {};
    std::string account_id;
    char display_message[30] = "";
    char password[30] = "";
    std::string message = "Enter valid Account ID";
    bool ifexit = false;
    // int input;
    //int key;
    
    while(!ifexit){

        clear();
        mvprintw(0,0, "EXIT");
        mvprintw(2,5, "%s",display_message);
        mvprintw(5,5,"LOGIN SCREEN");
        //We want to be able to shift up and down so user can go back to account id 
        mvprintw(7,5, "Account ID: ");
        mvprintw(8,5, "Password: ");
        mvprintw(10,5, "Press Enter");
        refresh();
        
        mvgetnstr(7,20, account, 11);
        mvgetnstr(8,20, password, 30);
        account_id = account;

        // input = getch();        


        //Check that Account id has a length of 11
        if(account_id.length() != 11){
            std::strncpy(display_message,message.c_str(), sizeof(display_message)-1);
            std::memset(account,0,sizeof(account));
            account_id.clear();
            continue;
        }
        //include a else if to check with the records that we have that Account;
        else{
            ifexit = true;
        }
        // key = getch();
        // if((key == '\n' || key == KEY_ENTER) && is_valid)  {
        //     ifexit = true;
        // }
    }
    //at some point we should detect when user press esc in order to go back a menu 
    return 0;
}

