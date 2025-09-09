#include <iostream>
#include "cstring.h"

unsigned int length(char str[]) {
  // returns the length of the string including zero (0)
  int strLength = 0;
  int i = 0;
  while (str[i] != '\0'){
    //std::cout << str[i] << std::endl;
    //std::cin >> i;
    strLength++;
    i++;
  }
  return strLength;
}

unsigned int find(char str[], char character) {
  unsigned int i = 0, charIndex = 0;
  bool flag = false;
  while (str[i] != '\0'){
    if(str[i] == character){
      charIndex = i;
      flag = true;
      break;
    }
    i++;
  }
  if(flag){
    return charIndex;
  }
  return length(str);
}

bool equalStr(char str1[], char str2[]) {
  unsigned int l1 = length(str1);
  if(length(str2) != l1){
    return false;
  }

  for(unsigned int i = 0; i < l1; i++){
    if(str1[i] != str2[i]){
      return false;
    }
  }
  return true;
}