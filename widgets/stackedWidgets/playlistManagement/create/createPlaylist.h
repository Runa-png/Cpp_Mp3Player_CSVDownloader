#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>

#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.h"

#include <string>
#include <vector>
#include <unordered_map>

// For song class
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

struct playlistEntry;
class songItem; // forward declaration
class createPlaylist : public QWidget {
  Q_OBJECT
  
  public:
    createPlaylist();
    void searchSongs();
    void writeWidgets();
    void changePlaylist(song, std::string);
    void dropDownChanged();
    void deleteWidgets();
    std::string convertKey(std::string);
    void affectAllButtonPressed(bool);
    void createPlaylistButtonPressed();

    // Dropdown
    QComboBox* playlistFilterOptions;

    // Scrollable layout
    QVBoxLayout* scrollableLayout;

    // Playlist Name Input
    QLineEdit* playlistNameInput;

    // Sqlite3Wrapper
    sqlite3wrapper sqlite3WrapperObject{"appData/database.db"};

    // Store song items in a vector
    std::vector<song> songVector;

    // Store the widgets actually displayed
    std::vector<songItem*> displayedWidgets;

    // The songs actually selected to be added to the playlist
    std::vector<playlistEntry> playlist;

  signals:
    void PLAYLISTCREATED();

  protected:
    void showEvent(QShowEvent* event);
};

struct playlistEntry {
  int id;
  song songData;
};

class songItem : public QWidget {
  Q_OBJECT

  public:
    explicit songItem(song, QWidget* parent = nullptr);
    void playlistButtonPressed(song);
    void guaranteedOptionPress(bool);

    // Song added to playlist status
    bool addedToPlaylist = false;

    // The add button so i can change the text
    QPushButton* playlistAddButton;

    // Global song class variable
    song songClassObject;

  signals:
    void ADDSONGTOPLAYLIST(song, std::string);
};