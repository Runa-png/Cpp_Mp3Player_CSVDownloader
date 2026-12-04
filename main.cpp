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
    return 0;
  }

  // Query goes here (stmt means statement)
  sqlite3_stmt* statement = nullptr;

  // Prepare the query for creating the table
  const char* createTableSongsQuery = "CREATE TABLE IF NOT EXISTS songs (id INTEGER PRIMARY KEY AUTOINCREMENT, songName TEXT, artistName TEXT, albumName TEXT, fileLocation TEXT UNIQUE)";
  int createTableResponseCode = sqlite3_prepare_v2(db, createTableSongsQuery, -1, &statement, nullptr);

  int createSongsTableStepResult = sqlite3_step(statement);

  if (createSongsTableStepResult == SQLITE_DONE) {
    std::cout << "Successfully created table songs" << std::endl;
  } else {
    std::cout << "An error happened trying to make the table" << std::endl;
    return 0;
  }
  sqlite3_finalize(statement);

  // Delete database entries that do not have an actual file
  
  // Pull data out of the database, append missing files to a vector
  const char* pullDataQuery = "SELECT fileLocation FROM songs";
  int pullDataPreparation = sqlite3_prepare_v2(db, pullDataQuery, -1, &statement, nullptr);

  std::vector<std::string> entriesToRemove;

  while (sqlite3_step(statement) == SQLITE_ROW) { // Row is able to be read
    const unsigned char* fileLocationUns = sqlite3_column_text(statement, 0);
    std::string fileLocation = fileLocationUns ? reinterpret_cast<const char*>(fileLocationUns) : "";

    if (!fileLocation.empty()) {
      if (!checkFileIsMp3("appData/music/" + fileLocation)) {
        entriesToRemove.push_back(fileLocation);
      }
    }
  }

  // Delete songs that don't have a file
  const char* songDeleteQuery = "DELETE FROM songs WHERE fileLocation = ?";
  int songDeletePrepare = sqlite3_prepare_v2(db, songDeleteQuery, -1, &statement, nullptr);

  for (std::string fileLocationItem : entriesToRemove) {
    sqlite3_bind_text(statement, 1, fileLocationItem.c_str(), -1, SQLITE_TRANSIENT);

    int insertSongIntoTableStep = sqlite3_step(statement);
    if (insertSongIntoTableStep == SQLITE_DONE) {
      std::cout << "SUCCESS: Removed corrupted entry!" << std::endl << " ; " << fileLocationItem;
    } else {
      std::cout << "FATAL: FAILED TO REMOVE CORRUPTED ENTRY" << std::endl;
    }

    // Clear the bindings that were passed at the start of the loop
    sqlite3_reset(statement);
    sqlite3_clear_bindings(statement);
  }

  std::cout <<  "Entries to delete: " << entriesToRemove.size() << std::endl;

  std::cout << "Database opened" << std::endl;
  sqlite3_close(db);
  return true;
}