#include <iostream>
using std::cout, std::cin, std::endl, std::ostream, std::istream;

class A{
	public:
    	int x;
    	A() : x(2) {}
    	int f(){
        	return x;
    	}
};
class B : protected A{
	int y;
	public:
    	B() : y(5) {}
    	virtual int f(){
        	return y;
    	}
};
class C : public B{
	public:
    	int z;
    	C() : z(9) {}
    	int f(){
        	return z;
    	}
};
int main(){
	C obj;
	cout << obj.f();
	B* ptr = &obj;
	cout << ptr->f();
}
