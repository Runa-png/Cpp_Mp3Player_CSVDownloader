#include <vector>
#include <map>
#include <string>

#include <iostream>
#include <cstddef>

#include "cppFunctions/mergeSort/sortVect.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

using namespace std;

sortVector::sortVector(vector<song> allData, string key) : allSongDataVector(allData) {  
  // changeableSongDataVectorVector; Stores things like [ [ {}, {}, {} ] ] or [ [{}], [{}], [{}] ]
  changeableSongDataVectorVector.push_back(allSongDataVector); // Stores [ [ {}, {}, {} ] ]
  selectedKey = key;
}

vector<song> sortVector::start() {
  cout << "Starting Split" << endl;
  split(); // It manipulates changeableSongDataVectorVector
  cout << "Split complete" << endl;
  vector<vector<song>> sortedDataVectorVector = merge();
  cout << "Merge complete" << endl;
  
  if (!sortedDataVectorVector.empty()) {
    vector<song> sortedDataVector = sortedDataVectorVector.at(0);
    return sortedDataVector;
  } else {
    return {};
  }
}

void sortVector::split() {
  vector<vector<song>> tempHold;
  while (true) {    
    bool finished = true;
    for (vector<song>& mapVector : changeableSongDataVectorVector) {
      int size = mapVector.size();
      
      if (size > 1) {
        vector<song> firstHalf(mapVector.begin(), mapVector.begin() + size / 2);
        tempHold.push_back(firstHalf);
        vector<song> secondHalf(mapVector.begin() + size / 2, mapVector.end());
        tempHold.push_back(secondHalf);
        finished = false;
      } else {
        tempHold.push_back(mapVector);
      }
    }
    changeableSongDataVectorVector = tempHold;
    tempHold.clear();

    if (finished) {
      break;
    }
  }
}

vector<vector<song>> sortVector::merge() {
  vector<vector<song>> vectorVectorCopy = changeableSongDataVectorVector;
  
  // The merge only works with even amounts of entries
  vector<song> extraItem;
  if (vectorVectorCopy.size() % 2) {
    extraItem = vectorVectorCopy.back();
    vectorVectorCopy.pop_back();
  }

  while (vectorVectorCopy.size() > 1) { // Run while the copy has multiple vectors
    size_t index = 0;
    vector<song> newDataVector; // Stores [ {} , {} ] , then pushed to VectorVector
    vector<vector<song>> newDataVectorVector; // stores [ [{}, {}], [{}, {}] ]
    while (index < vectorVectorCopy.size()) { // size = 4 index = 0 : index lands on [0,2,4] 4 == size, so ends
      size_t firstIndex = 0;
      size_t secondIndex = 0;
      
      vector<song> firstHalf = vectorVectorCopy.at(index);
      // Account for an odd vector
      if (index + 1 >= vectorVectorCopy.size()) {
        newDataVectorVector.push_back(firstHalf);
      } else {
      
      vector<song> secondHalf = vectorVectorCopy.at(index+1);
      
      // Create a vector that contains the sorted section, just the bit in firstHalf and secondHalf
      while (firstIndex < firstHalf.size() and secondIndex < secondHalf.size()) {
        if (firstHalf.at(firstIndex).songDataVector.at(selectedKey) < secondHalf.at(secondIndex).songDataVector.at(selectedKey)) {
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
      if (vectorVectorCopy.at(0).at(index).songDataVector.at(selectedKey) > extraItem.at(0).songDataVector.at(selectedKey)) {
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