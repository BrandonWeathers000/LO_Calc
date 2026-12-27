#include <stdio.h>
#include <stdlib.h>

#include "dynamicArrayLib.h"

int main() {
    LoList myLoList;

    // Give it default values
    myLoList.ptr = malloc(sizeof(double));
    myLoList.size = 0;
    myLoList.capacity = 1;
    myLoList.allWholeNumbers = true;
    if(myLoList.ptr == NULL) return 1;

    printf("Old list:\n");
    push(&myLoList, 1'000.0);
    printLoList(myLoList);

    tradLogTen(&myLoList);
    printf("\nNew list:\n");
    printLoList(myLoList);

    return 1;
}
