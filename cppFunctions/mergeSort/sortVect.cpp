#include <vector>
#include <map>
#include <string>

#include <iostream>
#include <cstddef>

#include "cppFunctions/mergeSort/sortVect.h"

using namespace std;

sortVector::sortVector(vector<map<string, string>> allData, string key) : allSongDataVector(allData) {  
  // changeableSongDataVectorVector; Stores things like [ [ {}, {}, {} ] ] or [ [{}], [{}], [{}] ]
  changeableSongDataVectorVector.push_back(allSongDataVector); // Stores [ [ {}, {}, {} ] ]
  selectedKey = key;
}

vector<map<string, string>> sortVector::start() {
  split(); // It manipulates changeableSongDataVectorVector
  vector<vector<map<string, string>>> sortedDataVectorVector = merge();
  vector<map<string, string>> sortedDataVector = sortedDataVectorVector.at(0);
  return sortedDataVector;
}

void sortVector::split() {
  vector<vector<map<string, string>>> tempHold;
  while (changeableSongDataVectorVector.size() != allSongDataVector.size()) {    
    for (vector<map<string, string>> mapVector : changeableSongDataVectorVector) {
      int size = mapVector.size();
      
      if (size != 1) {
        vector<map<string, string>> firstHalf(mapVector.begin(), mapVector.begin() + size / 2);
        tempHold.push_back(firstHalf);
        vector<map<string, string>> secondHalf(mapVector.begin() + size / 2, mapVector.end());
        tempHold.push_back(secondHalf);
      } else {
        tempHold.push_back(mapVector);
      }
    }
    changeableSongDataVectorVector = tempHold;
    tempHold.clear();
  }
}

vector<vector<map<string, string>>> sortVector::merge() {
  vector<vector<map<string, string>>> vectorVectorCopy = changeableSongDataVectorVector;
  
  // The merge only works with even amounts of entries
  vector<map<string, string>> extraItem;
  if (vectorVectorCopy.size() % 2) {
    extraItem = vectorVectorCopy.back();
    vectorVectorCopy.pop_back();
  }

  while (vectorVectorCopy.size() != 1) { // Run while the copy has multiple vectors
    size_t index = 0;
    vector<map<string, string>> newDataVector; // Stores [ {} , {} ] , then pushed to VectorVector
    vector<vector<map<string, string>>> newDataVectorVector; // stores [ [{}, {}], [{}, {}] ]
    while (index < vectorVectorCopy.size()) { // size = 4 index = 0 : index lands on [0,2,4] 4 == size, so ends
      size_t firstIndex = 0;
      size_t secondIndex = 0;
      
      vector<map<string, string>> firstHalf = vectorVectorCopy.at(index);
      // Account for an odd vector
      if (index + 1 >= vectorVectorCopy.size()) {
        newDataVectorVector.push_back(firstHalf);
      } else {
      
      vector<map<string, string>> secondHalf = vectorVectorCopy.at(index+1);
      
      // Create a vector that contains the sorted section, just the bit in firstHalf and secondHalf
      while (firstIndex < firstHalf.size() and secondIndex < secondHalf.size()) {
        if (firstHalf.at(firstIndex).at(selectedKey) < secondHalf.at(secondIndex).at(selectedKey)) {
          newDataVector.push_back(firstHalf.at(firstIndex));
          firstIndex++;
        } else {
          newDataVector.push_back(secondHalf.at(secondIndex));
          secondIndex++;
        }
      }

      while (firstIndex < firstHalf.size()) { // Clean up remaining items inside of firstHalf
        newDataVector.push_back(firstHalf.at(firstIndex));
        firstIndex++;
      }

      while (secondIndex < secondHalf.size()) { // Clean up remaining items inside of secondHalf
        newDataVector.push_back(secondHalf.at(secondIndex));
        secondIndex++;
      }

      newDataVectorVector.push_back(newDataVector);
      newDataVector.clear();

      }

      index = index + 2;
    }
    vectorVectorCopy = newDataVectorVector;
  }

  if (!extraItem.empty()) {
    bool inserted = false;
    for (size_t index = 0 ; index < vectorVectorCopy.at(0).size() ; index++) {
      if (vectorVectorCopy.at(0).at(index).at(selectedKey) > extraItem.at(0).at(selectedKey)) {
        vectorVectorCopy.at(0).insert(vectorVectorCopy.at(0).begin() + index, extraItem.at(0));
        inserted = true;
        break;
      }
    }

    // Element is at the end, so it didn't get added
    if (! inserted) {
      vectorVectorCopy.at(0).push_back(extraItem.at(0));
    }
  }

  return vectorVectorCopy;
}