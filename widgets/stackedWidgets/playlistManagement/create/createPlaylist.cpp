#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>

#include <QPixmap>

#include "cppFunctions/extractSongArt/extractSongArt.h"
#include "widgets/stackedWidgets/playlistManagement/create/createPlaylist.h"
#include "cppFunctions/checkFileExists/checkFileExists.h"
#include "colors/colors.h"

#include <vector>
#include <map>
#include <string>
#include <iostream>

using namespace std;

createPlaylist::createPlaylist() : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  // Scrollable Area
  QScrollArea* scrollableAreaWidget = new QScrollArea();
  QWidget* scrollableWidget = new QWidget();
  scrollableLayout = new QVBoxLayout(scrollableWidget);
  scrollableLayout->setContentsMargins(0,0,0,0);
  scrollableLayout->setAlignment(Qt::AlignTop);

  scrollableAreaWidget->setWidgetResizable(true);
  scrollableAreaWidget->setWidget(scrollableWidget);

  // Add widgets to top level
  topLayout->addWidget(scrollableAreaWidget);
}

void createPlaylist::searchSongs() {
  cout << "searching songs" << endl;

  sqlite3WrapperObject.execute("SELECT * FROM songs");
  
  vector<song> songDataVector;
  for (map<string, string> songDataMap : sqlite3WrapperObject.vectorMap) {
    if (checkFileExists(songDataMap.at("fileLocation"))) {
      song songDataItem = song(stoi(songDataMap.at("id")), songDataMap.at("songName"), songDataMap.at("artistName"), songDataMap.at("albumName"), songDataMap.at("fileLocation"));
      songDataVector.push_back(songDataItem);
    }
  }

  songVector = songDataVector;
}

void createPlaylist::writeWidgets() {
  for (song songDataItem : songVector) {
    songItem* songWidget = new songItem(songDataItem, this);
    scrollableLayout->addWidget(songWidget);
  }
}

void createPlaylist::showEvent(QShowEvent* event) {
  searchSongs();
  writeWidgets();
}

songItem::songItem(song songData, QWidget* parent) : QWidget(parent) {
  QVBoxLayout* mainLayout = new QVBoxLayout(this);
  
  QWidget* topWidget = new QWidget();
  int height = 200;
  topWidget->setFixedHeight(height);
  topWidget->setStyleSheet(QString::fromStdString(format(R"(
    background-color: {};
    border-radius: 15px;  
  )", colors::color4)));
  
  QHBoxLayout* topLayout = new QHBoxLayout(topWidget);
  topLayout->setContentsMargins(20,20,20,20);

  // Album Image
  QLabel* albumImage = new QLabel();
  QPixmap albumImagePixmap = extractArt(songData.fileLocation, 20);
  albumImagePixmap = albumImagePixmap.scaled(height-40,height-40,Qt::KeepAspectRatio,Qt::SmoothTransformation);
  albumImage->setPixmap(albumImagePixmap);
  
  // Add widgets to the topLayout
  topLayout->addWidget(albumImage);

  mainLayout->addWidget(topWidget);
}