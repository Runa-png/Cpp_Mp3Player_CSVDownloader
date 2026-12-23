#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cstddef>

#include <sqlite3.h>

using namespace std;

inline sqlite3wrapper::sqlite3wrapper(string dbLocation) {
  if (dbLocation.size() < 1) { // Crash if there is no database location
    throw runtime_error("Database locations was not provided");
  }

  if (sqlite3_open(dbLocation.c_str(), &db) != SQLITE_OK) {
    throw runtime_error(sqlite3_errmsg(db));
  }
}

template<typename... Args>
int sqlite3wrapper::execute(string query, Args... args) {
  const char* charQuery = query.c_str();

  // Prepare the query into the statement object
  int prepareQueryResponse = sqlite3_prepare_v2(db, charQuery, -1, &statement, nullptr);
  if (prepareQueryResponse != SQLITE_OK) {
    throw runtime_error(string(sqlite3_errmsg(db)) + " | " + query);
  }

  // If args, decompile it into a string Vector
  vector<string> argsVector;
  if (sizeof...(args) > 0) {
    ((argsVector.push_back(string(args))), ...);
  }

  // Use the decompiled args to write it into the query
  for (size_t index=0 ; index < argsVector.size() ; index++) {
    sqlite3_bind_text(statement, index+1, argsVector.at(index).c_str(), -1, SQLITE_TRANSIENT);
  }

  int queryStepResponse;

  vector<map<string, string>> dataResponseVectorMap;
  while ((queryStepResponse = sqlite3_step(statement)) == SQLITE_ROW) {
    map<string, string> dataMap;

    int columnCount = sqlite3_column_count(statement);

    for (int i=0 ; i<columnCount ; i++) {
      auto columnValueRaw = sqlite3_column_text(statement, i);
      const char* columnValue = (columnValueRaw ? reinterpret_cast<const char*>(columnValueRaw) : "NULL");
      
      string columnName = string(sqlite3_column_name(statement, i));

      dataMap[columnName] = columnValue;
    }

    dataResponseVectorMap.push_back(dataMap);
  }

  if (queryStepResponse != SQLITE_DONE) {
    cout << "SQLite error: " << sqlite3_errmsg(db) << endl;
  }

  if (!dataResponseVectorMap.empty()) {
    vectorMap = dataResponseVectorMap;
  }

  sqlite3_finalize(statement);

  return 0;
}

inline void sqlite3wrapper::printVectorData() {
  for (std::map<std::string, std::string> mapObj : vectorMap) {
    for(auto it = mapObj.begin(); it != mapObj.end(); ++it) {
      cout << it->first << " : " << it->second << endl;
    }
  }
}