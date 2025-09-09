#include <iostream>
#include "functions.h"

using std::cout, std::cin, std::endl;

int main() {
	// TODO(student): print prompt for input
	// TODO(student): read the numbers from standard input
	int a,b;
	bool var = false;
	do{
		if(var){
			cout << "Invalid Input" << endl;
		}
		cout << "Enter numbers 10 <= a <= b < 10000: ";
		cin >> a >> b;
		var = true;
		//cout << a << endl << b << endl << is_valid_range(a,b) << endl;
	} while(!is_valid_range(a,b));
	// TODO(student): validate input (and reprompt on invalid input)
	// TODO(student): compute and display solution
	count_valid_mv_numbers(a,b);
	return 0;
}