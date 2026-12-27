#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    double* ptr;
    size_t size;
    size_t capacity;
    bool allWholeNumbers;
}LoList;

void checkWholeNum(LoList *myLoList, double input) {
    if((double) (int) input != input) {
        myLoList->allWholeNumbers = false;
    }
}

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
        return;
    }

    myLoList->size--;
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

// Arthmetic operations
// TODO Find a way to refactor these as to not repeat code
void tradAdd(LoList *myLoList){
    myLoList->ptr[myLoList->size - 2] = myLoList->ptr[myLoList->size - 2] + myLoList->ptr[myLoList->size - 1];
    checkWholeNum(myLoList, myLoList->ptr[myLoList->size - 2]);
    pop(myLoList);
}

void tradSub(LoList *myLoList){
    myLoList->ptr[myLoList->size - 2] = myLoList->ptr[myLoList->size - 2] - myLoList->ptr[myLoList->size - 1];
    checkWholeNum(myLoList, myLoList->ptr[myLoList->size - 2]);
    pop(myLoList);
}

void tradMult(LoList *myLoList){
    myLoList->ptr[myLoList->size - 2] = myLoList->ptr[myLoList->size - 2] * myLoList->ptr[myLoList->size - 1];
    checkWholeNum(myLoList, myLoList->ptr[myLoList->size - 2]);
    pop(myLoList);
}

void tradDiv(LoList *myLoList){
    myLoList->ptr[myLoList->size - 2] = myLoList->ptr[myLoList->size - 2] / myLoList->ptr[myLoList->size - 1];
    checkWholeNum(myLoList, myLoList->ptr[myLoList->size - 2]);
    pop(myLoList);
}

// Exponentiation
void tradExpo(LoList *myLoList) {
    myLoList->ptr[myLoList->size - 2] = pow(myLoList->ptr[myLoList->size - 2], myLoList->ptr[myLoList->size - 1]);
    checkWholeNum(myLoList, pow(myLoList->ptr[myLoList->size - 2], myLoList->ptr[myLoList->size - 1]));
    pop(myLoList);
}

void tradSqr(LoList *myLoList){
    myLoList->ptr[myLoList->size - 1] *= myLoList->ptr[myLoList->size - 1];
}

void tradCube(LoList *myLoList){
    myLoList->ptr[myLoList->size - 1] *= myLoList->ptr[myLoList->size - 1] * myLoList->ptr[myLoList->size - 1];
}

// Roots
void tradSqrt(LoList *myLoList) {
    double result = sqrt(myLoList->ptr[myLoList->size - 1]);
    myLoList->ptr[myLoList->size - 1] = result;

    checkWholeNum(myLoList, result);
}

void tradRtXY(LoList *myLoList) {
    double alpha = myLoList->ptr[myLoList->size - 2];
    double n = myLoList->ptr[myLoList->size - 1];
    double x = sqrt(alpha); // Guess
    double result;

    // By default, I will use 5 rounds
    for(int k = 0; k < 1000; k++) {
        x = (1.0/n) * ((n-1) * x + (alpha/(pow(x, n - 1.0))));
    }

    result = x;

    checkWholeNum(myLoList, result);
    myLoList->ptr[myLoList->size - 2] = result;
    pop(myLoList);
}

void tradCubrt(LoList *myLoList){
    double alpha = myLoList->ptr[myLoList->size - 1];
    double n = 3.0;
    double x = sqrt(alpha); // Guess
    double result;

    // By default, I will use 5 rounds
    for(int k = 0; k < 5; k++) {
        x = (1.0/n) * ((n-1) * x + (alpha/(pow(x, n - 1.0))));
    }

    result = x;

    checkWholeNum(myLoList, result);
    myLoList->ptr[myLoList->size - 1] = result;
}

// Logarithms
void tradLogTen(LoList *myLoList){
    double result = log10(myLoList->ptr[myLoList->size-1]);

    myLoList->ptr[myLoList->size-1] = result;

    checkWholeNum(myLoList, result);
}

void tradLogTwo(LoList *myLoList){
    double result = log10(myLoList->ptr[myLoList->size-1]) / log10(2);

    myLoList->ptr[myLoList->size-1] = result;

    checkWholeNum(myLoList, result);
}

void tradLogE(LoList *myLoList){
    double result = log(myLoList->ptr[myLoList->size-1]);

    myLoList->ptr[myLoList->size-1] = result;

    checkWholeNum(myLoList, result);
}

void tradLogXY(LoList *myLoList){
    double result = log10(myLoList->ptr[myLoList->size-2]) / log10(myLoList->ptr[myLoList->size-1]);

    myLoList->ptr[myLoList->size-1] = result;

    checkWholeNum(myLoList, result);
}
