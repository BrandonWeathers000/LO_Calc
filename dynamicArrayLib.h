#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    double* ptr;
    size_t size;
    size_t capacity;
    bool allWholeNumbers;
}LoList;

void growArray(LoList *myLoList);
void push(LoList *myLoList, double value);
void pop(LoList *myLoList);
void clearLoList(LoList *myLoList);
void printLoList(LoList myLoList);

// Traditional arthmetic operations
void tradAdd(LoList *myLoList);
void tradSub(LoList *myLoList);
void tradMult(LoList *myLoList);
void tradDiv(LoList *myLoList);

// Exponentiation
void tradExpo(LoList *myLoList);
void tradSqr(LoList *myLoList);
void tradCube(LoList *myLoList);

// Roots
void tradSqrt(LoList *myLoList);
void tradRtXY(LoList *myLoList);
void tradCubrt(LoList *myLoList);

// Logarithms
void tradLogTen(LoList *myLoList);
void tradLogTwo(LoList *myLoList);
void tradLogE(LoList *myLoList);
void tradLogXY(LoList *myLoList);

// Experimental list based operations
void listAdd(LoList *myLoList);
void listSub(LoList *myLoList);
void listMult(LoList *myLoList);
void listDiv(LoList *myLoList);

void listExpo(LoList *myLoList);

void listSqrt(LoList *myLoList);

void mean(LoList *myLoList);
void median(LoList *myLoList);
void mode(LoList *myLoList);
void max(LoList *myLoList);
void min(LoList *myLoList);
void stdDev(LoList *myLoList);
void factorial(LoList *myLoList);
void combination(LoList *myLoList);
void permutations(LoList *myLoList);
