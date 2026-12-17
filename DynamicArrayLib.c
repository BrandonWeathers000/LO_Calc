#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Lib code
typedef struct {
    double* ptr;
    size_t size;
    size_t capacity;
    bool allWholeNumbers;
}LoList;

void growArray(LoList *myLoList) {
    myLoList->capacity *= 2;

    double *new_ptr = realloc(myLoList->ptr, myLoList->capacity * sizeof(double));

    if (new_ptr == NULL){
        printf("[ ERROR ]");
        return;
    }

    myLoList->ptr = new_ptr;
}

void push(LoList *myLoList, double value) {
    if(myLoList->size == myLoList->capacity) {
        growArray(myLoList);
    }

    if((double) (int) value != value) {
        myLoList->allWholeNumbers = false;
    }

    myLoList->ptr[myLoList->size] = value;
    myLoList->size++;
}

void pop(LoList *myLoList) {
    if((int) myLoList->size  == 0) {
        growArray(myLoList);
    }
}

void clearLoList(LoList *myLoList){
    free(myLoList->ptr);
    myLoList->ptr = malloc(sizeof(double));
    myLoList->size = 0;
    myLoList->capacity = 1;
}

/*
  By defualt, show only integers.
  Use arbitrary percession only when non-zero values are with current element.
*/
void printLoList(LoList myLoList){
    if(myLoList.allWholeNumbers == true) {
        for(int i = 0; i < (int) myLoList.size; i++){
            printf("%.0lf\n", myLoList.ptr[i]);
        }
    }else{
        for(int i = 0; i < (int) myLoList.size; i++){
            printf("%lf\n", myLoList.ptr[i]);
        }
    }
}

// Traditional arthmetic operations
double traditionalAdd(LoList myLoList){
    return (myLoList.ptr[myLoList.size - 2] + myLoList.ptr[myLoList.size - 1]);
}

double traditionalSubtract(LoList myLoList){
    return (myLoList.ptr[myLoList.size - 2] - myLoList.ptr[myLoList.size - 1]);
}

double traditionalMultiply(LoList myLoList){
    return (myLoList.ptr[myLoList.size - 2] * myLoList.ptr[myLoList.size - 1]);
}

double traditionalDivide(LoList myLoList){
    return (myLoList.ptr[myLoList.size - 2] / myLoList.ptr[myLoList.size - 1]);
}

/*
 TODO implement double double exponentiation with math.h
 There exist multiple methods, some better than others
*/
/* double traditionalExpo(LoList myLoList) { */
/* } */

// Main code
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
    push(&myLoList, 3.1);

    printLoList(myLoList);

    printf("Result: %lf\n", traditionalSubtract(myLoList));
}
