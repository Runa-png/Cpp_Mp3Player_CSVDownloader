#pragma once

#include <string>
#include <sqlite3.h>

#include <vector>
#include <map>

class sqlite3wrapper {
  public:
    sqlite3wrapper(std::string);
    
    template<typename... Args>
    int execute(std::string, Args...);

    void printVectorData();

    // Database variables
    sqlite3* db;
    sqlite3_stmt* statement = nullptr;

    // Statement returns
    std::vector<std::map<std::string, std::string>> vectorMap;
};

#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.tpp"