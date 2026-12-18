#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QLineEdit>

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

  // Other controls
  QWidget* otherControlWidget = new QWidget();
  
  QHBoxLayout* playlistControlsLayout = new QHBoxLayout();
  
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

    connect(songWidget, &songItem::ADDSONGTOPLAYLIST, this, [this](song songData, string option){changePlaylist(songData, option);});

    scrollableLayout->addWidget(songWidget);
    displayedWidgets.push_back(songWidget);
  }
}

void createPlaylist::changePlaylist(song songItem, string option) {
  cout << songItem.id << " : " << option << endl;

  if (option == "add") {
    playlist[songItem.id] = songItem;
  } else {
    playlist.erase(songItem.id);
  }
}

void createPlaylist::showEvent(QShowEvent* event) {
  searchSongs();
  writeWidgets();
}

songItem::songItem(song songData, QWidget* parent) : QWidget(parent) {
  QVBoxLayout* mainLayout = new QVBoxLayout(this);
  
  QWidget* topWidget = new QWidget();
  int height = 100;
  topWidget->setFixedHeight(height);
  topWidget->setStyleSheet(QString::fromStdString(format(R"(
    background-color: {};
    border-radius: 15px;  
  )", colors::color4)));
  
  QHBoxLayout* topLayout = new QHBoxLayout(topWidget);

  // Album Image
  QLabel* albumImage = new QLabel();
  QPixmap albumImagePixmap = extractArt(songData.fileLocation, 20);
  albumImagePixmap = albumImagePixmap.scaled(height-20,height-20,Qt::KeepAspectRatio,Qt::SmoothTransformation);
  albumImage->setPixmap(albumImagePixmap);

  // Song Details
  QWidget* songDetailsWidget = new QWidget();
  QVBoxLayout* songDetailsLayout = new QVBoxLayout(songDetailsWidget);
  songDetailsLayout->setContentsMargins(0,0,0,0);

  QLabel* songNameLabel = new QLabel(QString::fromStdString(songData.songName));
  songNameLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 17px;
    font-weight: 700;
  )", colors::text1)));
  
  QLabel* songArtistLabel = new QLabel(QString::fromStdString(songData.artistName));
  songArtistLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 13px;
    font-weight: 700;
  )", colors::text2)));
  
  QLabel* songAlbumLabel = new QLabel(QString::fromStdString(songData.albumName));
  songAlbumLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 10px;
    font-weight: 700;
  )", colors::text3)));

  songDetailsLayout->addWidget(songNameLabel);
  songDetailsLayout->addWidget(songArtistLabel);
  songDetailsLayout->addWidget(songAlbumLabel);

  // Add song to playlist widget
  playlistAddButton = new QPushButton("Add");
  playlistAddButton->setFixedSize(height-20, height-20);
  playlistAddButton->setCursor(Qt::PointingHandCursor);
  playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 17px;
    font-weight: 600;

    background-color: {};
    border-radius: 15px;
  )", colors::text1, colors::color5)));

  connect(playlistAddButton, &QPushButton::clicked, this, [this, songData](){ playlistButtonPressed(songData); });
  
  // Add widgets to the topLayout
  topLayout->addWidget(albumImage);
  topLayout->addWidget(songDetailsWidget, 1);
  topLayout->addWidget(playlistAddButton);

  mainLayout->addWidget(topWidget);
}

void songItem::playlistButtonPressed(song songItem) {
  if (addedToPlaylist) { // Remove the song from the playlist    
    playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 17px;
      font-weight: 600;

      background-color: {};
      border-radius: 15px;
    )", colors::text1, colors::color5)));

    playlistAddButton->setText("Add");

    emit ADDSONGTOPLAYLIST(songItem, "remove");
  } else { // Add the song to the playlist
    playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 13px;
      font-weight: 600;

      background-color: {};
      border-radius: 15px;
    )", colors::badText, colors::color5)));

    playlistAddButton->setText("Remove \n From \n Playlist");

    emit ADDSONGTOPLAYLIST(songItem, "add");
  }

  addedToPlaylist = (!addedToPlaylist);
}