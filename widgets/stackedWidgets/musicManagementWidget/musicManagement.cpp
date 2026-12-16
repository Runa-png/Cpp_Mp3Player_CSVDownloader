#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QShowEvent>
#include <QScrollArea>
#include <QComboBox>
#include <QScrollBar>
#include <QLineEdit>

#include <cstddef>
#include <vector>
#include <iostream>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagement.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

#include "cppFunctions/mergeSort/sortVect.h"

#include "colors/colors.h"

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/songWindow.h"

musicManagement::musicManagement() : QWidget(), songSettingsWindowItem(this) {
  shownSongWidgets; // std::vector<QWidget*>
  
  topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);
  
  QWidget* filterOptionsWidget = new QWidget();
  filterOptionsWidget->setFixedHeight(50);
  QHBoxLayout* filterOptionsLayout = new QHBoxLayout(filterOptionsWidget);

  searchFilter = new QLineEdit();
  filterOptionsLayout->addWidget(searchFilter);
  connect(searchFilter, &QLineEdit::editingFinished, this, [this]() { this->findMostAccurateSongs(); } );
  
  filterOptions = new QComboBox();
  filterOptions->setStyleSheet(QString::fromStdString(std::format(R"(
    QComboBox {{
      color: {};
      background-color: {};
      font-size 15px;
      font-weight: 600;
    }}

    QComboBox QAbstractItemView {{
      color: {};
      background-color: {};
      font-size: 15px;
      font-weight: 600;

      selection-background-color: {};
    }}
  )", colors::text1, colors::color2, colors::text1, colors::color2, colors::color1)));
  filterOptions->addItem("ID");
  filterOptions->addItem("Song Name");
  filterOptions->addItem("Artist Name");
  filterOptions->addItem("Album Name");
  filterOptionsLayout->addWidget(filterOptions);
  filterOptions->setCurrentIndex(1);
  connect(filterOptions, &QComboBox::currentTextChanged, this, [this]() { this->findSongs(); } );

  scrollableArea = new QScrollArea();
  QWidget* scrollableAreaWidget = new QWidget();
  scrollableAreaLayout = new QVBoxLayout(scrollableAreaWidget);

  scrollableAreaLayout->setAlignment(Qt::AlignTop);

  scrollableArea->setWidgetResizable(true);
  scrollableArea->setWidget(scrollableAreaWidget);

  topLayout->addWidget(filterOptionsWidget);
  topLayout->addWidget(scrollableArea);
  // Widgets are added to scrollableArea in findSongs()


  // Required classes
  calculateStringDistance stringDistanceCalculator = calculateStringDistance();

  // Connections
  connect(&songSettingsWindowItem, &songSettingsWindow::SONGDELETED, this, [this](string songLocation){deleteSongWidgetByLocation(songLocation);});
}

void musicManagement::findMostAccurateSongs() {
  std::string searchedSong = searchFilter->text().toStdString();

  std::map<std::string, std::string> keyMap = {{"ID", "id"}, {"Song Name", "songName"}, {"Artist Name", "artistName"}, {"Album Name", "albumName"}};
  std::string key = keyMap.at(filterOptions->currentText().toStdString());

  std::string selectedKeyValue;
  
  std::vector<songAccuracy> songAccuracyItemVector;
  for (song& songItem : songs) {
    auto& selectedKeyMapAlt = songItem.getKeyMap().at(key);

    if (holds_alternative<const int*>(selectedKeyMapAlt)) {
      selectedKeyValue = to_string(*get<const int*>(selectedKeyMapAlt));
    } else {
      selectedKeyValue = *get<const string*>(selectedKeyMapAlt);
    }
    
    // std::cout << selectedKeyValue << " : " << searchedSong << std::endl;

    for (auto& x : searchedSong) { // Convert searchedSong to a lowercase string
      x = tolower(x);
    }

    for (auto& x : selectedKeyValue) { // Convert selectedKeyValue to a lowercase string
      x = tolower(x);
    }
    
    int stringAccuracy = stringDistanceCalculator.partial_comparison(searchedSong, selectedKeyValue);
    std::cout << selectedKeyValue << " : " << stringAccuracy << std::endl;

    songAccuracy songAccuracyItem = songAccuracy(stringAccuracy, songItem);
    songAccuracyItemVector.push_back(songAccuracyItem);
  }
  std::cout << songAccuracyItemVector.size() << std::endl;

  sortVector sorterItem = sortVector(songAccuracyItemVector, "accuracy");
  std::vector<songAccuracy> sortedAccuracy = sorterItem.start();

  // Convert the songAccuracy back into an iterable for GUI
  std::vector<song> songVector;
  for (songAccuracy songAccuracyItem : sortedAccuracy) {
    songVector.push_back(songAccuracyItem.songItem);
  }

  writeSongsToGui(songVector);
}

void musicManagement::findSongs() {
  qDebug() << "Finding Songs";
  
  
  pullMusicFiles musicFunctions;
  songs = musicFunctions.findSongs();
  std::cout << "found unsorted songs" << std::endl;

  std::vector<song> sortedSongs = sortUnsortedVector(songs);

  writeSongsToGui(sortedSongs);
}

void musicManagement::writeSongsToGui(std::vector<song> songVector) {
  clearWidgets();

  for (song& songItem : songVector) { // Each songs data is stored in a map
    configurableSongItem* configurableSongWidget = new configurableSongItem(songItem, 100, shownSongWidgets.size());

    connect(configurableSongWidget, &configurableSongItem::showOptions, this, 
      [this](song selectedSong) {std::cout << "Received data: " << selectedSong.songName << std::endl; songSettingsWindowItem.changeData(selectedSong);});

    scrollableAreaLayout->addWidget(configurableSongWidget);
    shownSongWidgets.push_back(configurableSongWidget);
  }
}

std::vector<song> musicManagement::sortUnsortedVector(std::vector<song> unsortedVector) {
  std::string key = convertUserFriendlySortOptionToKey();

  sortVector sorterItem = sortVector(unsortedVector, key);
  std::vector<song> sortedVector = sorterItem.start();
  
  return sortedVector;
}

std::string musicManagement::convertUserFriendlySortOptionToKey() {
  std::map<std::string, std::string> keyMap = {{"ID", "id"}, {"Song Name", "songName"}, {"Artist Name", "artistName"}, {"Album Name", "albumName"}};

  std::string dropdownOption = filterOptions->currentText().toStdString();

  return keyMap.at(dropdownOption);
}

void musicManagement::clearWidgets() {
  for (configurableSongItem* song : shownSongWidgets) {
    song->deleteLater();
  }
  shownSongWidgets.clear();
  scrollableArea->verticalScrollBar()->setValue(0);
}

void musicManagement::showEvent(QShowEvent* event) {
  clearWidgets();
  findSongs();
}

void musicManagement::deleteSongWidgetByLocation(string fileLocation) {
  cout << fileLocation << endl;

  for (size_t vectorIndex = 0 ; vectorIndex < shownSongWidgets.size() ; vectorIndex++) {
    if (shownSongWidgets.at(vectorIndex)->globalSongData.fileLocation == fileLocation) {
      shownSongWidgets.at(vectorIndex)->deleteLater();
      shownSongWidgets.erase(shownSongWidgets.begin() + vectorIndex);
    }
  }
}