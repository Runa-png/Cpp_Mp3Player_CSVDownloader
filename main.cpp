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

  std::cout << "Window Created" << std::endl;

  QLoggingCategory::setFilterRules(
    "qt.qpa.wayland.textinput=false"
  );

  window.setCentralWidget(new mainWindow());

  std::cout << "central widget set" << std::endl;

  window.show();

  std::cout << "Window shown" << std::endl;

  return app.exec();
}

bool initialise() {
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

  // SQLite3WrapperObject
  sqlite3wrapper sqlite3WrapperObject = sqlite3wrapper("appData/database.db");

  // Create the table songs
  sqlite3WrapperObject.execute("CREATE TABLE IF NOT EXISTS songs (id INTEGER PRIMARY KEY AUTOINCREMENT, songName TEXT, artistName TEXT, albumName TEXT, fileLocation TEXT UNIQUE)");

  // Delete database entries that do not have an actual file
  sqlite3WrapperObject.execute("SELECT fileLocation FROM songs");
  for (map<string, string> mapObj : sqlite3WrapperObject.vectorMap) {
    cout << mapObj.at("fileLocation") << endl;
  }

  return true;
}