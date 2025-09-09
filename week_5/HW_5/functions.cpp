#include <stdexcept>
#include <climits>
#include <iostream>

bool SumIsEven(int a, int b) {
  if((a+b)%2){
    return false;
  }
  else{
    return true;
  }
}

int Largest(int a, int b, int c) {
  int d = 0;
  if (a >= b && a >= c) {
    d = a;
  } else if (b > c) {
    d = b;
  } else{
    d = c;
  }
  return d;
}

unsigned int BoxesNeeded(int apples) {
  if(apples <= 0){
    return 0;
  }
  if(apples%20){
    return 1 + (apples/20);
  }
  return apples/20;
}

bool SmarterSection(int A_correct, int A_total, int B_correct, int B_total) {
  if(A_total <= 0 || B_total <= 0 || A_correct < 0 || B_correct < 0 || A_correct > A_total || B_correct > B_total){
    throw std::invalid_argument("");
  }
  return static_cast<double>(A_correct)/A_total > static_cast<double>(B_correct)/B_total;
}

bool GoodDinner(int pizzas, bool is_weekend) {
  if(pizzas < 0){
    return false;
  }
  if (pizzas >= 10 && pizzas <= 20) {
    return true;
  }
  if (is_weekend && pizzas > 10) {
    return true;
  }
  return false;
}

long long SumBetween(long long low, long long high) {
  long long value = 0, lastValue = value;
  if(low > high){
    throw std::invalid_argument("");
  }
  if(low == LLONG_MIN && high == LLONG_MAX){
    return LLONG_MIN;
  }
  if(low == high){
    return low;
  }
  if(low == -high){
    return 0;
  }
  //*
  if(high > 0 && -low<high){
    if(low < 0){
      low = -low+1;
    }
    if(low == high){
      return low;
    }
    if(LLONG_MAX - high < 1 - low ){
      throw std::overflow_error("+ 1");
    }
    value = high - low + 1;
    if((low + high) % 2){
      if(LLONG_MAX - high < low || LLONG_MAX/value < ((low+high)/2)){
        throw std::overflow_error("+ 2-1-1");
      }
      value *= (low+high)/2;
      if(LLONG_MAX - high/2 < low/2){
        throw std::overflow_error("+ 2-1-2");
      }
      value += (high - low + 1)/2;
    }
    else{
      if(LLONG_MAX - high < low || LLONG_MAX/value < (low + high)/2){
        //std::cout << ": " << value << " : " << low << " : " << high << " :" << std::endl; 
        throw std::overflow_error("+ 2-2");
      }
      value *= (low+high)/2;
    }
    
  }
  else{
    if(high < 0 && low < 0){
      value = -high;
      high = -low;
      low = value;
    }
    else{
      value = -low;
      low = high+1 ;
      high = value;
    }
    if(low == high){
      return -low;
    }
    if(LLONG_MAX - high < 1 - low ){
      throw std::overflow_error("- 1");
    }
    value = high - low + 1;

    if((low + high) % 2){
      if(LLONG_MAX - high < low || LLONG_MAX/value < ((low + high)/2)){
        throw std::overflow_error("- 2-1-2");
      }
      value *= (low+high)/2;
      if(LLONG_MAX - high/2 < low/2){
        throw std::overflow_error("- 2-1-2");
      }
      value += (high - low + 1)/2;
      value*=-1;
    }
    else{
      if(LLONG_MAX - high < low || LLONG_MAX/value < (low + high)/2){
        throw std::overflow_error("- 2-2");
      }
      value *= -((low+high)/2);
    }
  }
  //*/

  /*
  for (int n = low; n <= high; n++) {
    if(n > 0 && value > 0 && LLONG_MAX - value < n){
      throw std::overflow_error("++");
    }
    if(n < 0 && value < 0 && LLONG_MIN - value > n){
      throw std::overflow_error("--");
    }
    value += n;
  }
  //*/

  return value;
}

long long Product(long long a, long long b) {
  if(a == 0 || b == 0){
    return 0;
  }
  if(a > 0){
    if(b > 0 && LLONG_MAX/a < b){ 
      throw std::overflow_error("++");
    }
    if(b < 0 && LLONG_MIN/b < a){
      throw std::overflow_error("+-");
    }
  }
  else{
    if(b > 0 && LLONG_MIN/a < b){
      throw std::overflow_error("-+");
    }
    if(b < 0 && LLONG_MAX/a > b){
      throw std::overflow_error("--");
    }
  }
  return a * b;
}