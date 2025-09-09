# include "linked_list.h"
# include <iostream>
# include <string>

using std::cout, std::endl, std::string, std::ostream;

void MyList::add(const std::string& name, int score) {
    MyNode* addNode = new MyNode(name,score);
    if(_head == nullptr){
        _head = addNode;
        _tail = addNode;
        addNode = nullptr;
        _size++;
        return;
    }
    addNode->prev = _tail;
    _tail->next = addNode;
    _tail = addNode;
    addNode = nullptr;
    _size++;
}

void MyList::clear() {
    MyNode* cNode = _head;
    MyNode* pNode = nullptr;
    for(size_t i = 0; i < _size; i++){
        pNode = cNode;
        cNode = cNode->next;
        delete pNode;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}

bool MyList::remove(const std::string& name) {
    MyNode* cNode = _head;
    if(_head->name == name){
        if(_head == _tail){
            delete _head;
            _head = nullptr;
            _tail = nullptr;
        }
        else{
            _head = _head->next;
            delete _head->prev;
            _head->prev = nullptr;
        }
        _size--;
        return true;
    }
    while(cNode != nullptr){
        if(cNode->name == name){
            _size--;
            if(cNode == _tail){
                _tail = cNode->prev;
                _tail->next = nullptr;
                delete cNode;
                return true;
            }
            cNode->next->prev = cNode->prev;
            cNode->prev->next = cNode->next;
            delete cNode;
            return true;
        }
        cNode = cNode->next;
    }
    return false;
}

bool MyList::insert(const std::string& name, int score, size_t index) {
    if(index > _size){
        return false;
    }
    MyNode* addNode = new MyNode(name,score);
    if(index == 0){
        _head->prev = addNode;
        addNode->next = _head;
        _head = addNode;
        _size++;
        return true;
    }
    if(index == _size){
        _tail->next = addNode;
        addNode->prev = _tail;
        _tail = addNode;
        _size++;
        return true;
    }
    MyNode* cNode = _head;
    for(size_t i = 0; i < index; i++){
        cNode = cNode->next;
    }
    addNode->next = cNode->next;
    addNode->prev = cNode;
    addNode->next->prev = addNode;
    addNode->prev->next = addNode;
    _size++;
    return true;
}

MyList::MyList() : _size(0), _head(nullptr), _tail(nullptr) {}

MyList::~MyList() {
    clear();
}

size_t MyList::size() const {
    return _size;
}

bool MyList::empty() const {
    return _head == nullptr;
}

MyNode* MyList::head() const {
    return _head;
}

ostream& operator<<(ostream& os, const MyList& myList) {
    MyNode* _current = myList.head();
    if (_current == nullptr) {
        os << "<empty>" << endl;
        return os;
    }

    os << "[ " << _current->name << ", " << _current->score << " ]";
    _current = _current->next;
    while (_current != nullptr) {
        os << " --> [ " << _current->name << ", " << _current->score << " ]";
        _current = _current->next;
    }
    
    return os;
}

MyNode::MyNode(const std::string& name, int score) : name{name}, score{score}, next{nullptr}, prev{nullptr} {}
