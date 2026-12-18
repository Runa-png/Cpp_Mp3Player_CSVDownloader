#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>

#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.h"

#include <string>
#include <vector>
#include <map>

// For song class
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

class songItem; // forward declaration
class createPlaylist : public QWidget {
  public:
    createPlaylist();
    void searchSongs();
    void writeWidgets();
    void changePlaylist(song, std::string);

    // Scrollable layout
    QVBoxLayout* scrollableLayout;

    // Sqlite3Wrapper
    sqlite3wrapper sqlite3WrapperObject{"appData/database.db"};

    // Store song items in a vector
    std::vector<song> songVector;

    // Store the widgets actually displayed
    std::vector<songItem*> displayedWidgets;

    // The songs actually selected to be added to the playlist
    std::map<int, song> playlist;

  protected:
    void showEvent(QShowEvent* event);
};

class songItem : public QWidget {
  Q_OBJECT

  public:
    explicit songItem(song, QWidget* parent = nullptr);
    void playlistButtonPressed(song);

    // Song added to playlist status
    bool addedToPlaylist = false;

    // The add button so i can change the text
    QPushButton* playlistAddButton;

  signals:
    void ADDSONGTOPLAYLIST(song, std::string);
};