#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include <map>
#include <string>
#include <QPixmap>

#include <iostream>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"
#include "colors/colors.h"
#include "cppFunctions/extractSongArt/extractSongArt.h"

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

configurableSongItem::configurableSongItem(song songData, int height, int index) : QWidget() {  
  this->setStyleSheet(QString::fromStdString(std::format(R"(background-color: {}; border-radius:15px;)", colors::color2)));
  this->setFixedHeight(height);
  
  QHBoxLayout* topLayout = new QHBoxLayout(this);

  // Album Image
  QWidget* albumImageContainerWidget = new QWidget();
  QVBoxLayout* albumImageContainerLayout = new QVBoxLayout(albumImageContainerWidget);
  albumImageContainerLayout->setContentsMargins(0,0,0,0);
  albumImageContainerWidget->setFixedSize(80,80);

  QPixmap albumImage = extractArt("appData/music/" + songData.songDataVector.at("fileLocation"), 30);
  albumImage = albumImage.scaled(80,80,Qt::KeepAspectRatio,Qt::SmoothTransformation);

  QLabel* albumImageLabel = new QLabel();
  albumImageLabel->setPixmap(albumImage);

  albumImageContainerLayout->addWidget(albumImageLabel);
  topLayout->addWidget(albumImageContainerWidget);
  
  // Song Data
  QWidget* songDataWidget = new QWidget();
  songDataWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred); // Crush the contents when window is too small
  QVBoxLayout* songDataLayout = new QVBoxLayout(songDataWidget);
  songDataLayout->setContentsMargins(0,0,0,0);

  QLabel* songNameLabel = new QLabel(QString::fromStdString(songData.songDataVector.at("songName")));
  songNameLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:15px; font-weight:800;)", colors::text1)));

  QLabel* songArtistLabel = new QLabel(QString::fromStdString(songData.songDataVector.at("artistName")));
  songArtistLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:13px; font-weight:700;)", colors::text2)));

  QLabel* songAlbumLabel = new QLabel(QString::fromStdString(songData.songDataVector.at("albumName")));
  songAlbumLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:10px; font-weight:600;)", colors::text3)));

  songDataLayout->addWidget(songNameLabel);
  songDataLayout->addWidget(songArtistLabel);
  songDataLayout->addWidget(songAlbumLabel);
  
  topLayout->addWidget(songDataWidget);
}