#pragma once

#include <string>

class calculateStringDistance {
  public:
    int full_comparison(std::string, std::string);
    int partial_comparison(std::string, std::string);
    int calculateCell(int top, int left, int topLeft, char letter1, char letter2);
};

void printMap(std::vector<std::vector<int>>);