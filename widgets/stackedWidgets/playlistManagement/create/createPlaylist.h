#include <QWidget>
#include <QVBoxLayout>

#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.h"

#include <vector>

// For song class
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

class songItem; // forward declaration
class createPlaylist : public QWidget {
  public:
    createPlaylist();
    void searchSongs();
    void writeWidgets();

    // Scrollable layout
    QVBoxLayout* scrollableLayout;

    // Sqlite3Wrapper
    sqlite3wrapper sqlite3WrapperObject{"appData/database.db"};

    // Store song items in a vector
    std::vector<song> songVector;

    // Store the widgets actually displayed
    std::vector<songItem*> displayedWidgets;

  protected:
    void showEvent(QShowEvent* event);
};

class songItem : public QWidget {
  Q_OBJECT

  public:
    explicit songItem(song, QWidget* parent = nullptr);
};