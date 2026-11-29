#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>

#include <map>
#include <string>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"
#include "colors/colors.h"
#include "cppFunctions/extractSongArt/extractSongArt.cpp"

configurableSongItem::configurableSongItem(std::map<std::string,std::string> songData, int height, int index) : QWidget() {
  qDebug() << songData;
  
  this->setStyleSheet(QString::fromStdString(std::format(R"(background-color: {}; border-radius:15px;)", colors::color2)));
  this->setFixedHeight(height);
  
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  
  // Song Count
  QWidget* songDataWidget = new QWidget();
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