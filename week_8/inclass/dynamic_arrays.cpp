#include <iostream>
#include <fstream>
#include <string>


using std::cout, std::endl, std::cin, std::string;
int main(){
    int rows = 2, cols = 3;
    int** dynArr = new int*[rows];
    for(int i = 0; i  < rows; i++){
        dynArr[i] = new int[cols]{i+1,i+2,i+3};
    }
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            cout << dynArr[i][j] << " ";
        }
        cout << endl;
    }

    string filename;
    cin >> filename;
    std::ifstream inVal;
    inVal.open(filename);
    int rowAdd, colAdd, numAdd;
    inVal >> rowAdd >> colAdd >> numAdd;
    int** newArr = new int*[rows+rowAdd];
    for(int i = 0; i < rows+rowAdd; i++){
        newArr[i] = new int[cols+colAdd];
        if(i < rows){
            for(int j = 0; j < cols; j++){
                newArr[i][j] = dynArr[i][j];
            }
            for(int j = cols; j < cols+colAdd; j++){
                newArr[i][j] = numAdd;
            }
        }
        else{
            for(int j = 0; j < cols+colAdd; j++){
                newArr[i][j] = numAdd;
            }
        }   
    }
    for(int i = 0; i < rows; i++){
        delete[] dynArr[i];
    }
    delete[] dynArr;
    dynArr = newArr;
    for(int i = 0; i < rows+rowAdd; i++){
        for(int j = 0; j < cols+colAdd; j++){
            cout << dynArr[i][j] << " ";
        }
        cout << endl;
    }
}