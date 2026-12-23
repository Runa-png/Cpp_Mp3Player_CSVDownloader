#pragma once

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
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/songWindow.h"

class musicManagement : public QWidget {
  public:
    musicManagement();

    std::vector<song> sortUnsortedVector(std::vector<song>);
    std::string convertUserFriendlySortOptionToKey();
    void findMostAccurateSongs();
    void writeSongsToGui(std::vector<song>);
    void deleteSongWidgetByLocation(std::string);
    
    QScrollArea* scrollableArea;
    QVBoxLayout* topLayout;
    QVBoxLayout* scrollableAreaLayout;
    std::vector<configurableSongItem*> shownSongWidgets;
    QComboBox* filterOptions;
    QLineEdit* searchFilter;
    std::vector<song> songs;

    calculateStringDistance stringDistanceCalculator;
    songSettingsWindow songSettingsWindowItem;
  private:
    void findSongs();
    void clearWidgets();
    
  protected:
    void showEvent(QShowEvent* event);
};

using AccuracyKeyPointer = std::variant<const int*, const std::string*>;
struct songAccuracy {
  int accuracy;
  song songItem;

  std::unordered_map<std::string, AccuracyKeyPointer> getKeyMap() const {
    return {
      {"accuracy", &accuracy},
    };
  };
};