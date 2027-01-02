#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <ncurses.h>

typedef struct {
    double* ptr;
    size_t size;
    size_t capacity;
    bool allWholeNumbers;
}LoList;

void checkWholeNum(LoList *myLoList, double input) {
    if((double) ((int) input) != input) {
        myLoList->allWholeNumbers = false;
    }else{
        myLoList->allWholeNumbers = true;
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
            printw(" %.0lf\n", myLoList.ptr[i]);
        }
    }else{
        for(int i = 0; i < (int) myLoList.size; i++){
            printw(" %lf\n", myLoList.ptr[i]);
        }
    }
}

// Other list operations

// TODO optomize merge sort to my liking
void merge(LoList *myLoList, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    double L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = myLoList->ptr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = myLoList->ptr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            myLoList->ptr[k++] = L[i++];
        else
            myLoList->ptr[k++] = R[j++];
    }

    while (i < n1)
        myLoList->ptr[k++] = L[i++];

    while (j < n2)
        myLoList->ptr[k++] = R[j++];
}

void mergeSort(LoList *myLoList, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(myLoList, left, mid);
        mergeSort(myLoList, mid + 1, right);

        merge(myLoList, left, mid, right);
    }
}

// Arthmetic operations
// TODO Find a way to refactor these as to not repeat code
double add(double a, double b){
    return (double) a + b;
}

double sub(double a, double b){
    return (double) a - b;
}

double mult(double a, double b){
    return (double) a * b;
}

double divi(double a, double b){
    return (double) a / b;
}

// Exponentiation
double expo(double a, double b) {
    return pow(a, b);
}

double square(double a){
    return (double) a * a;
}

double cube(double a){
    return (double) a * a * a;
}

// Roots
double suqareRt(double a){
    return sqrt(a);
}

double cubeRt(double a){
    double alpha = a;
    double n = 3.0;
    double x = sqrt(alpha); // Guess

    // By default, I will use 5 rounds
    for(int k = 0; k < 5; k++){
        x = (1.0/n) * ((n-1) * x + (alpha/(pow(x, n - 1.0))));
    }

    return (double) x;
}

double rootXY(double a, double b) {
    double alpha = a;
    double n = b;
    double x = sqrt(alpha); // Guess

    // By default, I will use 5 rounds
    for(int k = 0; k < 5; k++) {
        x = (1.0/n) * ((n-1) * x + (alpha/(pow(x, n - 1.0))));
    }

    return (double) x;
}

// Logarithms
double logTen(double a){
    return  (double) log10(a);
}

double logTwo(double a){
    return (double) (log10(a) / log10(2));
}

double logE(double a){
    return (double) log(a);
}

double logXY(double a, double b){
    return (double) (log10(a) / log10(b));
}

// Stats
double mean(LoList *myLoList){
    double result = myLoList->ptr[0];

    for(int i = 1; i < (int) myLoList->size; i++){
        result += myLoList->ptr[i];
    }

    result /= myLoList->size;

    return result;
}

double median(LoList *myLoList){
    double result;
    mergeSort(myLoList, 0, myLoList->size - 1);

    if(myLoList->size % 2 == 0){
        result = (myLoList->ptr[(myLoList->size - 1) / 2] + myLoList->ptr[myLoList->size / 2]) / 2.0;
    }else{
        result = myLoList->ptr[myLoList->size / 2];
    }

    return result;
}

// TODO need to optimize, currently O(n log(n))
double mode(LoList *myLoList){
    mergeSort(myLoList, 0, myLoList->size - 1);

    double mode = myLoList->ptr[0];
    int currCount = 1;
    int maxCount = 1;

    for(int i = 1; i < (int) myLoList->size; ++i){
        if(myLoList->ptr[i] == myLoList->ptr[i - 1]){
            ++currCount;
        }else{
            if(currCount > maxCount){
                maxCount = currCount;
                mode = myLoList->ptr[i - 1];
            }
            currCount = 1;
        }
    }

    if(currCount > maxCount){
        mode = myLoList->ptr[myLoList->size - 1];
    }

    return mode;
}

double max(LoList *myLoList){
    double max = myLoList->ptr[0];

    for(int i = 0; i < (int) myLoList->size; i++){
        if(myLoList->ptr[i] > max){
            max = myLoList->ptr[i];
        }
    }

    return max;
}

double min(LoList *myLoList){
    double min = myLoList->ptr[0];

    for(int i = 0; i < (int) myLoList->size; i++){
        if(myLoList->ptr[i] < min){
            min = myLoList->ptr[i];
        }
    }

    return min;
}

double stdDev(LoList *myLoList){
    double result = myLoList->ptr[0];

    for(int i = 1; i < (int) myLoList->size; i++){
        result += myLoList->ptr[i];
    }

    result /= myLoList->size;

    for(int i = 1; i < (int) myLoList->size; i++){
        result += (myLoList->ptr[i] - result) * (myLoList->ptr[i] - result);
    }

    result /= myLoList->size;

    result = sqrt(result);

    return result;
}

// TODO Need to refactor and optomize for large numbers
double fact(double a){
    double result = 1.0;

    if(a != 0.0){
        for(int i = 2; i < (int) a; i++){
            result *= i;
        }
    }

    return result;
}

double combi(double a, double b){
    double n = a;
    double nFact = 1.0;
    double k = b;
    double kFact = 1.0;
    double diff = n - k;
    double diffFact = 1.0;
    double result;

    if(!(n >= k && k >= 0)){
        printf("Error\n");
        return NAN;
    }

    if(n != 0.0){
        for(int i = 1; i < n + 1; i++){
            nFact *= i;
        }
    }

    if(k != 0.0){
        for(int i = 1; i < k + 1; i++){
            kFact *= i;
        }
    }

    if(diff != 0.0){
        for(int i = 1; i < diff + 1; i++){
            diffFact *= i;
        }
    }

    result = nFact / (kFact * diffFact);

    return (double) result;
}

double perm(double a, double b){
    double n = a;
    double nFact = 1.0;
    double diff = b;
    double diffFact = 1.0;
    double result;

    if(!(n >= b && b >= 0)){
        printf("Error\n");
        return NAN;
    }

    if(n != 0.0){
        for(int i = 1; i < n + 1; i++){
            nFact *= i;
        }
    }

    if(diff != 0.0){
        for(int i = 1; i < diff + 1; i++){
            diffFact *= i;
        }
    }

    result = nFact / diffFact;

    return (double) result;
}

void integrateResult(LoList *myLoList, double integrand, int popCount){
    // Three cases
    // 0. Pop 0 (square cube suqareRt cubeRt tradLogTen...)
    // 1. Pop 1 (add sub mult divi expo tradRtXY tradLogTwo tradLogE...))
    // 2. Clear array (mean, median, mode)

    switch(popCount){
        case 0:
            break;
        case 1:
            pop(myLoList);
            break;
        case 2:
            clearLoList(myLoList);
            myLoList->size++;
            break;
        default:
            printw("Error 2. Unknown operation");
            break;
    }

    myLoList->ptr[myLoList->size - 1] = integrand;
    checkWholeNum(myLoList, myLoList->ptr[myLoList->size - 1]);
}
