#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QShowEvent>
#include <QScrollArea>

#include <vector>
#include <iostream>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagement.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/songItem.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

#include "cppFunctions/mergeSort/sortVect.h"

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"

musicManagement::musicManagement() : QWidget() {
  shownSongWidgets; // std::vector<QWidget*>
  
  topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  QScrollArea* scrollableArea = new QScrollArea();

  QWidget* scrollableAreaWidget = new QWidget();
  scrollableAreaLayout = new QVBoxLayout(scrollableAreaWidget);

  scrollableAreaLayout->setAlignment(Qt::AlignTop);

  scrollableArea->setWidgetResizable(true);
  scrollableArea->setWidget(scrollableAreaWidget);

  topLayout->addWidget(scrollableArea);

  // Widgets are added to scrollableArea in findSongs()
}

void musicManagement::findSongs() {
  qDebug() << "Finding Songs";
  
  pullMusicFiles musicFunctions;
  std::vector<song> songs = musicFunctions.findSongs();
  std::cout << "found unsorted songs" << std::endl;

  sortVector sorter(songs, "songName");
  std::vector<song> sortedSongVector = sorter.start();
  std::cout << "sorted found songs" << std::endl;

  for (song& songItem : sortedSongVector) { // Each songs data is stored in a map
    configurableSongItem* configurableSongWidget = new configurableSongItem(songItem, 100, shownSongWidgets.size());
    scrollableAreaLayout->addWidget(configurableSongWidget);
    shownSongWidgets.push_back(configurableSongWidget);
  }
}

void musicManagement::clearWidgets() {
  for (configurableSongItem* song : shownSongWidgets) {
    song->deleteLater();
  }
}

void musicManagement::showEvent(QShowEvent* event) {
  clearWidgets();
  findSongs();
}