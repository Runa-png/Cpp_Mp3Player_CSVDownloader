#pragma once

#include <QWidget>
#include <QShowEvent>

#include "widgets/mainWindowWidgets/middleWidget/left/middleLeftWidget.h"
#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.h"

#include <map>
#include <vector>
#include <string>

struct playlist {
  std::string playlistName;
  int playlistID;
  std::string albumImage;
};

class middleLeftWidget : public QWidget {
  public:
    middleLeftWidget();
    void reload();
    std::vector<playlist> fetchPlaylists();
    std::vector<playlist> findMissingOrAddedPlaylists(std::vector<playlist>);

    // Sqlite wrapper
    sqlite3wrapper sqlite3wrapperObject = sqlite3wrapper("appData/database.db");

    // Shown playlists
    std::vector<int> playlistIDVector;

  protected:
    void showEvent(QShowEvent*);
};

bool checkIfIntegerInVector(int, std::vector<int>);