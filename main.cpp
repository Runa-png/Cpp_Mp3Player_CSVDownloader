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
#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.h"

int main(int argc, char *argv[]) {
  bool successfulInit = initialise();
  if (!successfulInit) {
    return 1;
  }
  
  QApplication app(argc, argv);
  QMainWindow window;

  QLoggingCategory::setFilterRules(
    "qt.qpa.wayland.textinput=false"
  );

  window.setCentralWidget(new mainWindow());

  window.show();

  return app.exec();
}

bool initialise() {
  // appData folder
  if (!std::filesystem::exists("appData")) {
    std::filesystem::create_directory("appData");
  }

  // music folder
  if (!std::filesystem::exists("appData/music")) {
    std::filesystem::create_directory("appData/music");
  }

  // SQLite3WrapperObject
  sqlite3wrapper sqlite3WrapperObject = sqlite3wrapper("appData/database.db");

  // Create the table songs
  sqlite3WrapperObject.execute("CREATE TABLE IF NOT EXISTS songs (id INTEGER PRIMARY KEY AUTOINCREMENT, songName TEXT, artistName TEXT, albumName TEXT, fileLocation TEXT UNIQUE)");

  // Create table that shows what the playlists indexes are
  sqlite3WrapperObject.execute("CREATE TABLE IF NOT EXISTS playlistIDs (id INTEGER PRIMARY KEY AUTOINCREMENT, playlistName UNIQUE, albumImage TEXT)");

  // Create the playlist table
  sqlite3WrapperObject.execute("CREATE TABLE IF NOT EXISTS playlists (id INTEGER PRIMARY KEY AUTOINCREMENT, playlist INTEGER, fileLocation TEXT, FOREIGN KEY (fileLocation) REFERENCES songs(fileLocation))");

  // Delete database entries that do not have an actual file
  // sqlite3WrapperObject.execute("SELECT fileLocation FROM songs");
  // for (map<string, string> mapObj : sqlite3WrapperObject.vectorMap) {
  //   cout << mapObj.at("fileLocation") << endl;
  // }

  return true;
}