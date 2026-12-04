#include <QApplication>
#include <QMainWindow>
#include <QLabel>
#include <QVBoxLayout>

#include <sqlite3.h>
#include <iostream>
#include <filesystem>

#include "widgets/mainWindow.h"
#include <QLoggingCategory> // Stop those annoying warnings

#include "main.h"
#include "cppFunctions/checkFileExists/checkFileExists.h"

int main(int argc, char *argv[]) {
  bool successfulInit = initialise();
  if (!successfulInit) {
    return 1;
  }
  
  // QApplication app(argc, argv);
  // QMainWindow window;

  // QLoggingCategory::setFilterRules(
  //   "qt.qpa.wayland.textinput=false"
  // );

  // window.setCentralWidget(new mainWindow());

  // window.show();

  // return app.exec();
}

bool initialise() {
  sqlite3* db;

  // appData folder
  if (!std::filesystem::exists("appData")) {
    std::cout << "Creating folder appData" << std::endl;
    std::filesystem::create_directory("appData");
  }

  // music folder
  if (!std::filesystem::exists("appData/music")) {
    std::cout << "Creating folder music" << std::endl;
    std::filesystem::create_directory("appData/music");
  }

  // Open the database
  if (sqlite3_open("appData/database.db", &db) != SQLITE_OK) {
    qWarning() << "Database error:" << sqlite3_errmsg(db);
    sqlite3_close(db);
    return false;
  }

  // songs table
  const char* createTableSongsQuery = "CREATE TABLE IF NOT EXISTS songs (id INTEGER PRIMARY KEY AUTOINCREMENT, songName TEXT, artistName TEXT, albumName TEXT, fileLocation TEXT UNIQUE)";
  sqlite3_exec(db, createTableSongsQuery, nullptr, nullptr, nullptr);

  // Validate songs in the table exist
  std::vector<std::string> invalidSongLocationsVector;
  const char* selectAllSongsQuery = "SELECT * FROM songs";
  sqlite3_exec(db, selectAllSongsQuery, deleteSongsThatDontExist, &invalidSongLocationsVector, nullptr);

  const char* fileDeleteQuery = "DELETE FROM songs WHERE fileLocation = ?";
  for (std::string fileLocation : invalidSongLocationsVector) {
    sqlite3_stmt* stmt = nullptr;
    
    if (sqlite3_prepare_v2(db, fileDeleteQuery, -1, &stmt, nullptr) == SQLITE_OK) {
      sqlite3_bind_text(stmt, 1, fileLocation.c_str(), -1, SQLITE_TRANSIENT);

      if (sqlite3_step(stmt) != SQLITE_DONE) {
        int result = sqlite3_step(stmt);

      if (result != SQLITE_DONE) {
        std::cerr << "SQLite result: " << result << std::endl;
        std::cerr << "SQLite error: " << sqlite3_errmsg(db) << std::endl;
        std::cerr << "Extended error: " << sqlite3_extended_errcode(db) << std::endl;
      }
      }
      
      sqlite3_reset(stmt);
      sqlite3_clear_bindings(stmt);
      sqlite3_finalize(stmt);
    };
  }

  std::cout << "Database opened" << std::endl;
  sqlite3_close(db);
  return true;
}

int deleteSongsThatDontExist(void* data, int argc, char** argv, char** columnNames) {
  std::map<std::string,std::string> songData;

  auto* invalidSongLocations = static_cast<std::vector<std::string>*>(data);
  
  for (int i = 0; i < argc; i++) {
    songData[columnNames[i]] = argv[i] ? argv[i] : "NULL";
  }

  for (auto& [key, value] : songData) {
    songData[key] = value;
  }

  if (not checkFileIsMp3(songData.at("fileLocation"))) {
    invalidSongLocations->push_back(songData.at("fileLocation"));
  }

  return 0;
}