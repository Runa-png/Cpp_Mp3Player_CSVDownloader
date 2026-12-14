#pragma once

#include <vector>
#include <map>
#include <string>
#include <variant>
#include <unordered_map>
#include <stddef.h>

#include <iostream>

#include "cppFunctions/mergeSort/sortVect.h"

using namespace std;

template <typename TemplateItem>
sortVector<TemplateItem>::sortVector(vector<TemplateItem> TemplateVector, string key) {
  allTemplateDataVector = TemplateVector;
  keySelected = key;
}

template <typename TemplateItem>
vector<TemplateItem> sortVector<TemplateItem>::start() {
  // Fixes an issue with empty provisions
  if (allTemplateDataVector.empty()) {
    return {};
  }
  
  vector<vector<TemplateItem>> splitVectorVector = splitVectorFunction();

  vector<TemplateItem> sortedTemplateVector = mergeVectorVectorFunction(splitVectorVector);

  return sortedTemplateVector;
}

template <typename TemplateItem>
vector<vector<TemplateItem>> sortVector<TemplateItem>::splitVectorFunction() {
  vector<vector<TemplateItem>> TemplateVectorVector;
  TemplateVectorVector.push_back(allTemplateDataVector);

  bool continueRunning = true;
  vector<vector<TemplateItem>> temporaryVectorVector;
  while (continueRunning) {
    continueRunning = false;
    temporaryVectorVector.clear();
    
    for (vector<TemplateItem> TemplateVector : TemplateVectorVector) {
      int TemplateVectorSize = TemplateVector.size();
      if (TemplateVectorSize > 1) {
        vector<TemplateItem> firstHalf(TemplateVector.begin(), TemplateVector.begin() + TemplateVectorSize / 2);
        vector<TemplateItem> secondHalf(TemplateVector.begin() + TemplateVectorSize / 2, TemplateVector.end());

        temporaryVectorVector.push_back(firstHalf);
        temporaryVectorVector.push_back(secondHalf);

        continueRunning = true;
      } else {
        temporaryVectorVector.push_back(TemplateVector);
      }
    }

    TemplateVectorVector = temporaryVectorVector;
  }

  return TemplateVectorVector;
}

template <typename TemplateItem>
vector<TemplateItem> sortVector<TemplateItem>::mergeVectorVectorFunction(vector<vector<TemplateItem>> TemplateDataVectorVector) {
  vector<vector<TemplateItem>>& TemplateDataVectorVectorReference = TemplateDataVectorVector;
  
  TemplateItem extraTemplateHold;
  bool hasExtraTemplate = false;
  if ((TemplateDataVectorVector.size() % 2) > 0) {
    cout << "Odd amount" << endl;
    hasExtraTemplate = true;
    extraTemplateHold = TemplateDataVectorVector.back().at(0);
    TemplateDataVectorVector.pop_back();
  }


  while (TemplateDataVectorVectorReference.size() > 1) {

    vector<vector<TemplateItem>> mergedTemplateVectorVector;
    mergedTemplateVectorVector.clear();

    size_t iterationIndex = 0;
    while (iterationIndex < TemplateDataVectorVectorReference.size()) {
      size_t firstVectorIndex = 0;
      size_t secondVectorIndex = 0;

      vector<TemplateItem> mergedTemplateVector;

      vector<TemplateItem> firstVector = TemplateDataVectorVectorReference.at(iterationIndex);
      
      if (iterationIndex + 1 != TemplateDataVectorVectorReference.size()) {
        vector<TemplateItem> secondVector = TemplateDataVectorVectorReference.at(iterationIndex + 1);

        unordered_map<string, string> firstVectorValueMap;
        unordered_map<string, string> secondVectorValueMap;
        while ((firstVectorIndex < firstVector.size()) && (secondVectorIndex < secondVector.size())) {
          firstVectorValueMap = getValue(firstVector.at(firstVectorIndex));
          secondVectorValueMap = getValue(secondVector.at(secondVectorIndex));

          if ( (firstVectorValueMap.at("type") == "string") ? (firstVectorValueMap.at("data") < secondVectorValueMap.at("data")) : (stoi(firstVectorValueMap.at("data")) < stoi(secondVectorValueMap.at("data"))) ) {
            mergedTemplateVector.push_back(firstVector.at(firstVectorIndex));
            firstVectorIndex++;
          } else {
            mergedTemplateVector.push_back(secondVector.at(secondVectorIndex));
            secondVectorIndex++;
          }
        }

        while (firstVectorIndex < firstVector.size()) {
          mergedTemplateVector.push_back(firstVector.at(firstVectorIndex));
          firstVectorIndex++;
        }

        while (secondVectorIndex < secondVector.size()) {
          mergedTemplateVector.push_back(secondVector.at(secondVectorIndex));
          secondVectorIndex++;
        }

        iterationIndex = iterationIndex + 2;

        mergedTemplateVectorVector.push_back(mergedTemplateVector);
        mergedTemplateVector.clear();
      } else {
        mergedTemplateVectorVector.push_back(firstVector);
        iterationIndex++;
      }
    }

    TemplateDataVectorVectorReference = mergedTemplateVectorVector;
    mergedTemplateVectorVector.clear();
  }

  vector<TemplateItem> sortedTemplateVector;
  for (vector<TemplateItem> TemplateDataVector : TemplateDataVectorVectorReference) {
    for (TemplateItem item : TemplateDataVector) {
      sortedTemplateVector.push_back(item);
    }
  }

  if (hasExtraTemplate) {
    bool itemInserted = false;
    size_t templateIndex = 0;

    unordered_map<string, string> extraValueDataMap = getValue(extraTemplateHold);
    while (templateIndex < sortedTemplateVector.size()) {
      unordered_map<string, string> templateValueDataMap = getValue(sortedTemplateVector.at(templateIndex));
      
      if ((templateValueDataMap.at("type") == "string") ? (templateValueDataMap.at("data") > extraValueDataMap.at("data")) : (stoi(templateValueDataMap.at("data")) > stoi(extraValueDataMap.at("data")))) {
        sortedTemplateVector.insert(sortedTemplateVector.begin() + templateIndex, extraTemplateHold);
        itemInserted = true;
        break;
      }

      templateIndex++;
    }
    
    if (!itemInserted) {
      sortedTemplateVector.push_back(extraTemplateHold);
    }
  }
  
  return sortedTemplateVector;
}

template <typename TemplateItem>
unordered_map<string, string> sortVector<TemplateItem>::getValue(const TemplateItem& item) {
  auto keyMap = item.getKeyMap();
  
  if (!keyMap.contains(keySelected)) {
    throw invalid_argument("Invalid Key");
  }

  auto& value = keyMap.at(keySelected);
  if (holds_alternative<const int*>(value)) {
    return {{"data", to_string(*get<const int*>(value))}, {"type", "int"}};
  } else if (holds_alternative<const string*>(value)) {
    return {{"data", *get<const string*>(value)}, {"type", "string"}};
  } else {
    throw invalid_argument("Unable to process that data type");
  }
}