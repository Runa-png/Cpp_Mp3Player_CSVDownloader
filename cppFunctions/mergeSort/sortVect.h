#pragma once

#include <vector>
#include <map>
#include <string>
#include <unordered_map>
#include <variant>

template <typename TemplateItem>
class sortVector {
  public:
    std::vector<TemplateItem> allTemplateDataVector;
    std::string keySelected;

    std::vector<TemplateItem> start();
    sortVector(std::vector<TemplateItem>, std::string);
    std::vector<std::vector<TemplateItem>> splitVectorFunction();
    std::vector<TemplateItem> mergeVectorVectorFunction(std::vector<std::vector<TemplateItem>>);
    std::unordered_map<std::string, std::string> getValue(const TemplateItem&);
};

#include "sortVect.tpp"