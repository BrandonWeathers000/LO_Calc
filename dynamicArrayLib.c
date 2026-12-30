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

// Stats
void mean(LoList *myLoList){
    double result = myLoList->ptr[0];

    for(int i = 1; i < (int) myLoList->size; i++){
        result += myLoList->ptr[i];
    }

    result /= myLoList->size;

    checkWholeNum(myLoList, result);

    clearLoList(myLoList);
    push(myLoList, result);
}

void median(LoList *myLoList){
    double result;
    mergeSort(myLoList, 0, myLoList->size - 1);

    if(myLoList->size % 2 == 0){
        result = (myLoList->ptr[(myLoList->size - 1) / 2] + myLoList->ptr[myLoList->size / 2]) / 2.0;
    }else{
        result = myLoList->ptr[myLoList->size / 2];
    }

    clearLoList(myLoList);
    push(myLoList, result);
}

// TODO need to optimize, currently O(n log(n))
void mode(LoList *myLoList){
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

    clearLoList(myLoList);
    checkWholeNum(myLoList, mode);
    push(myLoList, mode);
}

void max(LoList *myLoList){
    double max = myLoList->ptr[0];

    for(int i = 0; i < (int) myLoList->size; i++){
        if(myLoList->ptr[i] > max){
            max = myLoList->ptr[i];
        }
    }

    clearLoList(myLoList);
    checkWholeNum(myLoList, max);
    push(myLoList, max);
}

void min(LoList *myLoList){
    double min = myLoList->ptr[0];

    for(int i = 0; i < (int) myLoList->size; i++){
        if(myLoList->ptr[i] < min){
            min = myLoList->ptr[i];
        }
    }

    clearLoList(myLoList);
    checkWholeNum(myLoList, min);
    push(myLoList, min);
}

void stdDev(LoList *myLoList){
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

    clearLoList(myLoList);
    checkWholeNum(myLoList, result);
    push(myLoList, result);
}

// TODO Need to refactor and optomize for large numbers
void fact(LoList *myLoList){
    double result = 1.0;

    if(myLoList->ptr[myLoList->size-1] != 0.0){
        for(int i = 2; i < (int) myLoList->ptr[myLoList->size-1]+1; i++){
            result *= i;
        }
    }

    clearLoList(myLoList);
    checkWholeNum(myLoList, result);
    push(myLoList, result);
}

void combi(LoList *myLoList){
    double n = myLoList->ptr[myLoList->size - 2];
    double nFact = 1.0;
    double k = myLoList->ptr[myLoList->size - 1];
    double kFact = 1.0;
    double diff = n - k;
    double diffFact = 1.0;
    double result;

    if(!(n >= myLoList->ptr[myLoList->size - 1] && myLoList->ptr[myLoList->size - 1] >= 0)){
        printf("Error\n");
        return;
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

    pop(myLoList);
    checkWholeNum(myLoList, result);
    myLoList->ptr[myLoList->size - 1] = result;
}

void perm(LoList *myLoList){
    double n = myLoList->ptr[myLoList->size - 2];
    double nFact = 1.0;
    double diff = n - myLoList->ptr[myLoList->size - 1];
    double diffFact = 1.0;
    double result;

    if(!(n >= myLoList->ptr[myLoList->size - 1] && myLoList->ptr[myLoList->size - 1] >= 0)){
        printf("Error\n");
        return;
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

    pop(myLoList);
    checkWholeNum(myLoList, result);
    myLoList->ptr[myLoList->size - 1] = result;
}
