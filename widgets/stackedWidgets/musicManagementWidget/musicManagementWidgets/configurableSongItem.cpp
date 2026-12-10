#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

#include <map>
#include <string>
#include <QPixmap>

#include <iostream>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"
#include "colors/colors.h"
#include "cppFunctions/extractSongArt/extractSongArt.h"

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

configurableSongItem::configurableSongItem(song songData, int height, int index) : QWidget() {  
  globalSongData = songData;
  
  this->setStyleSheet(QString::fromStdString(std::format(R"(background-color: {}; border-radius:15px;)", colors::color2)));
  this->setFixedHeight(height);
  
  QVBoxLayout* thisLayout = new QVBoxLayout(this);
  thisLayout->setContentsMargins(0,0,0,0);

  QWidget* topWidget = new QWidget();
  QHBoxLayout* topLayout = new QHBoxLayout(topWidget);

  // Album Image
  QWidget* albumImageContainerWidget = new QWidget();
  QVBoxLayout* albumImageContainerLayout = new QVBoxLayout(albumImageContainerWidget);
  albumImageContainerLayout->setContentsMargins(0,0,0,0);
  albumImageContainerWidget->setFixedSize(height-20,height-20);

  QPixmap albumImage = extractArt("appData/music/" + songData.fileLocation, 30);
  albumImage = albumImage.scaled(height-20,height-20,Qt::KeepAspectRatio,Qt::SmoothTransformation);

  QLabel* albumImageLabel = new QLabel();
  albumImageLabel->setPixmap(albumImage);

  albumImageContainerLayout->addWidget(albumImageLabel);
  topLayout->addWidget(albumImageContainerWidget);
  
  // Song Data
  QWidget* songDataWidget = new QWidget();
  songDataWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred); // Crush the contents when window is too small
  QVBoxLayout* songDataLayout = new QVBoxLayout(songDataWidget);
  songDataLayout->setContentsMargins(0,0,0,0);

  QLabel* songNameLabel = new QLabel(QString::fromStdString(songData.songName));
  songNameLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:15px; font-weight:800;)", colors::text1)));

  QLabel* songArtistLabel = new QLabel(QString::fromStdString(songData.artistName));
  songArtistLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:13px; font-weight:700;)", colors::text2)));

  QLabel* songAlbumLabel = new QLabel(QString::fromStdString(songData.albumName));
  songAlbumLabel->setStyleSheet(QString::fromStdString(std::format(R"(color: {}; font-size:10px; font-weight:600;)", colors::text3)));

  songDataLayout->addWidget(songNameLabel);
  songDataLayout->addWidget(songArtistLabel);
  songDataLayout->addWidget(songAlbumLabel);
  
  topLayout->addWidget(songDataWidget, 1);

  QPushButton* manageSongButton = new QPushButton("Manage \n Song");
  manageSongButton->setFixedSize(height-20, height-20);
  manageSongButton->setCursor(Qt::PointingHandCursor);

  manageSongButton->setStyleSheet(QString::fromStdString(format(R"(
    background-color: {};
    border-radius: 10px;
    font-size: 15px;
    font-weight: 600;
  )", colors::color3)));

  connect(manageSongButton, &QPushButton::pressed, this, [this]() {manageSongButtonPressed();});

  topLayout->addWidget(manageSongButton);

  thisLayout->addWidget(topWidget);
}

void configurableSongItem::manageSongButtonPressed() {
  emit showOptions(globalSongData);
}