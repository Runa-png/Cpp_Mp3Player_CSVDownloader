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

configurableSongItem::configurableSongItem(std::map<std::string,std::string> songData, int height, int index) : QWidget() {
  qDebug() << songData;
  
  this->setStyleSheet(QString::fromStdString(std::format(R"(background-color: {}; border-radius:15px;)", colors::color2)));
  this->setFixedHeight(height);
  
  QHBoxLayout* topLayout = new QHBoxLayout(this);

  // Album Image
  QWidget* albumImageContainerWidget = new QWidget();
  QVBoxLayout* albumImageContainerLayout = new QVBoxLayout(albumImageContainerWidget);
  albumImageContainerLayout->setContentsMargins(0,0,0,0);
  albumImageContainerWidget->setFixedSize(80,80);

  QPixmap albumImage = extractArt("appData/music/" + songData.at("fileLocation"), 30);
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

  QLabel* songNameLabel = new QLabel(QString::fromStdString(songData.at("songName")));
  songNameLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:15px; font-weight:800;)", colors::text1)));

  QLabel* songArtistLabel = new QLabel(QString::fromStdString(songData.at("artistName")));
  songArtistLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:13px; font-weight:700;)", colors::text2)));

  QLabel* songAlbumLabel = new QLabel(QString::fromStdString(songData.at("albumName")));
  songAlbumLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:10px; font-weight:600;)", colors::text3)));

  songDataLayout->addWidget(songNameLabel);
  songDataLayout->addWidget(songArtistLabel);
  songDataLayout->addWidget(songAlbumLabel);
  
  topLayout->addWidget(songDataWidget);
}