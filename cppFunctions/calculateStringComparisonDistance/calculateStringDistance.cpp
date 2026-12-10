#include <string>
#include <vector>
#include <stddef.h>

#include "cppFunctions/calculateStringComparisonDistance/calculateStringDistance.h"

using namespace std;

int calculateStringDistance::start(string string1, string string2) {
  // A 2D map for the numbers for calculating string distance
  vector<vector<int>> mathMap = {};

  // Create the amount of vectors required to complete the Y axis (string 2 is the Y axis), and assign numbers based on its index
  for (size_t count = 0 ; count != (string2.size() + 1) ; count++) {
    mathMap.push_back({});
  } 

  size_t stringOneIndex;
  size_t stringTwoIndex;
  
  // Plot the top axis
  for (stringOneIndex = 0 ; stringOneIndex != string1.size() + 1 ; stringOneIndex++) {
    mathMap.at(0).push_back(stringOneIndex);
  }

  // Plot the side axis
  for (stringTwoIndex = 1 ; stringTwoIndex != string2.size() + 1 ; stringTwoIndex++) {
    mathMap.at(stringTwoIndex).push_back(stringTwoIndex);
  }

  for (stringTwoIndex = 1 ; stringTwoIndex != string2.size() + 1 ; stringTwoIndex++) {
    for (stringOneIndex = 1 ; stringOneIndex != string1.size() + 1 ; stringOneIndex++) {
      int calculatedValue = calculateCell(mathMap.at(stringTwoIndex-1).at(stringOneIndex), mathMap.at(stringTwoIndex).at(stringOneIndex-1), mathMap.at(stringTwoIndex-1).at(stringOneIndex-1), string1.at(stringOneIndex-1), string2.at(stringTwoIndex-1));
      mathMap.at(stringTwoIndex).push_back(calculatedValue);
    }
  }

  return mathMap.at(stringTwoIndex-1).at(stringOneIndex-1);
}

int calculateStringDistance::calculateCell(int top, int left, int topLeft, char letter1, char letter2) {
  int topCellCalculation = (top + 1);
  int leftCellCalculation = (left + 1);
  int topLeftCellCalculation = topLeft + ((letter1 != letter2) ? 1 : 0); // Add 1 if different, else add 0;
 
  int cellValue = min(topCellCalculation, leftCellCalculation);
  cellValue = min(cellValue, topLeftCellCalculation); // Min only takes 2 statements, so we run min twice
  
  return cellValue;
}