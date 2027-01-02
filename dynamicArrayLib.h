#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    double* ptr;
    size_t size;
    size_t capacity;
    bool allWholeNumbers;
}LoList;

// Traditional operations
void growArray(LoList *myLoList);
void push(LoList *myLoList, double value);
void pop(LoList *myLoList);
void clearLoList(LoList *myLoList);
void printLoList(LoList myLoList);
void integrateResult(LoList *myLoList, double integrand, int popCount);

// Traditional arthmetic operations
double add(double a, double b);
double sub(double a, double b);
double mult(double a, double b);
double divi(double a, double b);

// Exponentiation
double expo(double a, double b);
double square(double a);
double cube(double a);

// Roots
double suqareRt(double a);
double cubeRt(double a);
double rootXY(double a, double b);

// Logarithms
double logTen(double a);
double logTwo(double a);
double logE(double a);
double logXY(double a, double b);

// List based operations
double mean(LoList *myLoList);
double median(LoList *myLoList);
double mode(LoList *myLoList);
double max(LoList *myLoList);
double min(LoList *myLoList);
double stdDev(LoList *myLoList);
double fact(double a);
double combi(double a, double b);
double perm(double a, double b);
