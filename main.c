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

    push(&myLoList, 1.0);
    push(&myLoList, 2.0);
    push(&myLoList, 3.0);
    push(&myLoList, 4.0);
    push(&myLoList, 5.0);
    printf("Old list:\n");
    printLoList(myLoList);

    combination(&myLoList);
    printf("\nNew list:\n");
    printLoList(myLoList);

    free(myLoList.ptr);

    return 0;
}
