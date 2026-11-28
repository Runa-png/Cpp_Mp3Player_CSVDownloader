#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

#include <sqlite3.h>
#include <iostream>
#include <map>
#include <string>

std::vector<std::map<std::string, std::string>> pullMusicFiles::findSongs() {
  std::cout << "Searching for music files" << std::endl;

  sqlite3* db;
  songDataVector; // std::vector<std::map<std::string, std::string>>

  // Open the database
  if (sqlite3_open("appData/database.db", &db) != SQLITE_OK) {
    sqlite3_close(db);
  } else { 

  // Pull all data out of the songs table
  const char* query = "SELECT * FROM songs";
  sqlite3_exec(db, query, pullMusicFiles::callBack, this, nullptr);

  return songDataVector;
  }
}

int pullMusicFiles::callBack(void* data, int argc, char** argv, char** columnNames) {
  std::map<std::string,std::string> songData;

  pullMusicFiles* parent = static_cast<pullMusicFiles*>(data); // Effectively a parent, sqlite requires static functions
  
  for (int i = 0; i < argc; i++) {
    songData[columnNames[i]] = argv[i] ? argv[i] : "NULL";
  }

  parent->songDataVector.push_back(songData);

  return 0;
}