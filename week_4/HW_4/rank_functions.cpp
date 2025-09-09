#include <iostream>
#include <iomanip>
#include <cstring>
#include "rank_functions.h"

using std::cin, std::cout, std::endl;

void printTimes(TimeRank timeSorted[], unsigned int pivot){
	for(unsigned int i = 0; i < SIZE; i++){
		cout << timeSorted[i].number << " : " << timeSorted[i].time;
		if(i == pivot){
			cout << "<<";
		}
		cout << endl;
	}
	cout << endl;
}

void sort_by_time(TimeRank timeSorted[], unsigned int start, unsigned int end){
	unsigned int pivot = end, s = start;
	if(start < end && end < SIZE){
			TimeRank pivotTR = timeSorted[pivot], temp;
		for(unsigned int i = start; i < end; i++){
			if(timeSorted[i].time < pivotTR.time){
				temp = timeSorted[s];
				timeSorted[s] = timeSorted[i];
				timeSorted[i] = temp;
				s++;
			}
		}
		temp = timeSorted[s];
		timeSorted[s] = timeSorted[pivot];
		timeSorted[pivot] = temp;
		//printTimes(timeSorted,pivot);
		sort_by_time(timeSorted,start,s-1);
		sort_by_time(timeSorted,s+1,end);
	}
}

//-------------------------------------------------------
// Name: prep_double_array
// PreCondition:  an array of doubles is passed in
// PostCondition: data in the array is 'zeroed' out
//---------------------------------------------------------
void prep_double_array(double ary[]){
  for(unsigned int i = 0; i < SIZE; i++){
	ary[i] = 0.0;
  }
}

//-------------------------------------------------------
// Name: prep_unsigned_int_array
// PreCondition:  an array of unsigned ints is passed in
// PostCondition: data in the array is 'zeroed' out
//---------------------------------------------------------
void prep_unsigned_int_array(unsigned int ary[]){
  for(unsigned int i = 0; i < SIZE; i++){
	ary[i] = 0;
  }
}

//-------------------------------------------------------
// Name: prep_string_array
// PreCondition:  an array of strings is passed in
// PostCondition: each element in the array is set to "N/A"
//---------------------------------------------------------
void prep_string_array(char ary[][STRING_SIZE]) {
	for(unsigned int i = 0; i < SIZE; i++){
		ary[i][0] = 'N';
		ary[i][1] = '/';
		ary[i][2] = 'A';
		for(unsigned int j = 3; j < STRING_SIZE; j++){
			ary[i][j] = '\0';
		}
    }
}

//-------------------------------------------------------
// Name: trim
// PreCondition:  the cstring
// PostCondition: whitespace has been removed from beginning and end of string
//---------------------------------------------------------
void trim(char str[STRING_SIZE]) {
	//cout << "trimming\n";
	for(unsigned int i = 0; i < STRING_SIZE; i++){
		//cout << i << ": "<< str[i] << ';' << endl;
		if((str[i] > 96 && str[i] < 123) || (str[i] > 64 && str[i] < 91) || (str[i] == '\0')){
			for(unsigned int j = 0; j < STRING_SIZE - i; j++){
				//cout << "   " << j << ": "<< str[j] << ';' << endl;
				if(str[j] == '\0'){
					break;
				}
				str[j] = str[j+i];
			}
			break;
		}
		if(str[i] == '\0'){
			break;
		}
	}
	//cout << endl;
	for(unsigned int i = STRING_SIZE -1 ; i > 0; i--){
		//cout << i << ": "<< str[i] << ';' << endl;
		if(((str[i] > 96 && str[i] < 123) || (str[i] > 64 && str[i] < 91)) && str[i] != '\0'){
			for(unsigned int j = i+1; j < STRING_SIZE; j++){
				//cout << "   " << j << ": "<< str[j] << ';' << endl;
				if(str[j] == '\0'){
					break;
				}
				str[j] = '\0';
			}
			break;
		}
	}
}

//-------------------------------------------------------
// Name: get_driver_data
// PreCondition:  the prepped parallel arrays
// PostCondition: all arrays contain data from standard in
//---------------------------------------------------------
bool get_driver_data(double timeArray[], char countryArray[][STRING_SIZE], unsigned int numberArray[], char lastnameArray[][STRING_SIZE]) {
  for(unsigned int i = 0; i < SIZE; i++){
	int n = 0;
	cin >> timeArray[i];
	cin >> countryArray[i];
	cin >> n;
	if(n < 0){
		return false;
	}
	numberArray[i] = n;
	cin >> lastnameArray[i];
	trim(countryArray[i]);
	trim(lastnameArray[i]);

	//*
	//cout << "number" << endl;
	if(numberArray[i] > 99){
		return false;
	}
	//cout << "time" << endl;
	if(timeArray[i] < 0){
		return false;
	}
	//cout << "country" << endl;
	for(unsigned int j = 0; j < STRING_SIZE; j++){
		if(j == 3){
			if(countryArray[i][j] == '\0'){
				break;
			}
			else{
				//cout << "j==3 && ! \\0" << endl;
				return false;
			}
		}
		else if(((countryArray[i][j] < 65 || countryArray[i][j] > 90) && j < 3)){
			//cout << "j!=3 && wrong letter" << endl;
			return false;
		}
	}
	//cout << "name" << endl;
	for(unsigned int j = 0; j < STRING_SIZE; j++){
		if(lastnameArray[i][j] == '\0'){
			if(j < 2){
				//cout << "\\0 < 2" << endl;
				return false;
			}
			break;
		}
		if(!((lastnameArray[i][j] > 96 && lastnameArray[i][j] < 123) || (lastnameArray[i][j] > 64 && lastnameArray[i][j] < 91))){
			//cout << "! (96 > x < 123 || 64 > x < 90)" << endl;
			return false;
		}
	}
	//*/
	/* debug print of arrays
	cout << timeArray[i] << " " << numberArray[i] << endl;
		for(unsigned int k = 0; k < STRING_SIZE; k++){
			if(countryArray[i][k] == '\0'){
				break;
			}
			cout << countryArray[i][k];
		}
		cout << endl;
		for(unsigned int k = 0; k < STRING_SIZE; k++){
			if(lastnameArray[i][k] == '\0'){
				break;
			}
			cout << lastnameArray[i][k];
		}
	cout << endl;
	//*/
  }
  return true; // set so it will compile
}

//-------------------------------------------------------
// Name: set_rankings
// PreCondition:  just the time array is passed in, and has valid data
// PostCondition: after a very inefficient nested loop to determine the placements 
// and places the ranks in a new array. That new array is returned
//---------------------------------------------------------
void set_rankings(const double timeArray[], unsigned int rankArray[]){
	TimeRank timeSorted[SIZE];
	for(unsigned int i = 0; i < SIZE; i++){
		timeSorted[i].time = timeArray[i];
		timeSorted[i].number = i; 
	}
	sort_by_time(timeSorted,0,SIZE-1);

	for(unsigned int i = 0; i < SIZE; i++){
		rankArray[timeSorted[i].number] = i+1;
	}
	/*
	for(unsigned int i = 0; i < SIZE; i++){
		for(unsigned int j = 0; j < SIZE; j++){
			if(numberArray[j] == timeSorted[i].number){
				rankArray[j] = i+1;
				break;
			}
		}
	}
	//*/
}


//-------------------------------------------------------
// Name: print_results
// PreCondition:  all parallel arrays are passed in and have valid data
// PostCondition: after a very inefficient nested loop to determine the ranks
// it then displays them along with a delta in time from the start
//---------------------------------------------------------
void print_results(const double timeArray[], const char countryArray[][STRING_SIZE], const char lastnameArray[][STRING_SIZE], const unsigned int rankArray[]){

	std::cout << "Final results!!";
	std::cout << std::setprecision(2) << std::showpoint << std::fixed << std::endl;
	double best_time = 0.0;
		
	// print the results, based on rank, but measure the time difference_type
	for(unsigned int j = 1; j <= SIZE; j++)
	{
		
		// go thru each array, find who places in "i" spot
		for(unsigned int i = 0; i < SIZE; i++)
		{
			if(rankArray[i] == 1) // has to be a better way, but need the starting time
			{
				best_time = timeArray[i];
			}
			
			
			if(rankArray[i] == j) // then display this person's data
			{
				// this needs precision display
				std::cout << "[" << j << "]  " << timeArray[i] << " " << std::setw(15) << std::left << lastnameArray[i] << "\t" << "(" << countryArray[i] << ")  +" << (timeArray[i] - best_time) << std::endl; 
			}
			
		}
	}	
}