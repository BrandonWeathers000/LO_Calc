#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

#include "dynamicArrayLib.h"

void handle_a(){
    printf("You pressed a.");
}

void handle_b(){
    printf("You pressed b.");
}

void handle_c(){
    printf("You pressed c.");
}

int main() {
    initscr();

    // Setting up LoList
    LoList myLoList;
    myLoList.ptr = malloc(sizeof(double));
    myLoList.size = 0;
    myLoList.capacity = 1;
    myLoList.allWholeNumbers = true;
    if(myLoList.ptr == NULL) return 1;

    push(&myLoList, 1.0);
    push(&myLoList, 2.0);
    push(&myLoList, 3.0);
    push(&myLoList, 4.0);
    push(&myLoList, 5.0);

    int userInput = '?';

    while(userInput != 'q'){
        printw("=====Hello world=====\n");
        printw("Please select from the following:\n");
        printw("- Add elements (+)\n");
        printw("- Subtract elements (-)\n");
        printw("- Multiply elements (*)\n");
        printw("- Divide elements (/)\n");
        printw("- Quit (q)\n");
        printw("\n=====List=====\n");

        printLoList(myLoList);

        userInput = getch();

        // Traditional operations
        if(userInput == '+'){
            tradAdd(&myLoList);
        }else if(userInput == '-'){
            tradSub(&myLoList);
        }else if(userInput == '*'){
            tradMult(&myLoList);
        }else if(userInput == '/'){
            tradDiv(&myLoList);
        }else if(userInput >= '0' && userInput <= '9'){
            double userNumber = (double) userInput - '0'; // Subtracting the char '0' actually converts the
            printw("Input: %lf\n", userNumber);           // ASCII sequence to the proper numerical value
            push(&myLoList, userNumber);
        }

        erase();
        refresh();
    }
    free(myLoList.ptr);
    endwin();

    return 0;
}

