#include <iostream>
#include <sstream>
#include <fstream>
#include <cmath>
#include "functions.h"

using std::cout, std::endl, std::cin, std::string, std::stringstream;

void displayEnergy(Pixel image1[][MAX_HEIGHT], unsigned int &width, unsigned int &height){
  //std::cerr << "im crying" << endl;
  //cout << "the function at least started" << endl;
  unsigned int pEnergy;
  //cout << "making image 2" << endl;
  static Pixel image2[MAX_WIDTH][MAX_HEIGHT];
  //cout << "done" << endl;
  //cout << "initializing image 2" << endl;
  initializeImage(image2);
  //cout << "done" << endl;
  for(unsigned int x = 0; x < width; x++){
    for(unsigned int y = 0; y < height; y++){
      pEnergy = energy(image1,x,y,width,height);
      pEnergy = static_cast<int>((std::log10(pEnergy)/5.6)*255);
      if(pEnergy > 255){
        pEnergy = 255;
      }
      if(pEnergy < 215){
        pEnergy = static_cast<int>(std::pow(pEnergy/215.0,4)*215);
      }
      Pixel px = {static_cast<short>(pEnergy),static_cast<short>(pEnergy),static_cast<short>(pEnergy)};
      //cout << pEnergy << " ";
      image2[x][y] = px;
    }
    //cout << endl;
  }
  //*
  stringstream ss;
  ss << "energy" << width << "X" << height << ".ppm";
  //cout << "saving image" << endl;
  outputImage(ss.str().c_str(), image2, width, height);
  //*/
}

int main() {
  // 2D array of pixels
  static Pixel image[MAX_WIDTH][MAX_HEIGHT];  
  
  // initialize 2D array
  initializeImage(image);

  // declare variables
  string filename;
  unsigned int width = 0;
  unsigned int height = 0;
  unsigned int targetWidth = 0;
  unsigned int targetHeight = 0;
  
  // accept filename
  cout << "Input filename: ";
  cin >> filename;

  try {
    // attempt to load image
    loadImage(filename, image, width, height);
    cout << "Detected image width: " << width << endl;
    cout << "Detected image height: " << height << endl;
  } 
  catch (std::exception &ex) {
    cout << "Exception thrown: " << ex.what() << endl;
    return 1; // exit with error
  }

  // accept target dimensions
  cout << "Input target width: ";
  cin >> targetWidth;
  cout << "Input target height: ";
  cin >> targetHeight;

  // TODO: add code to validate input (part 1)
  // Exit program with error if there are problems with 
  //   targetWidth or targetHeight
  if(targetWidth > width || targetWidth < 1 || targetHeight > height || targetHeight < 1){
    cout << "Invalid target dimensions" << endl;
    return 1;
  }

  cout << "Start carving..." << endl;
  //unsigned int seam[MAX_HEIGHT];
  //findMinVerticalSeam(image,width,height,seam);
  //cout << "found the seam, outputting" << endl;
  //string fName = "seamVis.ppm";
  //outputImage(fName.c_str(),image,width,height);
  displayEnergy(image,width,height);
  //return 1;
  while ((width - targetWidth > 0) || (height - targetHeight > 0)) {
     
     if (width - targetWidth > 0) {
      //cout << "carving : " << width << endl;
      unsigned int verticalSeam[MAX_HEIGHT];
      findMinVerticalSeam(image, width, height, verticalSeam); // uncomment when ready to use (part2)
      removeVerticalSeam(image, width, height, verticalSeam); // uncomment when ready to use (part 2)
      //cout << "seam at" << verticalSeam[0] << endl;
     }
     if (height - targetHeight > 0) {
      unsigned int horizontalSeam[MAX_WIDTH];
      findMinHorizontalSeam(image, width, height, horizontalSeam); // uncomment when ready to use (part 2 extra credit)
      removeHorizontalSeam(image, width, height, horizontalSeam); // uncomment when ready to use (part 2 extra credit)
      //cout << "seam at :" << horizontalSeam[0] << endl;
    }
  }
  
  try {
    // attempt to output image
    stringstream ss;
    ss << "carved" << width << "X" << height << ".ppm";
    //cout << "saving image" << endl;
    outputImage(ss.str().c_str(), image, width, height);
  } 
  catch (std::exception &ex) {
    cout << "Exception thrown: " << ex.what() << endl;
    return 1; // exit with an error
  }

  cout << "Image output" << endl;

  return 0; // exit without errors
}
