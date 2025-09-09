#include "functions.h"
#include <iostream>
#include <string>

// add any includes

using std::cout, std::cin, std::endl, std::string, std::getline;

void deobfuscate() {
    string sentence,details;
    cout << "Please enter obfuscated sentence: ";
    cin >> sentence;
    cout << "Please enter deobfuscation details: ";
    cin >> details;
    int pos = 0;
    for(int i = 0; i < details.size(); i++){  
        //cout << i << " " << pos << " " << sentence << endl;
        pos += details.at(i) - 48;
        //cout << pos << endl;
        sentence.insert(pos," ");
        pos++;
        //cout << i << " " << pos << " " << sentence << endl;
    }
    cout << "Deobfuscated sentence: " << sentence << endl;
}

void wordFilter() {
    string sentence, word;
    cout << "Please enter the sentence: ";
    getline(cin, sentence);
    cout << "Please enter the filter word: ";
    cin >> word;
    int lengthS = sentence.size(), lengthW = word.size(), j = 0;
    bool wordFlag;
    for(int i = 0; i < lengthS-lengthW+1; i++){
        wordFlag = true;
        for(j = 0; j < lengthW;j++){
            if(i+j < lengthS && sentence.at(i+j) != word.at(j)){
                wordFlag = false;
                break;
            }
        }
        if(wordFlag){
            for(int j = 0; j < lengthW; j++){
                sentence.replace(i+j,1,"#");
            }
            i+=lengthW;
        }
        //cout << i << " " << sentence << endl;
    }
    cout << "Filtered sentence: " << sentence << endl;
}

void passwordConverter() {
    cout << "Please enter your text input: ";
    string passPlain, passMod = "";
    cin >> passPlain;
    for(int i = 0; i < passPlain.length(); i++){
        switch(passPlain.at(i)){
            case 'a':
                passMod.insert(i,"@@");
                break;
            case 'e':
                passMod.insert(i,"33");
                break;
            case 'i':
                passMod.insert(i,"!!");
                break;
            case 'o':
                passMod.insert(i,"00");
                break;
            case 'u':
                passMod.insert(i,"^^");
                break;
            default:
                passMod.insert(i,{passPlain.at(i),passPlain.at(i)});
        }
    }
    cout << "input: " << passPlain << endl;
    cout << "output: " << passMod << endl;
}

void wordCalculator() {
    string math, finalStr, last;
    int finalNum = 1,lastIndex = 0, number = 0, operation = 3;
    cout << "Please enter word equation (type 'equals' at the end):" << endl;
    getline(cin,math);
    for(int i = 0; i < math.length(); i++){
        last = math.substr(lastIndex,i - lastIndex);
        //cout << i << " last: " << last << endl;
        //cout << "lastIndex: " <<lastIndex << endl;
        if(math.at(i) == ' '){
            lastIndex = i+1;
        }
        if(last == "zero"){
            number = 0;
            finalStr.append("0 ");
        }
        else if(last == "one"){
            number = 1;
            finalStr.append("1 ");
        }
        else if(last == "two"){
            number = 2;
            finalStr.append("2 ");
        }
        else if(last == "three"){
            number = 3;
            finalStr.append("3 ");
        }
        else if(last == "four"){
            number = 4;
            finalStr.append("4 ");
        }
        else if(last == "five"){
            number = 5;
            finalStr.append("5 ");
        }
        else if(last == "six"){
            number = 6;
            finalStr.append("6 ");
        }
        else if(last == "seven"){
            number = 7;
            finalStr.append("7 ");
        }
        else if(last == "eight"){
            number = 8;
            finalStr.append("8 ");
        }
        else if(last == "nine"){
            number = 9;
            finalStr.append("9 ");
        }
        else if(last == "equal"){
            finalStr.append("= ");
            break;
        }
        else{
            if(last == "plus"){
                operation = 1;
            }
            else if(last == "minus"){
                operation = 2;
            }
            else if(last == "times"){
                operation = 3;
            }
            else if(last == "divides"){
                operation = 4;
            }
            //cout << "operation: " << operation << "\n" << endl;
            continue;
        }
        if(operation == 1){
            finalNum += number;
            finalStr.append("+ ");
        }
        else if(operation == 2){
            finalNum -= number;
            finalStr.append("- ");
        }
        else if(operation == 3){
            finalNum *= number;
            finalStr.append("* ");
        }
        else if(operation == 4){
            finalNum /= number;
            finalStr.append("/ ");
        }
        //cout << "number: " << finalNum << "\n" << endl;
    }
    cout << finalStr << finalNum << endl;
}

void palindromeCounter() {
    // TODO
}