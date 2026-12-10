#include <QWidget>
#include <QShowEvent>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QComboBox>
#include <QScrollArea>

#include <string>
#include <vector>

#include "cppFunctions/calculateStringComparisonDistance/calculateStringDistance.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"

class musicManagement : public QWidget {
  public:
    musicManagement();

    std::vector<song> sortUnsortedVector(std::vector<song>);
    std::string convertUserFriendlySortOptionToKey();
    void findMostAccurateSongs();
    
    QScrollArea* scrollableArea;
    QVBoxLayout* topLayout;
    QVBoxLayout* scrollableAreaLayout;
    std::vector<configurableSongItem*> shownSongWidgets;
    QComboBox* filterOptions;
    QLineEdit* searchFilter;
    std::vector<song> songs;

    calculateStringDistance stringDistanceCalculator;
  private:
    void findSongs();
    void clearWidgets();
    
  protected:
    void showEvent(QShowEvent* event);
};