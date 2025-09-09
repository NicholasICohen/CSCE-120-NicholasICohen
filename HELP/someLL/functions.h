#include <iostream>
#include <sstream>
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

using std::string;

int mapping (string loc);
string rev_mapping (int num);

class node {
    public:
        // constructor for node
        node (int arg_val = 0, node* link = nullptr) : value(arg_val), ptr(link){};
        // getters, gets value, gets ptr
        int getvalue ();
        node *getptr (); 
        bool getOrd ();

        // setter
        void setptr (node *ptr);
        void setvalue (int value);
    private:
        int value;
        node* ptr;
};

class LinkedList {
    private:
        node *headptr;
    public:
        // constructor
        LinkedList ();
        // destructor
        ~LinkedList ();
        // push, add at the head
        LinkedList (const LinkedList& object);
        LinkedList& operator=(const LinkedList &object);
        void push (int value);
        // pop, remove at the head
        int pop ();
        // print linked list
        void printLinkedList () const;
        void insertNode(int value, int reference_value);
        int find_closest_less_than(int value) const;
        bool link_list_empty() const;
        int obtain_value_head () const;
}; // end of declarations for LinkedList


void get_op(const string& line, string* operation);
void get_loc(const string& line, string* location);
void print_inst_1();
void print_inst_2();
void print_inst_3();

#endif
