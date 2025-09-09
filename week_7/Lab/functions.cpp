#include <iostream>
#include "functions.h"
using namespace std;

void function_one(int i, int &j) {
	i += 2;
    j++;
}

void function_two(example &foo) {
    foo.value++;
}

void function_three(int* k, int& l) {
    *k = *k + 1;
    l++;
}

void function_four(int foo[],int len, int &low, int &high) {
    low = foo[0]+2;
    high = foo[0]+2;
    for(int i = 0; i < len; i++){
        foo[i]+=2;
        if(foo[i] < low){
            low = foo[i];
        }
        if(foo[i] > high){
            high = foo[i];
        }
    }
}