#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <math.h>

#include "dynamicArrayLib.h"

double extractUserInput(int userInput[], int userInputSize){
    int result = 0.0;

    for(int i = 0; i < userInputSize; i++){
        result += userInput[i] * pow(10, userInputSize - 1 - i);
    }

    return (double) result;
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

    int firstKeystroke = 0;
    int userInput;
    int userNum[100];
    int userNumSize = 0;

    push(&myLoList, 1.00);
    push(&myLoList, 2.00);
    push(&myLoList, 3.00);
    push(&myLoList, 4.00);
    push(&myLoList, 5.00);

    while(userInput != 'q'){

        printw("\n-----List-----\n");
        printLoList(myLoList);

        if(!firstKeystroke){
            printw("Input: ?\n");
        }else{
            printw("Input: %.0lf\n", extractUserInput(userNum, userNumSize));
        }

        userInput = getch();

        // Traditional operations
        if(userInput == '+'){
            double result = add(myLoList.ptr[myLoList.size - 2], myLoList.ptr[myLoList.size - 1]);
            integrateResult(&myLoList, result, 1);
        }else if(userInput == '-'){
            double result = sub(myLoList.ptr[myLoList.size - 2], myLoList.ptr[myLoList.size - 1]);
            integrateResult(&myLoList, result, 1);
        }else if(userInput == '*'){
            double result = mult(myLoList.ptr[myLoList.size - 2], myLoList.ptr[myLoList.size - 1]);
            integrateResult(&myLoList, result, 1);
        }else if(userInput == '/'){
            double result = divi(myLoList.ptr[myLoList.size - 2], myLoList.ptr[myLoList.size - 1]);
            integrateResult(&myLoList, result, 1);
        }else if(userInput >= '0' && userInput <= '9'){
            userNum[userNumSize] = userInput - '0'; // Adjusting for ASCII code and casting to int
            userNumSize++;

            firstKeystroke = 1;
        }else if(userInput == '\n'){
            push(&myLoList, extractUserInput(userNum, userNumSize));

            // Clearning the array
            for (int i = 0; i < 100; i++) {
                userNum[i] = 0;
            }

            firstKeystroke = 0;
        }else{
            printw("ERROR!");
        }

        erase();
        refresh();
    }
    
    free(myLoList.ptr);
    endwin();

    return 0;
}
