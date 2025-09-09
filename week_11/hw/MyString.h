# ifndef MYSTRING_H
# define MYSTRING_H 

# include <iostream>
# include <stdexcept>

class MyString{
    public:
        MyString();
        MyString(const std::string &StringCopy);
        MyString(const char* ArrCopy);
        MyString(const MyString &MyStringCopy);
        MyString(const unsigned int size);
        ~MyString();
        unsigned int size() const;
        unsigned int length() const;
        unsigned int capacity() const;
        char& at(unsigned int index) const;
        int find(const MyString &search) const;
        int find(const MyString &search, const unsigned int size) const;
        bool empty() const;
        char* data() const;
        char& front() const;
        void clear();
        MyString& operator+=(const MyString &StrToAdd);
        //MyString& operator+=(const char &CharAdd);
        MyString operator+(const MyString &StrAdd);
        //MyString& operator+(const char &CharAdd);
        MyString& operator=(const MyString &StrToAdd);
        bool operator==(const MyString &StrCompare);
        friend std::ostream& operator<<(std::ostream& os, const MyString& str);

    private:
        char* charArr;
        unsigned int arrSize, arrCapacity;
        void resize();
};

# endif