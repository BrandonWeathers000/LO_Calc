#include <stdio.h>

double myTradCube(double input){
    return (input * input * input);
}

double altTradCube(double input){
    double result = input;
    result *= input * input;
    return result;
}

int main(){
    for(int i  = 0; i < 100'000; i++){
        for(int j  = 0; j < 100'000; j++){

        }
    }

    return 0;
}
