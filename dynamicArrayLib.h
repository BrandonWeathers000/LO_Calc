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

void tradExpo(LoList *myLoList);

void tradSqrt(LoList *myLoList);
void tradSqrtXY(LoList *myLoList);
void tradCubrt(LoList *myLoList);

// List based operations
void listAdd(LoList *myLoList);
void listSub(LoList *myLoList);
void listMult(LoList *myLoList);
void listDiv(LoList *myLoList);

void listExpo(LoList *myLoList);
void listSqrt(LoList *myLoList);
