# include "MyString.h"

MyString::MyString() : charArr(new char[1]), arrSize(0), arrCapacity(1){
    charArr[0] = '\0';
}

MyString::MyString(const std::string &StringCopy) : charArr(nullptr), arrSize(0), arrCapacity(0){
    arrSize = StringCopy.size()+1;
    arrCapacity = arrSize;
    charArr = new char[arrCapacity];
    for(unsigned int i = 0; i < arrSize; i++){
        charArr[i] = StringCopy.at(i);
    }
    charArr[arrSize] = '\0';
}

MyString::MyString(const char* ArrCopy) : charArr(nullptr), arrSize(0), arrCapacity(0){
    arrSize = 0;
    while(ArrCopy[arrSize] != '\0'){
        arrSize++;
    }
    //arrSize--;
    charArr = new char[arrSize+1];
    arrCapacity = arrSize+1;
    for(unsigned int i = 0; i < arrSize; i++){
        charArr[i] = ArrCopy[i];
    }
    charArr[arrSize] = '\0';
}

MyString::MyString(const MyString &MyStringCopy) : charArr(new char[MyStringCopy.arrCapacity]), arrSize(MyStringCopy.arrSize), arrCapacity(MyStringCopy.arrCapacity){
    for(unsigned int i = 0; i < arrSize; i++){
        charArr[i] = MyStringCopy.charArr[i];
    }
    charArr[arrSize] = '\0';
}

MyString::~MyString(){
    delete[] charArr;
    charArr = nullptr;
    arrSize = 0;
    arrCapacity = 0;
}

unsigned int MyString::size() const{
    return arrSize;
}

unsigned int MyString::length() const{
    return arrSize;
}

unsigned int MyString::capacity() const{
    return arrCapacity; 
}

char& MyString::at(unsigned int index) const{
    if(index < arrSize){
        return charArr[index];
    }
    throw std::out_of_range("index out of bounds");
}

char& MyString::front() const{
    if(arrSize == 0){
        throw std::out_of_range("MyString is of size zero");
    }
    return charArr[0];
}

int MyString::find(const MyString &search) const{
    if(search.size() > this->arrSize){
        return -1;
    }
    for(unsigned int i = 0; i < this->arrSize-search.size() + 1; i++){
        if(this->charArr[i] == search.at(0)){
            unsigned int j; 
            bool v = true;
            for(j = 1; j < search.size(); j++){
                if(this->charArr[i+j] != search.at(j)){
                    v=false;
                    break;
                }
            }
            if(v){
                return i;
            }
        }
    }
    return -1;
}

int MyString::find(const MyString &search, const unsigned int size) const{
    if(size > this->arrSize || search.size() > this->arrSize){
        return -1;
    }
    for(unsigned int i = size; i < this->arrSize-search.size() + 1; i++){
        if(this->charArr[i] == search.at(0)){
            unsigned int j; 
            bool v = true;
            for(j = 1; j < search.size(); j++){
                if(this->charArr[i+j] != search.at(j)){
                    v=false;
                    break;
                }
            }
            if(v){
                return i;
            }
        }
    }
    return -1;
}

char* MyString::data() const{
    return this->charArr;
}

void MyString::clear(){
    delete[] charArr;
    charArr = new char[1];
    charArr[0] = '\0';
    arrSize = 0;
    arrCapacity = 1;
}

bool MyString::empty() const{
    return arrSize == 0;
}

MyString& MyString::operator+=(const MyString &StrToAdd){
    if(StrToAdd.arrSize + this->arrSize + 1 > arrCapacity){
        unsigned int i,j;
        char* newArr = new char[StrToAdd.size()+arrSize+1];
        for(i = 0; i < arrSize; i++){
            newArr[i] = charArr[i];
        }
        for(j = 0; j < StrToAdd.size(); j++){
            newArr[arrSize+j] = StrToAdd.at(j);
        }
        newArr[arrSize+StrToAdd.arrSize] = '\0';
        arrSize+=StrToAdd.arrSize;
        arrCapacity = arrSize+1;
        delete[] charArr;
        charArr = newArr;
        newArr = nullptr; 
    }
    else{
        unsigned int i;
        for(i = 0; i < StrToAdd.arrSize; i++){
            charArr[arrSize+i] = StrToAdd.at(i);
        }
        charArr[arrSize+StrToAdd.arrSize] = '\0'; 
        arrSize+=StrToAdd.arrSize;
    }
    return *this;
}

MyString& MyString::operator=(const MyString &StrCopy){
    if(this == &StrCopy){
        return *this;
    }
    //this->clear();
    this->arrSize = StrCopy.arrSize;
    this->arrCapacity = StrCopy.arrCapacity;
    delete[] charArr;
    charArr = new char[arrCapacity];
    for(unsigned int i = 0; i < arrSize; i++){
        charArr[i] = StrCopy.charArr[i];
    }
    charArr[arrSize] = '\0';
    return *this;
}
/*
MyString& MyString::operator+(const char &CharAdd){
    if(arrCapacity <= arrSize + 1){
        this->resize();
    }
    charArr[arrSize] = CharAdd;
    arrSize++;
    charArr[arrSize] = '\0';
    return *this;
}
*/
MyString MyString::operator+(const MyString &StrAdd){
    MyString* copy = new MyString(*this);
    *copy += StrAdd;
    return *copy;
}

bool MyString::operator==(const MyString &StrCompare){
    if(StrCompare.arrSize != this->arrSize){
        return false;
    }
    for(unsigned int i = 0; i < arrSize; i++){
        if(charArr[i] != StrCompare.charArr[i]){
            return false;
        }
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const MyString& str){
    for(unsigned int i = 0; i < str.arrSize; i++){
        os << str.charArr[i];
    }
    return os;
}

void MyString::resize(){
    char* newArr = new char[arrCapacity*2];
    for(unsigned int i = 0; i < arrSize; i++){
        newArr[i] = charArr[i];
    }
    newArr[arrSize] = '\0';
    delete[] charArr;
    charArr = newArr;
    arrCapacity*=2;
}