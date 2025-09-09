#include <iostream>
#include "functions.h"

using std::cout, std::endl;

bool is_valid_range(int a, int b) {
	if (10 <= a && a <= b && b < 10000) return true;
	return false;
}

char classify_mv_range_type(int number) {
	// TODO(student): return 'M' if number has /\/\... pattern,
	// return 'V' if number has \/\/ pattern, and return 'N' otherwise
	int n1 = number % 10;
	number /= 10;
	int n2 = number % 10;
	int tracker1 = 0;
	int tracker2 = 0;

	if(n1 == n2){
		//cout << "N";
		return 'N';
	}
	else if (n1 > n2){
		tracker2 = 1;
	}
	else{
		tracker2 = -1;
	}
	int i = 1;
	while(number >= 10){
		n1 = n2;
		number /= 10;
		n2 = number % 10;

		if(n1 == n2){
			//cout << "N";
			return 'N';
		}
		else if (n1 > n2){
			tracker1 = 1;
		}
		else{
			tracker1 = -1;
		}

		if(tracker1 == tracker2){
			//cout << "N";
			return 'N';
		}
		//cout << i << ") number " << number << " n1: " << n1 << " n2: " << n2 << " tracker: [" << tracker1 << ", " << tracker2 << "]\n" ; 
		tracker2 = tracker1;
		i++;
	}
	//cout << "left loop";
	if(tracker2 == -1){
		//cout << "v";
		return 'V';
	}
	else if(tracker2 == 1){
		//cout << "M";
		return 'M';
	}
	//cout << "N";
	return 'N';
}

void count_valid_mv_numbers(int a, int b) {
	// TODO(student): count the number of valid mountain ranges and valley
	// ranges in the range [a, b] and print out to console using the format
	// in Requirement 4 of the homework prompt
	int mCount = 0, vCount = 0;
	char letter;
	for(int i = a; i <=b; i++){
		letter = classify_mv_range_type(i);
		if(letter == 'M'){
			mCount++;
		}
		else if(letter == 'V'){
			vCount++;
		}
	}
	cout << "There are " << mCount << " mountain ranges and " << vCount << " valley ranges between " << a << " and " << b << "." << endl;
}