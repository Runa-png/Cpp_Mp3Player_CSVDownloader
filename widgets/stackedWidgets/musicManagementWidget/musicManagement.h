#include <QWidget>
#include <QShowEvent>
#include <QVBoxLayout>
#include <QScrollArea>

#include <vector>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"

class musicManagement : public QWidget {
  public:
    musicManagement();
    QVBoxLayout* topLayout;
    QVBoxLayout* scrollableAreaLayout;
    std::vector<configurableSongItem*> shownSongWidgets;
  private:
    void findSongs();
    void clearWidgets();
    
  protected:
    void showEvent(QShowEvent* event);
};