#include <iostream>
#include <string>
#include <sstream>
#include "functions.h"
using std::cin, std::cout, std::endl, std::string, std::istringstream;

int main() {
  // prompt user input
  cout << "Type RPN expression (end with '=')." << endl;
  cout << "> ";
  Stack nums;
  push(nums,0);
  string input = "";
  while(input != "="){
    cin >> input;
    //cout << input << ", ";
    if(input == "*"){
      push(nums, pop(nums) * pop(nums));
    }
    else if(input == "+"){
      push(nums, pop(nums) + pop(nums));
    }
    else if(input == "-"){
      int a = pop(nums), b = pop(nums);
      push(nums, b - a);
    }
    else if(input == "^"){
      int pow = pop(nums);
      int num1 = pop(nums),num2 = num1;
      for(int i = pow; i > 1; i--){
        num2 *= num1;
      }
      push(nums,num2);
    }
    else if(input == "="){
      break;
    }
    else{
      push(nums,std::stoi(input));
      //cout << peek(nums);
    }
    //cout << endl;
  }
  cout << "Ans: " << pop(nums) << endl;
  //TODO: create a command-line interface for calculator GUI
  delete[] nums.numbers;
  return 0;
}