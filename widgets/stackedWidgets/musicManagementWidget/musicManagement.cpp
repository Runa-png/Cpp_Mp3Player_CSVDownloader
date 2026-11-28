#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QShowEvent>
#include <QScrollArea>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagement.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/songItem.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"

musicManagement::musicManagement() : QWidget() {
  topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  QScrollArea* scrollableArea = new QScrollArea();

  QWidget* scrollableAreaWidget = new QWidget();
  scrollableAreaLayout = new QVBoxLayout(scrollableAreaWidget);

  scrollableArea->setWidgetResizable(true);
  scrollableArea->setWidget(scrollableAreaWidget);

  topLayout->addWidget(scrollableArea);

  // Widgets are added to scrollableArea in findSongs()
}

void musicManagement::findSongs() {
  qDebug() << "Finding Songs";
  
  pullMusicFiles musicFunctions;
  std::vector<std::map<std::string, std::string>> songs = musicFunctions.findSongs();

  for (std::map<std::string, std::string>& song : songs) { // Each songs data is stored in a map
    scrollableAreaLayout->addWidget(new configurableSongItem(song, 100));
  }
}

void musicManagement::showEvent(QShowEvent* event) {
  findSongs();
}