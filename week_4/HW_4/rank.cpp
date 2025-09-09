/******************************************************************************

File: main.cpp
Author: Prof. Lupoli & Andrew Nemec
Date: 2/16/2021
Section: 
E-mail: slupoli@tamu.edu
Description:
This file contains C++  code that will simulate data collected from a track 
event with 9 lanes. The code will sort the order, then display the results

Updates
Author: J. Michael Moore & Paul Taele
Author: J. Michael Moore

Input information format
<Time (double)> <Abbreviated Country (String)> <Uniform number (int)> <Lastname (String)>
32.7 USA 12 Moore
36.5 RUS 35 Polsley
45.8 ENG 73 Teale
52.34 CHN 14 Nemec
76.45 ITY 23 Lupoli     

*******************************************************************************/

#include <iostream>
#include <cstring>
#include "rank_functions.h"

using std::cin; using std::cout; using std::endl;

int main()
{
    /*
    char testTrim[STRING_SIZE];
    for(unsigned int i = 0; i < STRING_SIZE; i++){
        testTrim[i] = '\0';
    }
    for(unsigned int i = 0; i < 17; i++){
        testTrim[i] = ' ';
    }
    testTrim[9] = 'h';
    testTrim[10] = 'i';

    cout << endl << '|';
    for(unsigned int i = 0; i < STRING_SIZE; i++){
        if(testTrim[i] == '\0'){
            break;
        }
        cout << testTrim[i];
    }
    cout << '|' << endl;

    trim(testTrim);
    cout << endl << '|';
    for(unsigned int i = 0; i < STRING_SIZE; i++){
        if(testTrim[i] == '\0'){
            break;
        }
        cout << testTrim[i];
    }
    cout << '|' << endl;
    //*/
    //*
	double timeArray[SIZE]; 
    char countryArray[SIZE][STRING_SIZE];
	unsigned int numberArray[SIZE]; 
    char lastnameArray[SIZE][STRING_SIZE];
    unsigned int rankArray[SIZE];

	prep_double_array(timeArray);
    prep_string_array(countryArray);
    prep_unsigned_int_array(numberArray);
    prep_string_array(lastnameArray);
    prep_unsigned_int_array(rankArray);

    if(!get_driver_data(timeArray,countryArray,numberArray,lastnameArray)){
        cout << "Bad input" << endl;
        return 1;
    }
    set_rankings(timeArray,rankArray);
    print_results(timeArray,countryArray,lastnameArray,rankArray);
    //*/
    return 0; 
}

