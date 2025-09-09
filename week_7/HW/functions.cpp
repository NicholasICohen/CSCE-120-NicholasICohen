#include <iostream>
#include <sstream>
#include <fstream>
#include <cmath>
#include "functions.h"

using std::cout, std::endl, std::string;

void initializeImage(Pixel image[][MAX_HEIGHT]) {
  // iterate through columns
  for (unsigned int col = 0; col < MAX_WIDTH; col++) {
    // iterate through rows
    for (unsigned int row = 0; row < MAX_HEIGHT; row++) {
      // initialize pixel
      image[col][row] = {0, 0, 0};
    }
  }
}

void loadImage(string filename, Pixel image[][MAX_HEIGHT], unsigned int& width, unsigned int& height) {
  // TODO: implement (part 1)
  std::ifstream ifImg;
  ifImg.open(filename);
  std::stringstream ss;
  //unsigned int count;
  if(!ifImg.is_open()){
    ss << "Failed to open " << filename;
    throw std::runtime_error(ss.str());
  }
  string fType;
  ifImg >> fType;
  if(!(fType == "P3" || fType == "p3")){
    ss << "Invalid type " << fType;
    throw std::runtime_error(ss.str());
  }
  ifImg >> width;
  ifImg >> height;
  if(width < 1 || height < 1 || width > MAX_WIDTH || height > MAX_HEIGHT){
    throw std::runtime_error("Invalid dimensions");
  }
  int maxColVal;
  ifImg >> maxColVal;
  if(maxColVal != 255){
    throw std::runtime_error("Invalid max color value");
  }
  Pixel temp = {0,0,0};
  for(unsigned int y =0; y < height; y++){
    for(unsigned int x = 0; x < width; x++){
      temp.b = -1111;
      ifImg >> temp.r;
      ifImg >> temp.g;
      ifImg >> temp.b; 
      if(temp.r < 0 || temp.r > 255 || temp.g < 0|| temp.g > 255 || (temp.b < 0 && temp.b != -1111)|| temp.b > 255){
        throw std::runtime_error("Invalid color value");
      }
      image[x][y] = temp;      
    }
    if(ifImg.eof()){
      //cout << ":" << image[width-1][y].b << " : " << static_cast<bool>(image[width-1][y].b) << endl;
      if(image[width-1][y].b == -1111){
        throw std::runtime_error("Not enough values");
      }
    }
  }
  //ifImg >> maxColVal;
  int num = -1;
  ifImg >> num;
  if(num != -1){
    throw std::runtime_error("Too many values");
  }
  ifImg.close();
}

void outputImage(string filename, Pixel image[][MAX_HEIGHT], unsigned int width, unsigned int height) {
  std::ofstream ofImg;
  ofImg.open(filename);
  ofImg << "P3" << endl;
  ofImg << width << " " << height << endl;
  ofImg << 255 << endl;
  Pixel* tempPix;
  for(unsigned int y =0; y < height; y++){
    for(unsigned int x = 0; x < width; x++){
      tempPix = &image[x][y];
      ofImg << tempPix -> r << " " <<tempPix -> g << " " << tempPix -> b << " ";
    }
    if(!ofImg.good()){
      ofImg.close();
      throw std::runtime_error("error writing to file");
    }
    ofImg << endl;
  }
  ofImg.close();
}

unsigned int energy(Pixel image[][MAX_HEIGHT], unsigned int x, unsigned int y, unsigned int &width, unsigned int &height) {
  unsigned int dX, dY, last = x - 1, next = x + 1;
  //cout << "calc energy at (" << x << "," << y << ") : ";
  Pixel *lPix, *nPix; 
  if(x == 0){
    last = width - 1;
  }
  if(x == width - 1){
    next = 0;
  }
  //cout << "x:\tnext: " << next << "\tlast: " << last;
  //*
  lPix = &image[last][y];
  nPix = &image[next][y];
  dX = std::pow((lPix -> r) - (nPix -> r),2) + std::pow((lPix -> g) - (nPix -> g),2) + std::pow((lPix -> b) - (nPix -> b),2);
  //*/
  last = y - 1;
  next = y + 1;
  if(y == 0){
    last = height - 1;
  }
  if(y == height - 1){
    next = 0;
  }
  //cout << "\t\ty:\tnext: " << next << "\tlast: " << last << endl;
  //*
  lPix = &image[x][last];
  nPix = &image[x][next];
  dY = std::pow((lPix -> r) - (nPix -> r),2) + std::pow((lPix -> g) - (nPix -> g),2) + std::pow((lPix -> b) - (nPix -> b),2);
  //*/
  return dX+dY;
}

/*
void findVertSeam(Pixel image[][MAX_HEIGHT], unsigned int width, unsigned int height, unsigned int seam[],unsigned int &totalEnergy, unsigned int location){
  unsigned int v1,v2,v3;
  totalEnergy = energy(image,location,0,width,height);
  seam[0] = location;
  for(int i = 0; i < height-1; i++){
    if(location == 0){
      v2 = energy(image,location,i+1,width,height);
      v3 = energy(image,location+1,i+1,width,height);
      v1 = v2+1;
    }
    else if(location == width-1){
      v2 = energy(image,location,i+1,width,height);
      v1 = energy(image,location-1,i+1,width,height);
      v3 = v1+1;
    }
    else{
      v1 = energy(image,location-1,i+1,width,height);
      v2 = energy(image,location,i+1,width,height);
      v3 = energy(image,location+1,i+1,width,height);
    }
    if(v1 < v2 && v1 < v3){
      location -= 1;
      totalEnergy += v1;
    }
    else if(v3 < v2){
      location += 1;
      totalEnergy += v3;
    }
    else{
      totalEnergy += v2;
    }
    seam[i+1] = location;
  }
}
*/

unsigned int loadVerticalSeam(Pixel image[][MAX_HEIGHT], unsigned int start_col, unsigned int width, unsigned int height, unsigned int seam[]) {
  unsigned int v1,v2,v3, location = start_col;
  unsigned int totalEnergy = energy(image,location,0,width,height);
  seam[0] = location;
  for(unsigned int i = 0; i < height-1; i++){
    if(location == 0){
      v2 = energy(image,location,i+1,width,height);
      v3 = energy(image,location+1,i+1,width,height);
      v1 = v2+1;
    }
    else if(location == width-1){
      v2 = energy(image,location,i+1,width,height);
      v1 = energy(image,location-1,i+1,width,height);
      v3 = v1+1;
    }
    else{
      v1 = energy(image,location-1,i+1,width,height);
      v2 = energy(image,location,i+1,width,height);
      v3 = energy(image,location+1,i+1,width,height);
    }
    if(v1 < v2 && v1 < v3){
      location -= 1;
      totalEnergy += v1;
    }
    else if(v3 < v2){
      location += 1;
      totalEnergy += v3;
    }
    else{
      totalEnergy += v2;
    }
    seam[i+1] = location;
  }
  return totalEnergy;
}

unsigned int loadHorizontalSeam(Pixel image[][MAX_HEIGHT], unsigned int start_row, unsigned int width, unsigned int height, unsigned int seam[]) {
  unsigned int v1,v2,v3, location = start_row;
  unsigned int totalEnergy = energy(image,0,location,width,height);
  seam[0] = location;
  for(unsigned int i = 0; i < width-1; i++){
    if(location == 0){
      v2 = energy(image,i+1,location,width,height);
      v3 = energy(image,i+1,location+1,width,height);
      v1 = v2+1;
    }
    else if(location == height-1){
      v2 = energy(image,i+1,location,width,height);
      v1 = energy(image,i+1,location-1,width,height);
      v3 = v1+1;
    }
    else{
      v1 = energy(image,i+1,location-1,width,height);
      v2 = energy(image,i+1,location,width,height);
      v3 = energy(image,i+1,location+1,width,height);
    }
    if(v3 < v2 && v3 < v1){
      location += 1;
      totalEnergy += v3;
    }
    else if(v1 < v2){
      location -= 1;
      totalEnergy += v1;
    }
    else{
      totalEnergy += v2;
    }
    seam[i+1] = location;
    //cout << location << ", ";
  }
  return totalEnergy;
  //cout << endl;
}

void findMinVerticalSeam(Pixel image[][MAX_HEIGHT], unsigned int width, unsigned int height, unsigned int seam[]) {
  unsigned int energyI,minEnrg;
  unsigned int *seamI = new unsigned int[MAX_HEIGHT], *minSeam = new unsigned int[MAX_HEIGHT];
  //findVertSeam(image,width,height,minSeam,minEnrg,0);
  minEnrg = loadVerticalSeam(image, 0, width, height, minSeam);
  for(unsigned int i = 1; i < width; i++){
    //findVertSeam(image,width,height,seamI,energyI,i);
    energyI = loadVerticalSeam(image, i, width, height, seamI);
    if(energyI < minEnrg){
      minEnrg = energyI;
      energyI = 0;
      delete[] minSeam;
      minSeam = seamI;
      seamI = new unsigned int[MAX_HEIGHT];
      //cout << "assigning new low" << endl;
    }
  }
  //cout << "output image" << endl;
  for(unsigned int i = 0; i < height; i++){
    //cout << i << endl;
    seam[i] = minSeam[i];
  }
}

void findMinHorizontalSeam(Pixel image[][MAX_HEIGHT], unsigned int width, unsigned int height, unsigned int seam[]) {
  unsigned int energyI,minEnrg;
  unsigned int *seamI = new unsigned int[MAX_WIDTH], *minSeam = new unsigned int[MAX_WIDTH];
  minEnrg = loadHorizontalSeam(image, 0, width, height, minSeam);
  for(unsigned int i = 1; i < height; i++){
    energyI = loadHorizontalSeam(image, i, width, height, seamI);
    if(energyI < minEnrg){
      minEnrg = energyI;
      energyI = 0;
      delete[] minSeam;
      minSeam = seamI;
      seamI = new unsigned int[MAX_WIDTH];
    }
  }
  for(unsigned int i = 0; i < width; i++){
    //cout << i << endl;
    seam[i] = minSeam[i];
    //cout << seam[i] << " " << minSeam[i];
  }
}

void removeVerticalSeam(Pixel image[][MAX_HEIGHT], unsigned int& width, unsigned int height, unsigned int verticalSeam[]) {
  for(unsigned int i = 0; i < height; i++){
    for(unsigned int j = verticalSeam[i]; j < width-1; j++){
      image[j][i] = image[j+1][i];
    }
  }
  width--;
}

void removeHorizontalSeam(Pixel image[][MAX_HEIGHT], unsigned int width, unsigned int& height, unsigned int horizontalSeam[]) {
  for(unsigned int x = 0; x < width; x++){
    for(unsigned int y = horizontalSeam[x]; y < height - 1; y++){
      image[x][y] = image[x][y+1];
    }
  }
  height--;
}
