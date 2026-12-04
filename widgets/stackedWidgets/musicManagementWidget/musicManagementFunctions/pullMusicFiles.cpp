#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

#include <sqlite3.h>
#include <iostream>
#include <map>
#include <string>

std::vector<song> pullMusicFiles::findSongs() {
  std::cout << "Searching for music files" << std::endl;

  sqlite3* db;

  // Open the database
  if (sqlite3_open("appData/database.db", &db) != SQLITE_OK) {
    sqlite3_close(db);
  } else { 

  // Pull all data out of the songs table
  const char* query = "SELECT * FROM songs";
  sqlite3_exec(db, query, pullMusicFiles::callBack, this, nullptr);

  return songVector;
  }
}

int pullMusicFiles::callBack(void* data, int argc, char** argv, char** columnNames) {
  std::map<std::string,std::string> songData;

  pullMusicFiles* parent = static_cast<pullMusicFiles*>(data); // Effectively a parent, sqlite requires static functions
  
  for (int i = 0; i < argc; i++) {
    songData[columnNames[i]] = argv[i] ? argv[i] : "NULL";
  }

  parent->songVector.push_back({std::stoi(songData.at("id")), {{"songName", songData.at("songName")}, {"artistName", songData.at("artistName")}, {"albumName", songData.at("albumName")}, {"fileLocation", songData.at("fileLocation")}}});
  return 0;
}